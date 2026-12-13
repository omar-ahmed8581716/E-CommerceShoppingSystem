#pragma once

#include "Common.h"

struct StackNode {
    Product data;
    StackNode* next;
};

class Stack
{
private:
    StackNode* top = NULL;

public:

    ~Stack()
    {
        clearAll();
    }

    bool IsEmpty()
    {
        return top == NULL;
    }

    void push(Product P)
    {
        StackNode* newNode = new StackNode();

        newNode->data = P;
        newNode->next = top;
        top = newNode;
    }

    bool pop() // Delete First Element , Top Element
    {
        if (IsEmpty()) 
        {
            cout << " ==== Stack is empty ==== \n";
            return false;
        }

        StackNode* temp = top;
        top = top->next;
        delete temp;
        return true;
    }

    Product peek() // Get Detalis of Top Element
    {
        if (IsEmpty())
        {
            cout << " ==== Stack is empty ==== \n";
            return Product();    // Return Defult Data
        }

        return top->data;
    }

    void display()
    {
        if (IsEmpty()) 
        {
            cout << " ==== Stack is empty ==== \n";
            return;
        }

        StackNode* current = top;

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

    void clearAll() 
    {
        StackNode* current = top;

        while (current != NULL) 
        {
            StackNode* nextNode = current->next;
            delete current;
            current = nextNode;
        }

        top = NULL;
    }
};