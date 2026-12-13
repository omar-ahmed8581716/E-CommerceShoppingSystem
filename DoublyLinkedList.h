#pragma once

#include "Common.h"

struct DLLNode
{
    Product data;
    DLLNode* next;
    DLLNode* prev;
};

class DoublyLinkedList
{
private:
    DLLNode* head = NULL;
    DLLNode* tail = NULL;

public:

    ~DoublyLinkedList()
    {
        clearAll();
    }

    bool IsEmpty()
    {
        return head == NULL;
    }

    bool IsDuplicate(int id)
    {
        DLLNode* current = head;

        while (current != NULL)
        {
            if (current->data.id == id)
            {
                return true;
            }
            current = current->next;
        }

        return false;
    }

    void InsertFront(Product P)
    {
        if (IsDuplicate(P.id))
        {
            cout << " Sorry, this ID already exists.\n";
            return;
        }

        DLLNode* newNode = new DLLNode();
        newNode->data = P;
        newNode->next = NULL;
        newNode->prev = NULL;

        if (head == NULL)
        {
            head = tail = newNode;
            return;
        }

        newNode->next = head;
        head->prev = newNode;
        head = newNode;
    }
    
    void InsertEnd(Product P)
    {
        if (IsDuplicate(P.id))
        {
            cout << " Sorry, this ID already exists.\n";
            return;
        }

        DLLNode* newNode = new DLLNode();
        newNode->data = P;
        newNode->next = NULL;
        newNode->prev = NULL;

        if (tail == NULL)
        {
            head = tail = newNode;
            return;
        }

        tail->next = newNode;
        newNode->prev = tail;
        tail = newNode;
    }
    
    void DisplayForward()
    {
        if (head == NULL)
        {
            cout << " ==== Catalog is empty ==== \n";
            return;
        }

        DLLNode* current = head;

        while (current != NULL)
        {
            cout << " * ID   : " << current->data.id << endl;
            cout << " * Name : " << current->data.name << endl;
            cout << " * Price : " << current->data.price << endl;
            cout << " * Quantity : " << current->data.quantity << endl;
            cout << " * Category : " << current->data.category << endl;
            cout << "\n ====================== \n";
            current = current->next;
        }
    }

    void DisplayBackward()
    {
        if (tail == NULL)
        {
            cout << " ==== Catalog is empty ==== \n";
            return;
        }

        DLLNode* current = tail;

        while (current != NULL)
        {
            cout << " * ID   : " << current->data.id << endl;
            cout << " * Name : " << current->data.name << endl;
            cout << " * Price : " << current->data.price << endl;
            cout << " * Quantity : " << current->data.quantity << endl;
            cout << " * Category : " << current->data.category << endl;
            cout << "\n ====================== \n";
            current = current->prev;
        }
    }
   
    DLLNode* SearchById(int id)
    {
        DLLNode* current = head;
        while (current != NULL)
        {
            if (current->data.id == id) 
            {
                return current;
            }
            current = current->next;
        }
        return NULL;
    }

    bool deleteById(int id) 
    {
        if (head == NULL) 
        {
            cout << " List is empty.\n";
            return false;
        }

        DLLNode* current = head;

        while (current != NULL && current->data.id != id) 
        {
            current = current->next;
        }

        if (current == NULL)
        {
            cout << " Sorry , this Product not found.\n";
            return false;
        }

        if (current == head && current == tail) // One Element in List
        {
            head = tail = NULL;
        }

        else if (current == head)
        {
            head = head->next;
            head->prev = NULL;
        }
        else if (current == tail)
        {
            tail = tail->prev;
            tail->next = NULL;
        }
        else
        {
            current->prev->next = current->next;
            current->next->prev = current->prev;
        }

        delete current;
        return true;
    }

    void clearAll() 
    {
        DLLNode* current = head;

        while (current != NULL) 
        {
            DLLNode* nextNode = current->next;
            delete current;
            current = nextNode;
        }

        head = NULL;
        tail = NULL;
    }
};