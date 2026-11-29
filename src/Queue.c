#include "Queue.h"

Queue* Queue_New(size_t capacity)
{
    assert(capacity > 0);
    Queue* this = (Queue*)malloc(sizeof(Queue));
    assert(NULL != this);

    this->list = SLL_New();
    this->capacity = capacity;

    return this;
}

void Queue_Delete(Queue** this)
{
    assert(NULL != this && NULL != *this);
    SLL_Delete(&((*this)->list));
    free(*this);
    *this = NULL;
}

void Queue_Enqueue(Queue* this, int val)
{
    assert(NULL != this && !Queue_IsFull(this));
    SLL_Push_back(this->list, SLL_New_Node(val));
}

int Queue_Dequeue(Queue* this)
{
    assert(NULL != this && !Queue_IsEmpty(this));
    SLL_Cursor_front(this->list);
    int val = SLL_Get(this->list);
    SLL_Pop_front(this->list);
    return val;
}

int Queue_Peek(Queue* this)
{
    assert(NULL != this && !Queue_IsEmpty(this));
    SLL_Cursor_front(this->list);
    return SLL_Get(this->list);
}

bool Queue_IsEmpty(Queue* this)
{
    assert(NULL != this);
    return SLL_Is_empty(this->list);
}

bool Queue_IsFull(Queue* this)
{
    assert(NULL != this);
    return (SLL_Len(this->list) >= this->capacity);
}

size_t Queue_Len(Queue* this)
{
    assert(NULL != this);
    return SLL_Len(this->list);
}

size_t Queue_Capacity(Queue* this)
{
    assert(NULL != this);
    return this->capacity;
}

void Queue_MakeEmpty(Queue* this)
{
    assert(NULL != this);
    SLL_Make_empty(this->list);
}