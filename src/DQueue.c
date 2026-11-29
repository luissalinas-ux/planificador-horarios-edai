#include "DQueue.h"

DQueue* DQueue_New(size_t capacity)
{
    assert(capacity > 0);
    DQueue* this = (DQueue*)malloc(sizeof(DQueue));
    assert(NULL != this);

    this->list = DLL_New();
    this->capacity = capacity;

    return this;
}

void DQueue_Delete(DQueue** this)
{
    assert(NULL != this && NULL != *this);
    DLL_Delete(&((*this)->list));
    free(*this);
    *this = NULL;
}

void DQueue_Enqueue(DQueue* this, int val)
{
    assert(NULL != this && !DQueue_IsFull(this));
    DLL_Push_back(this->list, DLL_New_Node(val));
}

int DQueue_Dequeue(DQueue* this)
{
    assert(NULL != this && !DQueue_IsEmpty(this));
    DLL_Cursor_front(this->list);
    int val = DLL_Get(this->list);
    DLL_Pop_front(this->list);
    return val;
}

int DQueue_Peek(DQueue* this)
{
    assert(NULL != this && !DQueue_IsEmpty(this));
    DLL_Cursor_front(this->list);
    return DLL_Get(this->list);
}

void DQueue_Enqueue_prio(DQueue* this, int val)
{
    assert(NULL != this && !DQueue_IsFull(this));
    DLL_Push_front(this->list, DLL_New_Node(val));
}

int DQueue_Dequeue_prio(DQueue* this)
{
    assert(NULL != this && !DQueue_IsEmpty(this));
    DLL_Cursor_back(this->list);
    int val = DLL_Get(this->list);
    DLL_Pop_back(this->list);
    return val;
}

int DQueue_Peek_prio(DQueue* this)
{
    assert(NULL != this && !DQueue_IsEmpty(this));
    DLL_Cursor_back(this->list);
    return DLL_Get(this->list);
}

bool DQueue_IsEmpty(DQueue* this)
{
    assert(NULL != this);
    return DLL_Is_empty(this->list);
}

bool DQueue_IsFull(DQueue* this)
{
    assert(NULL != this);
    return (DLL_Len(this->list) >= this->capacity);
}

size_t DQueue_Len(DQueue* this)
{
    assert(NULL != this);
    return DLL_Len(this->list);
}

size_t DQueue_Capacity(DQueue* this)
{
    assert(NULL != this);
    return this->capacity;
}

void DQueue_MakeEmpty(DQueue* this)
{
    assert(NULL != this);
    DLL_Make_empty(this->list);
}