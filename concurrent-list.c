#include "concurrent-list.h"
#include <asm-generic/errno-base.h>
#include <bits/pthreadtypes.h>
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

Status mutex_wait_release(pthread_mutex_t *mutex, MutexWaitSettings *settingsPtr);

ConcurrentList* concurrent_list_init() {
    ConcurrentList *newListPtr = (ConcurrentList *)malloc(sizeof(ConcurrentList));
    newListPtr->LastIndexToInsert = -1;

    //ConcurrentList newList = { -1 };

    pthread_mutex_t* mutexPtr = (pthread_mutex_t *)malloc(sizeof(pthread_mutex_t));
    newListPtr->Mutex = mutexPtr;

    if (pthread_mutex_init(newListPtr->Mutex, NULL) != 0)
        return NULL;

    // Увы если меняется capacity Rows, то это надо руками менять :/
    // Заполняем пустыми значениями все строки
    for (int i = 0; i < 50; i++) {
        newListPtr->Rows[i] = (NodesRow) { NULL };
    }
    return newListPtr;
}

Status concurrent_list_insert(ConcurrentList *list, void *new_value, size_t new_value_size, MutexWaitSettings *mutexSettings){
    if (list == NULL)
        return NULL_LIST;
    
    // Теперь пробуем сделать лок мьютексу, если не получается, 
    // то ждем 5 секунд, и пробуем снова
    
    // Пока что реализацию ожидания освобождения мьютекса решил здесь
    Status waitResult = mutex_wait_release(list->Mutex, mutexSettings);
    if (waitResult != SUCCESS)
        return waitResult;

    //Создаем копию значения, переданного через указатель
    void* copiedValue = malloc(new_value_size);
    memcpy(copiedValue, new_value, new_value_size);

    Node *nodeToInsert = (Node *)malloc(sizeof(Node));
    nodeToInsert->Data = copiedValue;

    // Сначала инкрементим значение последней вставки
    // Ещё подумать, что делать если ошибка какая то произойдет, хотя 
    // концептуально такого быть не должно, иначе бан лютейший
    list->LastIndexToInsert++;
    if (list->LastIndexToInsert == 50) {
        list->LastIndexToInsert = 0;
    }
    // Теперь в нужной строке ищем послднее значение, и вставляем после него
    // новое значение + обновляем ссылку на некст в предыдущем
    // :/
    NodesRow *row = &list->Rows[list->LastIndexToInsert];

    if (row->Node == NULL) {
        row->Node = nodeToInsert;
    }
    else {
        Node *currentNode = row->Node;
        while (currentNode->NextNode != NULL) {
            //Ну всё вроде оки будет, кайфуем
            currentNode = currentNode->NextNode;
        }

        currentNode->NextNode = nodeToInsert;
    }

    pthread_mutex_unlock(list->Mutex);
    return SUCCESS;
}

Status concurrent_list_remove(ConcurrentList *list, void* ptrToDeleteValue, size_t size, MutexWaitSettings *mutexSettings) {
    if (list == NULL)
        return NULL_LIST;

    Status waitResult = mutex_wait_release(list->Mutex, mutexSettings);
    if (waitResult != SUCCESS)
        return waitResult;
    
    for (int i = 0; i < 50; i++) {
        Node **previousNode = NULL;
        Node **currentNode = &list->Rows[i].Node;

        while (currentNode != NULL && *currentNode != NULL) {
            if (memcmp(ptrToDeleteValue, (*currentNode)->Data, size) == 0) {
                //Массивы байтов равны
                if (previousNode != NULL && *previousNode != NULL) {
                    (*previousNode)->NextNode = (*currentNode)->NextNode;
                }
                // Получаем именно поинтер на сами данные
                // Потому что в куррентНоде хранится указатель на указатель
                Node *ptrToFree = *currentNode;
                // Теперь обновляем указатель, который хранится в NodesRow
                *currentNode = (*currentNode)->NextNode;
                free(ptrToFree->Data);
                free(ptrToFree);
            }
            else
            {
                previousNode = currentNode;
                currentNode = &(*currentNode)->NextNode;
            }
        }
    }

    pthread_mutex_unlock(list->Mutex);

    return SUCCESS;
}

Status concurrent_foreach(ConcurrentList *list, void (*action)(void*), MutexWaitSettings *mutexSettings) {
    Status waitResult = mutex_wait_release(list->Mutex, mutexSettings);
    if (waitResult != SUCCESS)
        return waitResult;

    for (int i = 0; i < 50; i++) {
        Node *currentNode = list->Rows[i].Node;
        
        while (currentNode != NULL) {
            (*action)(currentNode->Data);
            currentNode = currentNode->NextNode;
        }
    }

    pthread_mutex_unlock(list->Mutex);
    return SUCCESS;
}

Status mutex_wait_release(pthread_mutex_t *mutex, MutexWaitSettings *settingsPtr) {
    if (mutex == NULL)
        return MUTEX_NULL;

    if (settingsPtr == NULL) {
        MutexWaitSettings settings = { 2, 5 }; 
        // Создаем сами настройки
        settingsPtr = &settings;
    }

    for (int i = 0; i < settingsPtr->CountRetries;i++) {
        if (pthread_mutex_trylock(mutex) != EBUSY) {
            return SUCCESS;
        }

        sleep(settingsPtr->Sleep);
    }

    return MUTEX_NOT_RELEASED;
}
