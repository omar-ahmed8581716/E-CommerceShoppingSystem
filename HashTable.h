
#pragma once

#include "Common.h"

struct HashNode
{
    Product data;
    HashNode* next;

    HashNode(Product item)
    {
        data = item;
        next = NULL;
    }
};

class HashTable
{
private:
    HashNode** table = NULL;
    int capacity = 0;

    int HashFunction(int id)
    {
        int key = id < 0 ? -id : id;
        return key % capacity;
    }

    void PrintProduct(Product& item)
    {
        cout << " * ID   : " << item.id << endl;
        cout << " * Name : " << item.name << endl;
        cout << " * Price : " << item.price << endl;
        cout << " * Quantity : " << item.quantity << endl;
        cout << " * Category : " << item.category << endl;
        cout << "\n ====================== \n";
    }

public:

    HashTable(int tableCapacity = 11)
    {
        capacity = (tableCapacity > 0) ? tableCapacity : 11;
        table = new HashNode * [capacity];

        for (int i = 0; i < capacity; i++)
        {
            table[i] = NULL;
        }
    }

    ~HashTable()
    {
        ClearAll();
        delete[] table;
        table = NULL;
    }

    bool IsEmpty()
    {
        if (table == NULL)
        {
            return true;
        }

        for (int i = 0; i < capacity; i++)
        {
            if (table[i] != NULL)
            {
                return false;
            }
        }
        return true;
    }

    bool Insert(Product p)
    {
        if (SearchById(p.id) != NULL)
        {
            cout << " Sorry, this ID already exists.\n";
            return false;
        }

        int index = HashFunction(p.id);
        HashNode* newNode = new HashNode(p);
        newNode->next = table[index];
        table[index] = newNode;
        return true;
    }

    HashNode* SearchById(int id)
    {
        if (table == NULL)
        {
            return NULL;
        }

        int index = HashFunction(id);
        HashNode* current = table[index];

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

    bool DeleteById(int id)
    {
        if (IsEmpty())
        {
            cout << " ==== HashTable is empty ==== \n";
            return false;
        }

        int index = HashFunction(id);
        HashNode* current = table[index];
        HashNode* prev = NULL;

        while (current != NULL && current->data.id != id)
        {
            prev = current;
            current = current->next;
        }

        if (current == NULL)
        {
            cout << " Sorry , this Product not found.\n";
            return false;
        }

        if (prev == NULL)
        {
            table[index] = current->next;
        }
        else
        {
            prev->next = current->next;
        }

        delete current;
        return true;
    }

    void Display()
    {
        if (IsEmpty())
        {
            cout << " ==== HashTable is empty ==== \n";
            return;
        }

        for (int i = 0; i < capacity; i++)
        {
            if (table[i] != NULL)
            {
                cout << " --- Bucket [" << i << "] ---\n";
                HashNode* current = table[i];
                while (current != NULL)
                {
                    PrintProduct(current->data);
                    current = current->next;
                }
            }
        }
    }

    void ClearAll()
    {
        if (table == NULL)
        {
            return;
        }

        for (int i = 0; i < capacity; i++)
        {
            HashNode* current = table[i];
            while (current != NULL)
            {
                HashNode* nextNode = current->next;
                delete current;
                current = nextNode;
            }
            table[i] = NULL;
        }
    }
};