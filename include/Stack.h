#ifndef STACK_INC
#define STACK_INC

#include <stdlib.h>
#include <stdbool.h>
#include <assert.h>
#include <stdio.h>
#include "SLL.h"

typedef struct
{
    SLL* list;
    size_t capacity;
} Stack;

Stack* Stack_New(size_t capacity);
void Stack_Delete(Stack** pThis);
void Stack_Push(Stack* this, int val);
int Stack_Pop(Stack* this);
int Stack_Peek(Stack* this);
bool Stack_IsEmpty(Stack* this);
bool Stack_IsFull(Stack* this);
size_t Stack_Len(Stack* this);
size_t Stack_Capacity(Stack* this);
void Stack_MakeEmpty(Stack* this);

#endif