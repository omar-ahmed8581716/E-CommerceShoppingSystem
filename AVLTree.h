#pragma once

#include "Common.h"

struct AVLNode
{
    Product data;
    AVLNode* left;
    AVLNode* right;
    int height;
};

class AVLTree
{
private:
    AVLNode* root = NULL;

    int GetHeight(AVLNode* node)
    {
        if (node == NULL)
        {
            return 0;
        }

        return node->height;
    }

    int GetBalanceFactor(AVLNode* node)
    {
        if (node == NULL)
        {
            return 0;
        }

        return GetHeight(node->left) - GetHeight(node->right);
    }

    void UpdateHeight(AVLNode* node)
    {
        if (node == NULL)
        {
            return;
        }

        int leftH  = GetHeight(node->left);
        int rightH = GetHeight(node->right);

        int maxChildHeight = leftH;

        if (rightH > leftH)
        {
            maxChildHeight = rightH;
        }

        node->height = 1 + maxChildHeight;
    }
    
    AVLNode* RotateRight(AVLNode* y)
    {
        AVLNode* x = y->left;
        AVLNode* temp = x->right;

        x->right = y;
        y->left = temp;

        UpdateHeight(y);
        UpdateHeight(x);

        return x;
    }

    AVLNode* RotateLeft(AVLNode* x)
    {
        AVLNode* y = x->right;
        AVLNode* temp = y->left;

        y->left = x;
        x->right = temp;

        UpdateHeight(x);
        UpdateHeight(y);

        return y;
    }

    AVLNode* InsertHelper(AVLNode* node, Product p)
    {
        if (node == NULL)
        {
            AVLNode* newNode = new AVLNode();
            newNode->data = p;
            newNode->height = 1;
            newNode->left = NULL;
            newNode->right = NULL;
            return newNode;
        }

        if (p.id < node->data.id)
        {
            node->left = InsertHelper(node->left, p);
        }
        else if (p.id > node->data.id)
        {
            node->right = InsertHelper(node->right, p);
        }
        else
        {
            cout << " Sorry, this ID already exists.\n";
            return node;
        }

        UpdateHeight(node);
        int balance = GetBalanceFactor(node);

        // Left Left Case
        if (balance > 1 && p.id < node->left->data.id)
        {
            return RotateRight(node);
        }

        // Right Right Case
        if (balance < -1 && p.id > node->right->data.id)
        {
            return RotateLeft(node);
        }

        // Left Right Case
        if (balance > 1 && p.id > node->left->data.id)
        {
            node->left = RotateLeft(node->left);
            return RotateRight(node);
        }

        // Right Left Case
        if (balance < -1 && p.id < node->right->data.id)
        {
            node->right = RotateRight(node->right);
            return RotateLeft(node);
        }

        return node;
    }

    AVLNode* GetMinNode(AVLNode* node)
    {
        AVLNode* current = node;

        while (current != NULL && current->left != NULL)
        {
            current = current->left;
        }

        return current;
    }

    AVLNode* DeleteHelper(AVLNode* node, int id, bool& deleted)
    {
        if (node == NULL)
        {
            return NULL;
        }

        if (id < node->data.id)
        {
            node->left = DeleteHelper(node->left, id, deleted);
        }
        else if (id > node->data.id)
        {
            node->right = DeleteHelper(node->right, id, deleted);
        }
        else
        {
            deleted = true;

            if (node->left == NULL || node->right == NULL)
            {
                AVLNode* child = (node->left != NULL) ? node->left : node->right;

                if (child == NULL)
                {
                    delete node;
                    return NULL;
                }
                else
                {
                    delete node;
                    return child;
                }
            }
            else
            {
                AVLNode* successor = GetMinNode(node->right);
                node->data = successor->data;
                bool dummy = false;
                node->right = DeleteHelper(node->right, successor->data.id, dummy);
            }
        }

        if (node == NULL)
        {
            return NULL;
        }

        UpdateHeight(node);
        int balance = GetBalanceFactor(node);

        // Left Left Case
        if (balance > 1 && GetBalanceFactor(node->left) >= 0)
        {
            return RotateRight(node);
        }

        // Left Right Case
        if (balance > 1 && GetBalanceFactor(node->left) < 0)
        {
            node->left = RotateLeft(node->left);
            return RotateRight(node);
        }

        // Right Right Case
        if (balance < -1 && GetBalanceFactor(node->right) <= 0)
        {
            return RotateLeft(node);
        }

        // Right Left Case
        if (balance < -1 && GetBalanceFactor(node->right) > 0)
        {
            node->right = RotateRight(node->right);
            return RotateLeft(node);
        }

        return node;
    }

    AVLNode* SearchHelper(AVLNode* node, int id)
    {
        if (node == NULL || node->data.id == id) // First Element
        {
            return node;
        }

        if (id < node->data.id) // Not First Elemetn
        {
            return SearchHelper(node->left, id);
        }

        return SearchHelper(node->right, id);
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

    void InOrderHelper(AVLNode* node) // Print Data Ordering مترتبة 
    {
        if (node == NULL)
        {
            return;
        }

        InOrderHelper(node->left);   // Lift
        PrintProduct(node->data);    // Root 
        InOrderHelper(node->right);  // Right
    }

    void ClearHelper(AVLNode* node)
    {
        if (node == NULL)
        {
            return;
        }

        ClearHelper(node->left);
        ClearHelper(node->right);
        delete node;
    }

public:

    ~AVLTree() // Distructour
    {
        ClearAll();
    }

    bool IsEmpty()
    {
        return root == NULL;
    }

    void Insert(Product P)
    {
        root = InsertHelper(root, P);
    }

    bool DeleteById(int id)
    {
        if (root == NULL)
        {
            cout << " ==== Catalog is empty ==== \n";
            return false;
        }

        bool deleted = false;
        root = DeleteHelper(root, id, deleted);

        if (!deleted)
        {
            cout << " Sorry , this Product not found \n";
            return false;
        }

        return true;
    }

    AVLNode* SearchById(int id)
    {
        return SearchHelper(root, id);
    }

    void DisplayInOrder()
    {
        if (root == NULL)
        {
            cout << " ==== Catalog is empty ==== \n";
            return;
        }

        InOrderHelper(root);
    }

    void ClearAll()
    {
        ClearHelper(root);
        root = NULL;
    }
};