#pragma once

#include "Common.h"

struct EdgeNode
{
    int destId;
    int weight;
    EdgeNode* next;

    EdgeNode(int dest, int w)
    {
        destId = dest;
        weight = w;
        next = NULL;
    }
};

struct VertexNode
{
    int id;
    Product data;
    EdgeNode* adjHead;
    VertexNode* next;

    VertexNode(int vertexId, Product item)
    {
        id = vertexId;
        data = item;
        adjHead = NULL;
        next = NULL;
    }
};

class Graph
{
private:
    VertexNode* head = NULL;

    VertexNode* FindVertex(int id)
    {
        VertexNode* current = head;
        while (current != NULL)
        {
            if (current->id == id)
            {
                return current;
            }
            current = current->next;
        }
        return NULL;
    }

    void ClearEdges(EdgeNode* edgeHead)
    {
        EdgeNode* current = edgeHead;
        while (current != NULL)
        {
            EdgeNode* nextEdge = current->next;
            delete current;
            current = nextEdge;
        }
    }

    void RemoveEdgeFromVertex(VertexNode* srcVertex, int destId)
    {
        if (srcVertex == NULL)
        {
            return;
        }

        EdgeNode* current = srcVertex->adjHead;
        EdgeNode* prev = NULL;

        while (current != NULL)
        {
            if (current->destId == destId)
            {
                if (prev == NULL)
                {
                    srcVertex->adjHead = current->next;
                }
                else
                {
                    prev->next = current->next;
                }
                delete current;
                return;
            }
            prev = current;
            current = current->next;
        }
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

    ~Graph()
    {
        ClearAll();
    }

    bool IsEmpty()
    {
        return head == NULL;
    }

    bool AddVertex(Product p)
    {
        if (FindVertex(p.id) != NULL)
        {
            cout << " Sorry, this ID already exists.\n";
            return false;
        }

        VertexNode* newVertex = new VertexNode(p.id, p);
        newVertex->next = head;
        head = newVertex;
        return true;
    }

    bool AddEdge(int srcId, int destId, int weight = 1)
    {
        VertexNode* srcVertex = FindVertex(srcId);
        VertexNode* destVertex = FindVertex(destId);

        if (srcVertex == NULL || destVertex == NULL)
        {
            cout << " Sorry, source or destination vertex not found.\n";
            return false;
        }

        EdgeNode* temp = srcVertex->adjHead;
        while (temp != NULL)
        {
            if (temp->destId == destId)
            {
                temp->weight = weight;
                return true;
            }
            temp = temp->next;
        }

        EdgeNode* newEdge = new EdgeNode(destId, weight);
        newEdge->next = srcVertex->adjHead;
        srcVertex->adjHead = newEdge;
        return true;
    }

    bool RemoveEdge(int srcId, int destId)
    {
        VertexNode* srcVertex = FindVertex(srcId);
        if (srcVertex == NULL)
        {
            cout << " Sorry, source vertex not found.\n";
            return false;
        }

        EdgeNode* temp = srcVertex->adjHead;
        while (temp != NULL)
        {
            if (temp->destId == destId)
            {
                RemoveEdgeFromVertex(srcVertex, destId);
                return true;
            }
            temp = temp->next;
        }

        cout << " Sorry, edge not found.\n";
        return false;
    }

    bool RemoveVertex(int id)
    {
        if (head == NULL)
        {
            cout << " ==== Graph is empty ==== \n";
            return false;
        }

        VertexNode* current = head;
        VertexNode* prev = NULL;

        while (current != NULL && current->id != id)
        {
            prev = current;
            current = current->next;
        }

        if (current == NULL)
        {
            cout << " Sorry , this Product not found.\n";
            return false;
        }

        // Remove incoming edges pointing to this vertex
        VertexNode* runner = head;
        while (runner != NULL)
        {
            if (runner != current)
            {
                RemoveEdgeFromVertex(runner, id);
            }
            runner = runner->next;
        }

        // Unlink vertex from vertices list
        if (prev == NULL)
        {
            head = current->next;
        }
        else
        {
            prev->next = current->next;
        }

        ClearEdges(current->adjHead);
        delete current;
        return true;
    }

    VertexNode* SearchById(int id)
    {
        return FindVertex(id);
    }

    void Display()
    {
        if (head == NULL)
        {
            cout << " ==== Graph is empty ==== \n";
            return;
        }

        VertexNode* currentVertex = head;
        while (currentVertex != NULL)
        {
            PrintProduct(currentVertex->data);
            cout << "   Edges from ID " << currentVertex->id << ": ";

            EdgeNode* edge = currentVertex->adjHead;
            if (edge == NULL)
            {
                cout << "None";
            }
            else
            {
                while (edge != NULL)
                {
                    cout << "[-> " << edge->destId << " (w:" << edge->weight << ")]";
                    if (edge->next != NULL)
                    {
                        cout << " , ";
                    }
                    edge = edge->next;
                }
            }
            cout << "\n ====================================== \n";
            currentVertex = currentVertex->next;
        }
    }

    void ClearAll()
    {
        VertexNode* current = head;
        while (current != NULL)
        {
            VertexNode* nextVertex = current->next;
            ClearEdges(current->adjHead);
            delete current;
            current = nextVertex;
        }
        head = NULL;
    }
};