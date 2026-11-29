#ifndef CDQUEUE_INC
#define CDQUEUE_INC

#include <stdlib.h>
#include <stdbool.h>
#include <assert.h>
#include <stdio.h>
#include "CDLL.h"

typedef struct
{
    CDLL* list;
    size_t capacity;
} CDQueue;

CDQueue* CDQueue_New(size_t capacity);
void CDQueue_Delete(CDQueue** this);
void CDQueue_Enqueue(CDQueue* this, int val);
int CDQueue_Dequeue(CDQueue* this);
int CDQueue_Peek(CDQueue* this);
void CDQueue_Enqueue_prio(CDQueue* this, int val);
int CDQueue_Dequeue_prio(CDQueue* this);
int CDQueue_Peek_prio(CDQueue* this);
bool CDQueue_IsEmpty(CDQueue* this);
bool CDQueue_IsFull(CDQueue* this);
size_t CDQueue_Len(CDQueue* this);
size_t CDQueue_Capacity(CDQueue* this);
void CDQueue_MakeEmpty(CDQueue* this);

#endif