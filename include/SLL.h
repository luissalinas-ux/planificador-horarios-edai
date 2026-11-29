#ifndef  SLL_INC
#define  SLL_INC

#include <stdlib.h>
#include <stdbool.h>
#include <assert.h>
#include <stdio.h>

#define Data_T int

typedef struct SLL_Node
{
    Data_T Data;
    struct SLL_Node* next;

} SLL_Node;

typedef struct
{
    SLL_Node* first;
    SLL_Node* last;
    SLL_Node* Cursor;
    size_t len;
} SLL;

SLL* SLL_New();
SLL_Node* SLL_New_Node(Data_T Data);
void SLL_Delete( SLL** this );
void SLL_Push_front( SLL* this, SLL_Node*Item);
void SLL_Push_back( SLL* this, SLL_Node*Item );
void SLL_Insert( SLL* this, SLL_Node*Item );
int SLL_Get( SLL* this );
void SLL_Pop_front( SLL* this );
size_t SLL_Len( SLL* this );
bool SLL_Is_empty( SLL* this );
void SLL_Make_empty( SLL* this );
void SLL_Cursor_front( SLL* this );
void SLL_Cursor_back( SLL* this );
bool SLL_Cursor_next( SLL* this );
bool SLL_Find_if( SLL* this, Data_T key );
bool SLL_Find( SLL* this, Data_T key );


#endif 