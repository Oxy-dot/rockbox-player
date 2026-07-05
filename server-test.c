#include <asm-generic/errno-base.h>
#include <asm-generic/errno.h>
#include <errno.h>
#include <netinet/in.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>
#include <sys/epoll.h>
#include <sys/socket.h>
#include "concurrent-list.h"

#define PORT 8080
#define MAX_EVENTS 64
#define BUFFER_SIZE 1024
int main(int argc, char *argv[])
{
    int server_fd, new_socket;

    struct sockaddr_in address = {0};
    socklen_t addrlen = sizeof(address);
    char buffer[1024] = { 0 };

    int epfd = epoll_create(1);
    struct epoll_event ev, events[MAX_EVENTS];

    if ((server_fd = socket(AF_INET, SOCK_STREAM | SOCK_NONBLOCK, 0)) < 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    int opt = 1;
    if (setsockopt(server_fd, SOL_SOCKET,
                   SO_REUSEADDR | SO_REUSEPORT, &opt,
                   sizeof(opt))) {
        perror("setsockopt");
        close(server_fd);
        exit(EXIT_FAILURE);
    }
    
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    if (bind(server_fd, (struct sockaddr*)&address,
            sizeof(address)) < 0) {
        perror("bind failed");
        close(server_fd);
        exit(EXIT_FAILURE);
    }

    int epoll_fd = epoll_create1(0);
    if (epoll_fd == -1) {
        perror("epoll failed");
        close(server_fd);
        exit(EXIT_FAILURE);
    }
    
        ev.events = EPOLLIN;
    ev.data.fd = server_fd;
    if (epoll_ctl(epoll_fd, EPOLL_CTL_ADD, server_fd, &ev) == -1) {
        perror("epoll_ctl failed");
        close(server_fd);
        close(epoll_fd);
        exit(EXIT_FAILURE);
    }
    
    printf("Server start; Port: %d\n", PORT);
    
    ConcurrentList list = concurrent_list_init();

    while (True) {
        int nfds = epoll_wait(epoll_fd, events, MAX_EVENTS, -1);
        if (nfds == -1) {
            if (errno == EINTR) continue;
            perror("epoll_wait error");
            break;
        }

        for (int i = 0; i < nfds; i++) {
            if (events[i].data.fd == server_fd) {
                struct sockaddr_in client_addr;
                socklen_t client_len = sizeof(client_addr);

                int client_fd = accept(server_fd, (struct sockaddr *)&client_addr, &client_len);
                if (client_fd == -1) {
                    if (errno != EAGAIN && errno != EWOULDBLOCK) {
                        perror("accept error");
                    }
                    continue;
                }

                ev.events = EPOLLIN | EPOLLET;
                ev.data.fd = client_fd;
                // Регаем в epoll client_fd
                if (epoll_ctl(epoll_fd, EPOLL_CTL_ADD, client_fd, &ev) == -1) {
                    perror("epoll_ctl error on client_fd");
                    close(client_fd);
                }
                else {
                    if (concurrent_list_insert(&list, &client_fd, sizeof(client_fd), NULL) != SUCCESS) {
                        perror("client save error");
                        close(client_fd);
                    }
                    printf("[+] New client, Client FD %d", client_fd);
                }
            }
            else {
                int client_fd = events[i].data.fd;
                char buffer[BUFFER_SIZE];

                while (1) {
                    ssize_t bytes_read = read(client_fd, buffer, sizeof(buffer));

                    if (bytes_read > 0) {

                    }
                }
            }
        }
    }

    return EXIT_SUCCESS;
}
