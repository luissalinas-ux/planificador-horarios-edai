#include "CQueue.h"

CQueue* CQueue_New(size_t capacity)
{
    assert(capacity > 0);
    CQueue* this = (CQueue*)malloc(sizeof(CQueue));
    assert(NULL != this);

    this->list = CSLL_New();
    this->capacity = capacity;

    return this;
}

void CQueue_Delete(CQueue** p_this)
{
    assert(NULL != p_this && NULL != *p_this);
    CSLL_Delete(&((*p_this)->list));
    free(*p_this);
    *p_this = NULL;
}

void CQueue_Enqueue(CQueue* this, int val)
{
    assert(NULL != this && !CQueue_IsFull(this));
    CSLL_Push_back(this->list, CSLL_New_Node(val));
}

int CQueue_Dequeue(CQueue* this)
{
    assert(NULL != this && !CQueue_IsEmpty(this));
    CSLL_Cursor_front(this->list);
    int val = CSLL_Get(this->list);
    CSLL_Pop_front(this->list);
    return val;
}

int CQueue_Peek(CQueue* this)
{
    assert(NULL != this && !CQueue_IsEmpty(this));
    CSLL_Cursor_front(this->list);
    return CSLL_Get(this->list);
}

bool CQueue_IsEmpty(CQueue* this)
{
    assert(NULL != this);
    return CSLL_Is_empty(this->list);
}

bool CQueue_IsFull(CQueue* this)
{
    assert(NULL != this);
    return (CSLL_Len(this->list) >= this->capacity);
}

size_t CQueue_Len(CQueue* this)
{
    assert(NULL != this);
    return CSLL_Len(this->list);
}

size_t CQueue_Capacity(CQueue* this)
{
    assert(NULL != this);
    return this->capacity;
}

void CQueue_MakeEmpty(CQueue* this)
{
    assert(NULL != this);
    CSLL_Make_empty(this->list);
}