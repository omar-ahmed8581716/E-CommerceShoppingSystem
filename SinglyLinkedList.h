#pragma once

#include "Common.h"

struct SLLNode
{
    Product data;    // Create Object from Product Struct 
    SLLNode* next;   // Pointer 
};

class SinglyLinkedList
{
private:
    SLLNode* head = NULL;

public:

    ~SinglyLinkedList() // Distructour
    {
        ClearAll();
    }

    bool IsEmpty() 
    {
        return head == NULL;
    }

    bool IsDuplicate(int id) // Is Id Duplicate or Not ? 
    {
        SLLNode* current = head;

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

    void InsertFront(Product& P)
    {
        if (IsDuplicate(P.id))
        {
            cout << " Sorry , this ID already exists. \n";
            return;
        }

        SLLNode* newNode = new SLLNode();

        newNode->data = P;
        newNode->next = head;
        head = newNode;
    }

    void InsertEnd(Product& p)
    {
        if (IsDuplicate(p.id))
        {
            cout << " Sorry , this ID already exists. \n";
            return;
        }

        SLLNode* newNode = new SLLNode();
        newNode->data = p;
        newNode->next = NULL;

        if (head == NULL)   // Is Linked List Empty ? 
        {
            head = newNode;
            return;
        }

        SLLNode* current = head;

        while (current->next != NULL) 
        {
            current = current->next;
        }

        current->next = newNode;
    }

    void Display()
    {
        if (head == NULL) 
        {
            cout << " ==== Catalog is empty ==== \n";
            return;
        }

        SLLNode* current = head;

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

    SLLNode* SearchProduct(int id, string name)
    {
        SLLNode* current = head;

        while (current != NULL) 
        {
            if (current->data.id == id  && current->data.name == name)
            {
                return current;
            }

            current = current->next;
        }
        return NULL;
    }

    bool UpdateProduct(int id, string newName, double newPrice, int newQuantity, string newCategory)
    {
        SLLNode* current = head;

        while (current != NULL)
        {
            if (current->data.id == id)
            {
                current->data.name = newName;
                current->data.price = newPrice;
                current->data.quantity = newQuantity;
                current->data.category = newCategory;

                cout << "\n Okay this Product is updated \n";
                return true;
            }

            current = current->next;
        }
        cout << "\n No this Product not found\n";
        return false;
    }

    bool DeleteById(int id)
    {
        if (head == NULL)
        {
            cout << " Catalog is empty \n";
            return false;
        }

        if (head->data.id == id) // Fisrt Element 
        {
            SLLNode* temp = head;
            head = head->next;
            delete temp;
            return true;
        }

        SLLNode* current = head;

        while (current->next != NULL && current->next->data.id != id)
        {
            current = current->next;
        }

        if (current->next == NULL)
        {
            cout << " Product not found \n";
            return false;
        }

        SLLNode* target = current->next;
        current->next = target->next;
        delete target;
        return true;
    }

    void ClearAll()
    {
        SLLNode* current = head;

        while (current != NULL) 
        {
            SLLNode* nextNode = current->next;
            delete current;
            current = nextNode;
        }

        head = NULL;
    }
};


