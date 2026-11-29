#ifndef DLL_INC
#define DLL_INC

#include <stdlib.h>
#include <stdbool.h>
#include <assert.h>
#include <stdio.h>

#define Data_T int

typedef struct DLL_Node
{
    Data_T Data;
    struct DLL_Node* next;
    struct DLL_Node* prev;
} DLL_Node;

typedef struct
{
    DLL_Node* first;
    DLL_Node* last;
    DLL_Node* Cursor;
    size_t len;
} DLL;

DLL* DLL_New();
DLL_Node* DLL_New_Node(Data_T Data);
void DLL_Delete(DLL** this);
void DLL_Push_front(DLL* this, DLL_Node* Item);
void DLL_Push_back(DLL* this, DLL_Node* Item);
void DLL_Insert(DLL* this, DLL_Node* Item);
Data_T DLL_Get(DLL* this);
void DLL_Pop_front(DLL* this);
void DLL_Pop_back(DLL* this);
size_t DLL_Len(DLL* this);
bool DLL_Is_empty(DLL* this);
void DLL_Make_empty(DLL* this);
void DLL_Cursor_front(DLL* this);
void DLL_Cursor_back(DLL* this);
bool DLL_Cursor_next(DLL* this);
bool DLL_Cursor_prev(DLL* this);
bool DLL_Find_if(DLL* this, Data_T key);
bool DLL_Find(DLL* this, Data_T key);

#endif