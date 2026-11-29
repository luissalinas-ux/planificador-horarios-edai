#ifndef CQUEUE_INC
#define CQUEUE_INC

#include <stdlib.h>
#include <stdbool.h>
#include <assert.h>
#include <stdio.h>
#include "CSLL.h"

typedef struct
{
    CSLL* list;
    size_t capacity;
} CQueue;

CQueue* CQueue_New(size_t capacity);
void CQueue_Delete(CQueue** p_this);
void CQueue_Enqueue(CQueue* this, int val);
int CQueue_Dequeue(CQueue* this);
int CQueue_Peek(CQueue* this);
bool CQueue_IsEmpty(CQueue* this);
bool CQueue_IsFull(CQueue* this);
size_t CQueue_Len(CQueue* this);
size_t CQueue_Capacity(CQueue* this);
void CQueue_MakeEmpty(CQueue* this);

#endif