#include "CDQueue.h"

CDQueue* CDQueue_New(size_t capacity)
{
    assert(capacity > 0);
    CDQueue* this = (CDQueue*)malloc(sizeof(CDQueue));
    assert(NULL != this);

    this->list = CDLL_New();
    this->capacity = capacity;

    return this;
}

void CDQueue_Delete(CDQueue** this)
{
    assert(NULL != this && NULL != *this);
    CDLL_Delete(&((*this)->list));
    free(*this);
    *this = NULL;
}

void CDQueue_Enqueue(CDQueue* this, int val)
{
    assert(NULL != this && !CDQueue_IsFull(this));
    CDLL_Push_back(this->list, CDLL_New_Node(val));
}

int CDQueue_Dequeue(CDQueue* this)
{
    assert(NULL != this && !CDQueue_IsEmpty(this));
    CDLL_Cursor_front(this->list);
    int val = CDLL_Get(this->list);
    CDLL_Pop_front(this->list);
    return val;
}

int CDQueue_Peek(CDQueue* this)
{
    assert(NULL != this && !CDQueue_IsEmpty(this));
    CDLL_Cursor_front(this->list);
    return CDLL_Get(this->list);
}

void CDQueue_Enqueue_prio(CDQueue* this, int val)
{
    assert(NULL != this && !CDQueue_IsFull(this));
    CDLL_Push_front(this->list, CDLL_New_Node(val));
}

int CDQueue_Dequeue_prio(CDQueue* this)
{
    assert(NULL != this && !CDQueue_IsEmpty(this));
    CDLL_Cursor_back(this->list);
    int val = CDLL_Get(this->list);
    CDLL_Pop_back(this->list);
    return val;
}

int CDQueue_Peek_prio(CDQueue* this)
{
    assert(NULL != this && !CDQueue_IsEmpty(this));
    CDLL_Cursor_back(this->list);
    return CDLL_Get(this->list);
}

bool CDQueue_IsEmpty(CDQueue* this)
{
    assert(NULL != this);
    return CDLL_Is_empty(this->list);
}

bool CDQueue_IsFull(CDQueue* this)
{
    assert(NULL != this);
    return (CDLL_Len(this->list) >= this->capacity);
}

size_t CDQueue_Len(CDQueue* this)
{
    assert(NULL != this);
    return CDLL_Len(this->list);
}

size_t CDQueue_Capacity(CDQueue* this)
{
    assert(NULL != this);
    return this->capacity;
}

void CDQueue_MakeEmpty(CDQueue* this)
{
    assert(NULL != this);
    CDLL_Make_empty(this->list);
}