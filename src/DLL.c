/**
 * @file DLL.c
 * @brief Implementación privada del Tipo Abstracto de Datos Lista Doblemente Enlazada (DLL).
 */

#include "DLL.h"
#include <stdlib.h>

typedef struct DLLNode {
    void* data;
    struct DLLNode* prev;
    struct DLLNode* next;
} DLLNode;

struct DLL {
    DLLNode* head;
    DLLNode* tail;
    size_t size;
    DLL_DestroyFn destroy_fn;
};

static DLLNode* DLLNode_New(void* data) {
    DLLNode* node = (DLLNode*)malloc(sizeof(DLLNode));
    if (!node) {
        return NULL;
    }
    node->data = data;
    node->prev = NULL;
    node->next = NULL;
    return node;
}

static DLLNode* DLL_GetNodeAt(const DLL* list, size_t index) {
    DLLNode* curr = NULL;
    size_t i = 0;

    if (!list || index >= list->size) {
        return NULL;
    }

    if (index <= list->size / 2) {
        curr = list->head;
        for (i = 0; i < index; ++i) {
            curr = curr->next;
        }
    } else {
        curr = list->tail;
        for (i = list->size - 1; i > index; --i) {
            curr = curr->prev;
        }
    }
    return curr;
}

DLL* DLL_New(DLL_DestroyFn destroy_fn) {
    DLL* list = (DLL*)malloc(sizeof(DLL));
    if (!list) {
        return NULL;
    }
    list->head = NULL;
    list->tail = NULL;
    list->size = 0;
    list->destroy_fn = destroy_fn;
    return list;
}

void DLL_Clear(DLL* list) {
    DLLNode* curr = NULL;
    DLLNode* next = NULL;

    if (!list) {
        return;
    }

    curr = list->head;
    while (curr) {
        next = curr->next;
        if (list->destroy_fn && curr->data) {
            list->destroy_fn(curr->data);
        }
        free(curr);
        curr = next;
    }

    list->head = NULL;
    list->tail = NULL;
    list->size = 0;
}

void DLL_Delete(DLL** list) {
    if (!list || !*list) {
        return;
    }
    DLL_Clear(*list);
    free(*list);
    *list = NULL;
}

size_t DLL_Size(const DLL* list) {
    return list ? list->size : 0;
}

bool DLL_IsEmpty(const DLL* list) {
    return !list || list->size == 0;
}

bool DLL_PushFront(DLL* list, void* data) {
    DLLNode* node = NULL;

    if (!list) {
        return false;
    }

    node = DLLNode_New(data);
    if (!node) {
        return false;
    }

    if (list->size == 0) {
        list->head = node;
        list->tail = node;
    } else {
        node->next = list->head;
        list->head->prev = node;
        list->head = node;
    }

    list->size++;
    return true;
}

bool DLL_PushBack(DLL* list, void* data) {
    DLLNode* node = NULL;

    if (!list) {
        return false;
    }

    node = DLLNode_New(data);
    if (!node) {
        return false;
    }

    if (list->size == 0) {
        list->head = node;
        list->tail = node;
    } else {
        node->prev = list->tail;
        list->tail->next = node;
        list->tail = node;
    }

    list->size++;
    return true;
}

void* DLL_PopFront(DLL* list) {
    DLLNode* target = NULL;
    void* data = NULL;

    if (!list || list->size == 0) {
        return NULL;
    }

    target = list->head;
    data = target->data;

    if (list->size == 1) {
        list->head = NULL;
        list->tail = NULL;
    } else {
        list->head = target->next;
        list->head->prev = NULL;
    }

    free(target);
    list->size--;
    return data;
}

void* DLL_PopBack(DLL* list) {
    DLLNode* target = NULL;
    void* data = NULL;

    if (!list || list->size == 0) {
        return NULL;
    }

    target = list->tail;
    data = target->data;

    if (list->size == 1) {
        list->head = NULL;
        list->tail = NULL;
    } else {
        list->tail = target->prev;
        list->tail->next = NULL;
    }

    free(target);
    list->size--;
    return data;
}

void* DLL_PeekFront(const DLL* list) {
    return (list && list->head) ? list->head->data : NULL;
}

void* DLL_PeekBack(const DLL* list) {
    return (list && list->tail) ? list->tail->data : NULL;
}

void* DLL_GetAt(const DLL* list, size_t index) {
    DLLNode* node = DLL_GetNodeAt(list, index);
    return node ? node->data : NULL;
}

void* DLL_ExtractAt(DLL* list, size_t index) {
    DLLNode* target = NULL;
    void* data = NULL;

    if (!list || index >= list->size) {
        return NULL;
    }
    if (index == 0) {
        return DLL_PopFront(list);
    }
    if (index == list->size - 1) {
        return DLL_PopBack(list);
    }

    target = DLL_GetNodeAt(list, index);
    data = target->data;

    target->prev->next = target->next;
    target->next->prev = target->prev;

    free(target);
    list->size--;
    return data;
}

bool DLL_RemoveAt(DLL* list, size_t index) {
    void* data = NULL;

    if (!list || index >= list->size) {
        return false;
    }

    data = DLL_ExtractAt(list, index);
    if (list->destroy_fn && data) {
        list->destroy_fn(data);
    }
    return true;
}

void* DLL_Find(const DLL* list, const void* key, DLL_CompareFn cmp_fn) {
    DLLNode* curr = NULL;

    if (!list || !cmp_fn) {
        return NULL;
    }

    curr = list->head;
    while (curr) {
        if (cmp_fn(curr->data, key) == 0) {
            return curr->data;
        }
        curr = curr->next;
    }
    return NULL;
}

int DLL_FindIndex(const DLL* list, const void* key, DLL_CompareFn cmp_fn) {
    DLLNode* curr = NULL;
    int index = 0;

    if (!list || !cmp_fn) {
        return -1;
    }

    curr = list->head;
    while (curr) {
        if (cmp_fn(curr->data, key) == 0) {
            return index;
        }
        curr = curr->next;
        index++;
    }
    return -1;
}

void DLL_Sort(DLL* list, DLL_CompareFn cmp_fn) {
    DLLNode* i = NULL;
    DLLNode* j = NULL;
    void* key = NULL;

    if (!list || !cmp_fn || list->size < 2) {
        return;
    }

    for (i = list->head->next; i != NULL; i = i->next) {
        key = i->data;
        j = i->prev;
        while (j != NULL && cmp_fn(j->data, key) > 0) {
            j->next->data = j->data;
            j = j->prev;
        }
        if (j == NULL) {
            list->head->data = key;
        } else {
            j->next->data = key;
        }
    }
}

void DLL_ForEach(const DLL* list, DLL_ActionFn action_fn, void* context) {
    DLLNode* curr = NULL;

    if (!list || !action_fn) {
        return;
    }

    curr = list->head;
    while (curr) {
        action_fn(curr->data, context);
        curr = curr->next;
    }
}