#include "CSLL.h"

CSLL* CSLL_New()
{
    CSLL* this = (CSLL*)malloc(sizeof(CSLL));
    assert(NULL != this);
    this->Cursor = this->first = this->last = NULL;
    this->len = 0;

    return this;
}

CSLL_Node* CSLL_New_Node(Data_T Data)
{
    CSLL_Node* Item = (CSLL_Node*)malloc(sizeof(CSLL_Node));
    assert(NULL != Item);

    Item->Data = Data;
    Item->next = NULL;

    return Item;
}

void CSLL_Delete(CSLL** this)
{
    assert(NULL != this && NULL != *this);
    CSLL_Make_empty(*this);
    free(*this);
    *this = NULL;
}

void CSLL_Push_front(CSLL* this, CSLL_Node* Item)
{
    assert(NULL != this && NULL != Item);
    if(this->len == 0)
    {
        this->first = this->last = Item;
        Item->next = Item;
    }
    else
    {
        Item->next = this->first;
        this->first = Item;
        this->last->next = this->first;
    }
    this->len++;
}

void CSLL_Push_back(CSLL* this, CSLL_Node* Item)
{
    assert(NULL != this && NULL != Item);
    if(this->len == 0)
    {
        this->first = this->last = Item;
        Item->next = Item;
    }
    else
    {
        Item->next = this->first;
        this->last->next = Item;
        this->last = Item;
    }
    this->len++;
}

// Inserta un nodo justo después de donde apunta this->Cursor
void CSLL_Insert(CSLL* this, CSLL_Node* Item)
{
    assert(NULL != this && NULL != Item);
    if(this->len == 0)
    {
        this->first = this->last = this->Cursor = Item;
        Item->next = Item;
        this->len++;
    }
    else if(NULL == this->Cursor || this->Cursor == this->last)
    {
        CSLL_Push_back(this, Item);
    }
    else
    {
        Item->next = this->Cursor->next;
        this->Cursor->next = Item;
        this->len++;
    }
}

Data_T CSLL_Get(CSLL* this)
{
    assert(NULL != this && NULL != this->Cursor);
    return this->Cursor->Data;
}

void CSLL_Pop_front(CSLL* this)
{
    assert(NULL != this && this->len > 0);
    CSLL_Node* tmp = this->first;

    if(this->len == 1)
    {
        this->first = this->last = this->Cursor = NULL;
    }
    else
    {
        if(this->Cursor == this->first)
        {
            this->Cursor = this->first->next;
        }
        this->first = this->first->next;
        this->last->next = this->first;
    }

    free(tmp);
    this->len--;
}

size_t CSLL_Len(CSLL* this)
{
    assert(NULL != this);
    return this->len;
}

bool CSLL_Is_empty(CSLL* this)
{
    assert(NULL != this);
    return (this->len == 0);
}

void CSLL_Make_empty(CSLL* this)
{
    assert(NULL != this);
    while(this->len > 0)
    {
        CSLL_Pop_front(this);
    }
}

void CSLL_Cursor_front(CSLL* this)
{
    assert(NULL != this);
    this->Cursor = this->first;
}

void CSLL_Cursor_back(CSLL* this)
{
    assert(NULL != this);
    this->Cursor = this->last;
}

// Al ser circular, avanza continuamente mientras la lista no esté vacía
bool CSLL_Cursor_next(CSLL* this)
{
    assert(NULL != this);
    if(NULL != this->Cursor)
    {
        this->Cursor = this->Cursor->next;
        return true;
    }
    return false;
}

bool CSLL_Find_if(CSLL* this, Data_T key)
{
    assert(NULL != this);
    CSLL_Node* it = this->first;
    for(size_t i = 0; i < this->len; i++)
    {
        if(it->Data == key)
        {
            this->Cursor = it;
            return true;
        }
        it = it->next;
    }
    return false;
}

bool CSLL_Find(CSLL* this, Data_T key)
{
    assert(NULL != this);
    CSLL_Node* it = this->first;
    for(size_t i = 0; i < this->len; i++)
    {
        if(it->Data == key)
        {
            return true;
        }
        it = it->next;
    }
    return false;
}