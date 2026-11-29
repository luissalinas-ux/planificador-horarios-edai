#ifndef QUEUE_INC
#define QUEUE_INC

#include <stdlib.h>
#include <stdbool.h>
#include <assert.h>
#include <stdio.h>
#include "SLL.h"

typedef struct
{
    SLL* list;
    size_t capacity;
} Queue;

Queue* Queue_New(size_t capacity);
void Queue_Delete(Queue** this);
void Queue_Enqueue(Queue* this, int val);
int Queue_Dequeue(Queue* this);
int Queue_Peek(Queue* this);
bool Queue_IsEmpty(Queue* this);
bool Queue_IsFull(Queue* this);
size_t Queue_Len(Queue* this);
size_t Queue_Capacity(Queue* this);
void Queue_MakeEmpty(Queue* this);

#endif