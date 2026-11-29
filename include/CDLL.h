#ifndef CDLL_INC
#define CDLL_INC

#include <stdlib.h>
#include <stdbool.h>
#include <assert.h>
#include <stdio.h>

#define Data_T int

typedef struct CDLL_Node
{
    Data_T Data;
    struct CDLL_Node* next;
    struct CDLL_Node* prev;
} CDLL_Node;

typedef struct
{
    CDLL_Node* first;
    CDLL_Node* last;
    CDLL_Node* Cursor;
    size_t len;
} CDLL;

CDLL* CDLL_New();
CDLL_Node* CDLL_New_Node(Data_T Data);
void CDLL_Delete(CDLL** this);
void CDLL_Push_front(CDLL* this, CDLL_Node* Item);
void CDLL_Push_back(CDLL* this, CDLL_Node* Item);
void CDLL_Insert(CDLL* this, CDLL_Node* Item);
Data_T CDLL_Get(CDLL* this);
void CDLL_Pop_front(CDLL* this);
void CDLL_Pop_back(CDLL* this);
size_t CDLL_Len(CDLL* this);
bool CDLL_Is_empty(CDLL* this);
void CDLL_Make_empty(CDLL* this);
void CDLL_Cursor_front(CDLL* this);
void CDLL_Cursor_back(CDLL* this);
bool CDLL_Cursor_next(CDLL* this);
bool CDLL_Cursor_prev(CDLL* this);
bool CDLL_Find_if(CDLL* this, Data_T key);
bool CDLL_Find(CDLL* this, Data_T key);

#endif