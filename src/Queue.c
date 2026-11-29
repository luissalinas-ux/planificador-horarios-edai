/**
 * @file Queue.c
 * @brief Implementación privada del TAD Cola (Queue) utilizando una Lista Doblemente Enlazada.
 */

#include "Queue.h"
#include <stdlib.h>

struct Queue {
    DLL* list;
};

Queue* Queue_New(DLL_DestroyFn destroy_fn) {
    Queue* queue = (Queue*)malloc(sizeof(Queue));
    if (!queue) {
        return NULL;
    }

    queue->list = DLL_New(destroy_fn);
    if (!queue->list) {
        free(queue);
        return NULL;
    }

    return queue;
}

void Queue_Delete(Queue** queue) {
    if (!queue || !*queue) {
        return;
    }
    DLL_Delete(&((*queue)->list));
    free(*queue);
    *queue = NULL;
}

void Queue_Clear(Queue* queue) {
    if (!queue) {
        return;
    }
    DLL_Clear(queue->list);
}

size_t Queue_Size(const Queue* queue) {
    return queue ? DLL_Size(queue->list) : 0;
}

bool Queue_IsEmpty(const Queue* queue) {
    return !queue || DLL_IsEmpty(queue->list);
}

bool Queue_Enqueue(Queue* queue, void* data) {
    if (!queue) {
        return false;
    }
    return DLL_PushBack(queue->list, data);
}

void* Queue_Dequeue(Queue* queue) {
    if (!queue) {
        return NULL;
    }
    return DLL_PopFront(queue->list);
}

void* Queue_Front(const Queue* queue) {
    if (!queue) {
        return NULL;
    }
    return DLL_PeekFront(queue->list);
}

void* Queue_Back(const Queue* queue) {
    if (!queue) {
        return NULL;
    }
    return DLL_PeekBack(queue->list);
}