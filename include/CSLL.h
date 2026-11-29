#ifndef CSLL_INC
#define CSLL_INC

#include <stdlib.h>
#include <stdbool.h>
#include <assert.h>
#include <stdio.h>

#define Data_T int

typedef struct CSLL_Node
{
    Data_T Data;
    struct CSLL_Node* next;
} CSLL_Node;

typedef struct
{
    CSLL_Node* first;
    CSLL_Node* last;
    CSLL_Node* Cursor;
    size_t len;
} CSLL;

CSLL* CSLL_New();
CSLL_Node* CSLL_New_Node(Data_T Data);
void CSLL_Delete(CSLL** this);
void CSLL_Push_front(CSLL* this, CSLL_Node* Item);
void CSLL_Push_back(CSLL* this, CSLL_Node* Item);
void CSLL_Insert(CSLL* this, CSLL_Node* Item);
Data_T CSLL_Get(CSLL* this);
void CSLL_Pop_front(CSLL* this);
size_t CSLL_Len(CSLL* this);
bool CSLL_Is_empty(CSLL* this);
void CSLL_Make_empty(CSLL* this);
void CSLL_Cursor_front(CSLL* this);
void CSLL_Cursor_back(CSLL* this);
bool CSLL_Cursor_next(CSLL* this);
bool CSLL_Find_if(CSLL* this, Data_T key);
bool CSLL_Find(CSLL* this, Data_T key);

#endif