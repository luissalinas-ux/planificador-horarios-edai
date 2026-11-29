#include "CDLL.h"

CDLL* CDLL_New()
{
    CDLL* this = (CDLL*)malloc(sizeof(CDLL));
    assert(NULL != this);
    this->Cursor = this->first = this->last = NULL;
    this->len = 0;

    return this;
}

CDLL_Node* CDLL_New_Node(Data_T Data)
{
    CDLL_Node* Item = (CDLL_Node*)malloc(sizeof(CDLL_Node));
    assert(NULL != Item);

    Item->Data = Data;
    Item->next = NULL;
    Item->prev = NULL;

    return Item;
}

void CDLL_Delete(CDLL** this)
{
    assert(NULL != this && NULL != *this);
    CDLL_Make_empty(*this);
    free(*this);
    *this = NULL;
}

void CDLL_Push_front(CDLL* this, CDLL_Node* Item)
{
    assert(NULL != this && NULL != Item);
    if(this->len == 0)
    {
        this->first = this->last = Item;
        Item->next = Item;
        Item->prev = Item;
    }
    else
    {
        Item->next = this->first;
        Item->prev = this->last;
        this->first->prev = Item;
        this->last->next = Item;
        this->first = Item;
    }
    this->len++;
}

void CDLL_Push_back(CDLL* this, CDLL_Node* Item)
{
    assert(NULL != this && NULL != Item);
    if(this->len == 0)
    {
        this->first = this->last = Item;
        Item->next = Item;
        Item->prev = Item;
    }
    else
    {
        Item->next = this->first;
        Item->prev = this->last;
        this->last->next = Item;
        this->first->prev = Item;
        this->last = Item;
    }
    this->len++;
}

// Inserta un nodo justo después de donde apunta this->Cursor
void CDLL_Insert(CDLL* this, CDLL_Node* Item)
{
    assert(NULL != this && NULL != Item);
    if(this->len == 0)
    {
        this->first = this->last = this->Cursor = Item;
        Item->next = Item;
        Item->prev = Item;
        this->len++;
    }
    else if(NULL == this->Cursor || this->Cursor == this->last)
    {
        CDLL_Push_back(this, Item);
    }
    else
    {
        Item->next = this->Cursor->next;
        Item->prev = this->Cursor;
        this->Cursor->next->prev = Item;
        this->Cursor->next = Item;
        this->len++;
    }
}

Data_T CDLL_Get(CDLL* this)
{
    assert(NULL != this && NULL != this->Cursor);
    return this->Cursor->Data;
}

void CDLL_Pop_front(CDLL* this)
{
    assert(NULL != this && this->len > 0);
    CDLL_Node* tmp = this->first;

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
        this->first->prev = this->last;
        this->last->next = this->first;
    }

    free(tmp);
    this->len--;
}

void CDLL_Pop_back(CDLL* this)
{
    assert(NULL != this && this->len > 0);
    CDLL_Node* tmp = this->last;

    if(this->len == 1)
    {
        this->first = this->last = this->Cursor = NULL;
    }
    else
    {
        if(this->Cursor == this->last)
        {
            this->Cursor = this->last->prev;
        }
        this->last = this->last->prev;
        this->last->next = this->first;
        this->first->prev = this->last;
    }

    free(tmp);
    this->len--;
}

size_t CDLL_Len(CDLL* this)
{
    assert(NULL != this);
    return this->len;
}

bool CDLL_Is_empty(CDLL* this)
{
    assert(NULL != this);
    return (this->len == 0);
}

void CDLL_Make_empty(CDLL* this)
{
    assert(NULL != this);
    while(this->len > 0)
    {
        CDLL_Pop_front(this);
    }
}

void CDLL_Cursor_front(CDLL* this)
{
    assert(NULL != this);
    this->Cursor = this->first;
}

void CDLL_Cursor_back(CDLL* this)
{
    assert(NULL != this);
    this->Cursor = this->last;
}

bool CDLL_Cursor_next(CDLL* this)
{
    assert(NULL != this);
    if(NULL != this->Cursor)
    {
        this->Cursor = this->Cursor->next;
        return true;
    }
    return false;
}

bool CDLL_Cursor_prev(CDLL* this)
{
    assert(NULL != this);
    if(NULL != this->Cursor)
    {
        this->Cursor = this->Cursor->prev;
        return true;
    }
    return false;
}

bool CDLL_Find_if(CDLL* this, Data_T key)
{
    assert(NULL != this);
    CDLL_Node* it = this->first;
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

bool CDLL_Find(CDLL* this, Data_T key)
{
    assert(NULL != this);
    CDLL_Node* it = this->first;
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