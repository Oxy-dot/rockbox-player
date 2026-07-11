#include "concurrent-list.h"
#include <stdio.h>
#include <time.h>
#include <stdint.h>

void print(void* addr) {
    printf("%d\n", *(int *)addr);
}

int main(int argc, char *argv[])
{
    time_t seconds = time(NULL);
    uint64_t timestamp = (uint64_t)(seconds % 86400);

    printf("%i\n", timestamp);
    printf("%x\n", timestamp);
    printf("%x\n", 11);
/*
    ConcurrentList newList = concurrent_list_init();
    int port = 0;

    Status result = concurrent_list_insert(&newList, &port, sizeof(int));
    int secPort = 1;
    concurrent_list_insert(&newList, &secPort, sizeof(int));
//    concurrent_foreach(&newList, print);

    Status removeResult = concurrent_list_remove(&newList, &port, sizeof(int));
    
    printf("RemoveResult: %d\n", removeResult);


    concurrent_foreach(&newList, print);
*/
    //printf("%d \n", result);
    return 1;
}
