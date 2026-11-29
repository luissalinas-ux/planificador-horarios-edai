#include "Stack.h"

Stack* Stack_New(size_t capacity)
{
    assert(capacity > 0);
    Stack* this = (Stack*)malloc(sizeof(Stack));
    assert(NULL != this);

    this->list = SLL_New();
    this->capacity = capacity;

    return this;
}

void Stack_Delete(Stack** pThis)
{
    assert(NULL != pThis && NULL != *pThis);
    SLL_Delete(&((*pThis)->list));
    free(*pThis);
    *pThis = NULL;
}

void Stack_Push(Stack* this, int val)
{
    assert(NULL != this && !Stack_IsFull(this));
    SLL_Push_front(this->list, SLL_New_Node(val));
}

int Stack_Pop(Stack* this)
{
    assert(NULL != this && !Stack_IsEmpty(this));
    SLL_Cursor_front(this->list);
    int val = SLL_Get(this->list);
    SLL_Pop_front(this->list);
    return val;
}

int Stack_Peek(Stack* this)
{
    assert(NULL != this && !Stack_IsEmpty(this));
    SLL_Cursor_front(this->list);
    return SLL_Get(this->list);
}

bool Stack_IsEmpty(Stack* this)
{
    assert(NULL != this);
    return SLL_Is_empty(this->list);
}

bool Stack_IsFull(Stack* this)
{
    assert(NULL != this);
    return (SLL_Len(this->list) >= this->capacity);
}

size_t Stack_Len(Stack* this)
{
    assert(NULL != this);
    return SLL_Len(this->list);
}

size_t Stack_Capacity(Stack* this)
{
    assert(NULL != this);
    return this->capacity;
}

void Stack_MakeEmpty(Stack* this)
{
    assert(NULL != this);
    SLL_Make_empty(this->list);
}