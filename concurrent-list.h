#ifndef CONCURRENT_LIST_H
#define CONCURRENT_LIST_H

#include <stddef.h>
#include <pthread.h>

typedef enum Status { 
    SUCCESS,
    MUTEX_CREATE_ERROR,
    MUTEX_NULL,
    MUTEX_NOT_RELEASED,
    NULL_LIST,
    BAD_LIST, 
    NOT_INSERTED, 
    NOT_REMOVED 
} Status;

typedef struct Node {
    void *Data;
    struct Node *NextNode;
} Node;

typedef struct NodesRow {
    Node *Node;
} NodesRow;

typedef struct {
    int LastIndexToInsert;
    NodesRow Rows[50];
    pthread_mutex_t *Mutex;
} ConcurrentList;

typedef struct MutexWaitSettings {
    int Sleep;
    int CountRetries;
} MutexWaitSettings;

ConcurrentList* concurrent_list_init();
Status concurrent_list_insert(ConcurrentList *list, void *new_value, size_t new_value_size, MutexWaitSettings *mutexSettings);
Status concurrent_list_remove(ConcurrentList *list, void* ptrToDeleteValue, size_t size, MutexWaitSettings *mutexSettings);
const void* concurrent_list_get(ConcurrentList *list, int id);
Status concurrent_foreach(ConcurrentList *list, void (*action)(void*), MutexWaitSettings *mutexSettings);
#endif
