/**
 * @file Stack.c
 * @brief Implementación privada del TAD Pila (Stack) utilizando una Lista Doblemente Enlazada.
 */

#include "Stack.h"
#include <stdlib.h>

struct Stack {
    DLL* list;
};

Stack* Stack_New(DLL_DestroyFn destroy_fn) {
    Stack* stack = (Stack*)malloc(sizeof(Stack));
    if (!stack) {
        return NULL;
    }

    stack->list = DLL_New(destroy_fn);
    if (!stack->list) {
        free(stack);
        return NULL;
    }

    return stack;
}

void Stack_Delete(Stack** stack) {
    if (!stack || !*stack) {
        return;
    }
    DLL_Delete(&((*stack)->list));
    free(*stack);
    *stack = NULL;
}

void Stack_Clear(Stack* stack) {
    if (!stack) {
        return;
    }
    DLL_Clear(stack->list);
}

size_t Stack_Size(const Stack* stack) {
    return stack ? DLL_Size(stack->list) : 0;
}

bool Stack_IsEmpty(const Stack* stack) {
    return !stack || DLL_IsEmpty(stack->list);
}

bool Stack_Push(Stack* stack, void* data) {
    if (!stack) {
        return false;
    }
    return DLL_PushFront(stack->list, data);
}

void* Stack_Pop(Stack* stack) {
    if (!stack) {
        return NULL;
    }
    return DLL_PopFront(stack->list);
}

void* Stack_Peek(const Stack* stack) {
    if (!stack) {
        return NULL;
    }
    return DLL_PeekFront(stack->list);
}