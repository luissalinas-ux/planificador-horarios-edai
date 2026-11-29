#include "SLL.h"

SLL* SLL_New()
{
    SLL* this = (SLL*) malloc (sizeof(SLL));
    assert(NULL != this);
    this->Cursor = this->first = this->last = NULL;
    this->len = 0;

    return this;

}

SLL_Node* SLL_New_Node(Data_T Data)
{
    SLL_Node* Item = (SLL_Node*)malloc(sizeof(SLL_Node));
    assert(NULL != Item);
    
    Item->Data = Data;
    Item->next = NULL;

    return Item;
}

void SLL_Delete(SLL**this)
{
    assert(NULL != this && NULL != *this);
    SLL_Make_empty(*this);
    free(*this);
    *this = NULL;
}
void SLL_Push_front(SLL* this, SLL_Node*Item)
{
    assert(NULL != this && NULL != Item);
    if(this->len == 0)
    {
        this->first = this->last = Item;
    }
    else
    {
        Item->next = this->first;
        this->first = Item;   
    }
    this->len++;
}



void SLL_Push_back(SLL* this, SLL_Node* Item)
{
    assert(NULL != this && NULL != Item);
    if(this->len == 0)
    {
        this->first = this->last = Item;
    }
    else
    {
        this->last->next = Item;
        this->last = Item;
    }
    this->len++;
}

// Inserta un nodo justo después de donde apunta this->Cursor
void SLL_Insert(SLL* this, SLL_Node* Item)
{
    assert(NULL != this && NULL != Item);
    if(this->len == 0)
    {
        this->first = this->last = this->Cursor = Item;
        this->len++;
    }
    else if(NULL == this->Cursor || this->Cursor == this->last)
    {
        SLL_Push_back(this, Item);
    }
    else
    {
        Item->next = this->Cursor->next;
        this->Cursor->next = Item;
        this->len++;
    }
}

// Devuelve el dato del nodo apuntado por Cursor (cambiado a Data_T para ser genérico)
Data_T SLL_Get(SLL* this)
{
    assert(NULL != this && NULL != this->Cursor);
    return this->Cursor->Data;
}

void SLL_Pop_front(SLL* this)
{
    assert(NULL != this && this->len > 0);
    SLL_Node* tmp = this->first;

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
    }

    free(tmp);
    this->len--;
}

size_t SLL_Len(SLL* this)
{
    assert(NULL != this);
    return this->len;
}

bool SLL_Is_empty(SLL* this)
{
    assert(NULL != this);
    return (this->len == 0);
}

void SLL_Make_empty(SLL* this)
{
    assert(NULL != this);
    while(this->len > 0)
    {
        SLL_Pop_front(this);
    }
}

void SLL_Cursor_front(SLL* this)
{
    assert(NULL != this);
    this->Cursor = this->first;
}

void SLL_Cursor_back(SLL* this)
{
    assert(NULL != this);
    this->Cursor = this->last;
}

bool SLL_Cursor_next(SLL* this)
{
    assert(NULL != this);
    if(NULL != this->Cursor && NULL != this->Cursor->next)
    {
        this->Cursor = this->Cursor->next;
        return true;
    }
    return false;
}

// Deja el Cursor apuntando al nodo encontrado si existe
bool SLL_Find_if(SLL* this, Data_T key)
{
    assert(NULL != this);
    SLL_Node* it = this->first;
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

// Solo verifica si el dato existe sin mover el Cursor
bool SLL_Find(SLL* this, Data_T key)
{
    assert(NULL != this);
    SLL_Node* it = this->first;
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