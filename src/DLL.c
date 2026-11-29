#include "DLL.h"

DLL* DLL_New()
{
    DLL* this = (DLL*)malloc(sizeof(DLL));
    assert(NULL != this);
    this->Cursor = this->first = this->last = NULL;
    this->len = 0;

    return this;
}

DLL_Node* DLL_New_Node(Data_T Data)
{
    DLL_Node* Item = (DLL_Node*)malloc(sizeof(DLL_Node));
    assert(NULL != Item);

    Item->Data = Data;
    Item->next = NULL;
    Item->prev = NULL;

    return Item;
}

void DLL_Delete(DLL** this)
{
    assert(NULL != this && NULL != *this);
    DLL_Make_empty(*this);
    free(*this);
    *this = NULL;
}

void DLL_Push_front(DLL* this, DLL_Node* Item)
{
    assert(NULL != this && NULL != Item);
    if(this->len == 0)
    {
        this->first = this->last = Item;
        Item->next = Item->prev = NULL;
    }
    else
    {
        Item->next = this->first;
        Item->prev = NULL;
        this->first->prev = Item;
        this->first = Item;
    }
    this->len++;
}

void DLL_Push_back(DLL* this, DLL_Node* Item)
{
    assert(NULL != this && NULL != Item);
    if(this->len == 0)
    {
        this->first = this->last = Item;
        Item->next = Item->prev = NULL;
    }
    else
    {
        Item->prev = this->last;
        Item->next = NULL;
        this->last->next = Item;
        this->last = Item;
    }
    this->len++;
}

// Inserta un nodo justo después de donde apunta this->Cursor
void DLL_Insert(DLL* this, DLL_Node* Item)
{
    assert(NULL != this && NULL != Item);
    if(this->len == 0)
    {
        this->first = this->last = this->Cursor = Item;
        Item->next = Item->prev = NULL;
        this->len++;
    }
    else if(NULL == this->Cursor || this->Cursor == this->last)
    {
        DLL_Push_back(this, Item);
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

Data_T DLL_Get(DLL* this)
{
    assert(NULL != this && NULL != this->Cursor);
    return this->Cursor->Data;
}

void DLL_Pop_front(DLL* this)
{
    assert(NULL != this && this->len > 0);
    DLL_Node* tmp = this->first;

    if(this->Cursor == this->first)
    {
        this->Cursor = this->first->next;
    }

    if(this->len == 1)
    {
        this->first = this->last = this->Cursor = NULL;
    }
    else
    {
        this->first = this->first->next;
        this->first->prev = NULL;
    }

    free(tmp);
    this->len--;
}

void DLL_Pop_back(DLL* this)
{
    assert(NULL != this && this->len > 0);
    DLL_Node* tmp = this->last;

    if(this->Cursor == this->last)
    {
        this->Cursor = this->last->prev;
    }

    if(this->len == 1)
    {
        this->first = this->last = this->Cursor = NULL;
    }
    else
    {
        this->last = this->last->prev;
        this->last->next = NULL;
    }

    free(tmp);
    this->len--;
}

size_t DLL_Len(DLL* this)
{
    assert(NULL != this);
    return this->len;
}

bool DLL_Is_empty(DLL* this)
{
    assert(NULL != this);
    return (this->len == 0);
}

void DLL_Make_empty(DLL* this)
{
    assert(NULL != this);
    while(this->len > 0)
    {
        DLL_Pop_front(this);
    }
}

void DLL_Cursor_front(DLL* this)
{
    assert(NULL != this);
    this->Cursor = this->first;
}

void DLL_Cursor_back(DLL* this)
{
    assert(NULL != this);
    this->Cursor = this->last;
}

bool DLL_Cursor_next(DLL* this)
{
    assert(NULL != this);
    if(NULL != this->Cursor && NULL != this->Cursor->next)
    {
        this->Cursor = this->Cursor->next;
        return true;
    }
    return false;
}

bool DLL_Cursor_prev(DLL* this)
{
    assert(NULL != this);
    if(NULL != this->Cursor && NULL != this->Cursor->prev)
    {
        this->Cursor = this->Cursor->prev;
        return true;
    }
    return false;
}

bool DLL_Find_if(DLL* this, Data_T key)
{
    assert(NULL != this);
    DLL_Node* it = this->first;
    while(NULL != it)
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

bool DLL_Find(DLL* this, Data_T key)
{
    assert(NULL != this);
    DLL_Node* it = this->first;
    while(NULL != it)
    {
        if(it->Data == key)
        {
            return true;
        }
        it = it->next;
    }
    return false;
}