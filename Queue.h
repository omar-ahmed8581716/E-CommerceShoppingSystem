#pragma once

#include "Common.h"

struct QueueNode
{
    Order data;
    QueueNode* next = NULL;
};

class Queue
{
private:
    QueueNode* front = NULL;
    QueueNode* rear = NULL;

public:

    Queue()
    {
        front = rear = NULL;
    }

    Queue(Queue&) = delete;

    Queue& operator=(Queue&) = delete;

    ~Queue()
    {
        ClearAll();
    }

    bool IsEmpty()
    {
        return front == NULL;
    }

    void Enqueue(Order order)
    {
        QueueNode* newNode = new QueueNode();
        newNode->data = order;
        newNode->next = NULL;

        if (IsEmpty())
        {
            front = rear = newNode;
            return;
        }

        rear->next = newNode;
        rear = newNode;
    }

    bool Dequeue()
    {
        if (IsEmpty())
        {
            cout << " ==== Queue is empty ==== \n";
            return false;
        }

        if (front == rear)
        {
            delete front;
            front = rear = NULL;
            return true;
        }

        QueueNode* temp = front;
        front = front->next;
        delete temp;
        return true;
    }

    Order Peek()
    {
        if (IsEmpty())
        {
            cout << " ==== Queue is empty ==== \n";
            return Order();
        }

        return front->data;
    }

    void Display()
    {
        if (IsEmpty())
        {
            cout << " ==== Queue is empty ==== \n";
            return;
        }

        QueueNode* current = front;
        while (current != NULL)
        {
            cout << " * Order ID    : " << current->data.orderId << endl;
            cout << " * Customer ID : " << current->data.customerId << endl;
            cout << " * Product ID  : " << current->data.productId << endl;
            cout << " * Quantity    : " << current->data.quantity << endl;
            cout << " * Total Price : " << current->data.totalPrice << endl;
            cout << "\n ====================== \n";
            current = current->next;
        }
    }

    void ClearAll()
    {
        QueueNode* current = front;
        while (current != NULL)
        {
            QueueNode* nextNode = current->next;
            delete current;
            current = nextNode;
        }
        front = rear = NULL;
    }
};