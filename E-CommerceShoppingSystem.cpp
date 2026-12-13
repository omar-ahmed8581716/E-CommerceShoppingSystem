#include <iostream>
#include <string>

#include "Common.h"
#include "SinglyLinkedList.h"
#include "DoublyLinkedList.h"
#include "Stack.h"
#include "Queue.h"
#include "AVLTree.h"
#include "HashTable.h"
#include "Graph.h"

using namespace std;

// Main Data Structures
SinglyLinkedList Products;
DoublyLinkedList Cart;
Stack RecentlyViewed;
Queue Orders;
AVLTree ProductsAVL;
HashTable ProductsHash;
Graph ProductsGraph;

int NextOrderID = 0; // Get Order Id 

// Array To use it in Linear Search, Binary Search, Sorting
Product Catalog[100];
int CatalogCount = 0;

void UpdateCopies(Product P)
{ 
    // Prodcut Found in Avl,Hash , Graph , shopping Cart

    AVLNode* avlNode = ProductsAVL.SearchById(P.id);
    if (avlNode != NULL)
        avlNode->data = P;

    HashNode* hashNode = ProductsHash.SearchById(P.id);
    if (hashNode != NULL)
        hashNode->data = P;

    VertexNode* graphNode = ProductsGraph.SearchById(P.id);
    if (graphNode != NULL)
        graphNode->data = P;

    DLLNode* cartNode = Cart.SearchById(P.id);
    if (cartNode != NULL)
        cartNode->data = P;

    for (int i = 0; i < CatalogCount; i++) 
    {
        if (Catalog[i].id == P.id)
        {
            Catalog[i] = P;
            break;
        }
    }
}

void AddProduct()
{  
    // Check Size Of Stock (Array)
    if (CatalogCount >= 100)
    {
        cout << "\n Catalog is full \n";
        return;
    }

    Product P;

    cout << "\n * Enter Product ID : ";
    cin >> P.id;

    if (ProductsAVL.SearchById(P.id) != NULL)
    {
        cout << "\n This ID already exists \n";
        return;
    }

    cout << " * Enter Product Name : ";
    getline(cin >> ws, P.name);   

    cout << " * Enter Product Price : ";
    cin >> P.price;

    cout << " * Enter Product Quantity : ";
    cin >> P.quantity;

    cout << " * Enter Product Category : ";
    getline(cin >> ws, P.category);

    // Add Prodcut to Structures 
    Products.InsertEnd(P);       // to Singly Linked List
    ProductsAVL.Insert(P);       // to AVL Tree
    ProductsHash.Insert(P);      // to Hash Table
    ProductsGraph.AddVertex(P);  // to Graph

    Catalog[CatalogCount] = P;  // to stock (array)
    CatalogCount++;

    cout << "\n Product Added Successfully \n";
}

void SearchProduct()
{
    int id;

    cout << "\n Please Enter Product ID : ";
    cin >> id;

    AVLNode* node = ProductsAVL.SearchById(id);

    if (node == NULL)
    {
        cout << "\n Sorry, this Product Not Found \n";
        return;
    }

    cout << "\n =============================\n";
    cout << " * ID       : " << node->data.id << endl;
    cout << " * Name     : " << node->data.name << endl;
    cout << " * Price    : " << node->data.price << endl;
    cout << " * Quantity : " << node->data.quantity << endl;
    cout << " * Category : " << node->data.category << endl;

    // If Product is Found , then tha last Product is Viewed
    RecentlyViewed.push(node->data);
}

void UpdateProduct()
{
    int id;
    string name, category;
    double price;
    int quantity;

    cout << "\n * Enter Product ID : ";
    cin >> id;

    AVLNode* node = ProductsAVL.SearchById(id);

    if (node == NULL)
    {
        cout << "\n Sorry this Product Not Found \n";
        return;
    }

    cout << " * Enter New Name : ";
    getline(cin >> ws, name);

    cout << " * Enter New Price : ";
    cin >> price;

    cout << " * Enter New Quantity : ";
    cin >> quantity;

    cout << " * Enter New Category : ";
    getline(cin >> ws, category);

    // Update Product in Singly Linked List
    Products.UpdateProduct(id, name, price, quantity, category);

    // Copy from This New Copy to add it to all Structures 
    Product UpdatedProduct = node->data;

    UpdatedProduct.name = name;
    UpdatedProduct.price = price;
    UpdatedProduct.quantity = quantity;
    UpdatedProduct.category = category;

    // Update Product Copies in all Data Structures
    UpdateCopies(UpdatedProduct);

    cout << "\n Product Updated Successfully \n";
}

void DeleteProduct()
{
    int id;

    cout << "\n * Enter Product ID : ";
    cin >> id;

    if (ProductsAVL.SearchById(id) == NULL)
    {
        cout << "\n Sorry this Product Not Found \n";
        return;
    }
    // Delete Product Copies from all Data Structures
    Products.DeleteById(id);
    ProductsAVL.DeleteById(id);
    ProductsHash.DeleteById(id);
    ProductsGraph.RemoveVertex(id);
    Cart.deleteById(id);

    // Delete Product from Array
    for (int i = 0; i < CatalogCount; i++)
    {
        if (Catalog[i].id == id)  
        {
            for (int j = i; j < CatalogCount - 1; j++)
                Catalog[j] = Catalog[j + 1]; // Shift To Elementes

            CatalogCount--;
            break;
        }
    }

    cout << "\n Product Deleted Successfully \n";
}

void AddToShoppingCart()
{
    int id;

    cout << "\n * Enter Product ID : ";
    cin >> id;

    AVLNode* node = ProductsAVL.SearchById(id);

    if (node == NULL)
    {
        cout << "\n Sorry Product Not Found \n";
        return;
    }

    if (node->data.quantity <= 0) // check Product quantity in stock
    {
        cout << "\n This Product Is Out Of Stock \n";
        return;
    }

    Cart.InsertEnd(node->data);

    cout << "\n Product Added To Cart \n";
}

void PlaceOrder() // Create a new Order in place it in Queue
{
    int productId, customerId, quantity;

    cout << "\n * Enter Customer ID : ";
    cin >> customerId;

    cout << " * Enter Product ID : ";
    cin >> productId;

    AVLNode* node = ProductsAVL.SearchById(productId);

    if (node == NULL)
    {
        cout << "\n Sorry this Product Not Found \n";
        return;
    }

    cout << " * Enter Quantity : ";
    cin >> quantity;
     
     // check Product quantity in stock
    if (quantity <= 0 || quantity > node->data.quantity)
    {
        cout << "\n Invalid Quantity or Not Enough Stock \n";
        return;
    }

    Order NewOrder;

    NextOrderID++;

    NewOrder.orderId    = NextOrderID;
    NewOrder.customerId = customerId;
    NewOrder.productId  = productId;
    NewOrder.quantity   = quantity;
    NewOrder.totalPrice = node->data.price * quantity;

    Orders.Enqueue(NewOrder); // Add a product in end of Queue

    Product UpdatedProduct = node->data;   // Copy from a new prodcut
    UpdatedProduct.quantity -= quantity;  //  Delete quantity from stock

    Products.UpdateProduct(
        productId,
        UpdatedProduct.name,
        UpdatedProduct.price,
        UpdatedProduct.quantity,
        UpdatedProduct.category
    );

    UpdateCopies(UpdatedProduct);

    cout << "\n Order Added Successfully \n";
}

void ConnectProducts()  // Create Relationship Between Two Product
{
    int sourceId, destinationId;

    cout << "\n * Enter First Product ID : ";
    cin >> sourceId;

    cout << " * Enter Second Product ID : ";
    cin >> destinationId;

    if (ProductsGraph.AddEdge(sourceId, destinationId))
        cout << "\n Products Connected Successfully \n";
}

void BubbleSortProducts() // Sort the elements in array , to use it in Binary search
{
    for (int i = 0; i < CatalogCount - 1; i++)
    {
        for (int j = 0; j < CatalogCount - i - 1; j++)
        {
            if (Catalog[j].id > Catalog[j + 1].id)
            {
                Product temp = Catalog[j];
                Catalog[j] = Catalog[j + 1];
                Catalog[j + 1] = temp;
            }
        }
    }
}

void BinarySearchProduct()
{
    if (CatalogCount == 0)
    {
        cout << "\n Catalog is empty \n";
        return;
    }

    BubbleSortProducts();  // First Sorting The Elements in Array

    int id;

    cout << "\n Enter Product ID : ";
    cin >> id;

    int left = 0;
    int right = CatalogCount - 1;
    int middle;

    while (left <= right)
    {
        middle = left + right  / 2;

        if (Catalog[middle].id == id)
        {
            cout << "\n Product Found:\n";
            cout << " * ID       : " << Catalog[middle].id << endl;
            cout << " * Name     : " << Catalog[middle].name << endl;
            cout << " * Price    : " << Catalog[middle].price << endl;
            cout << " * Quantity : " << Catalog[middle].quantity << endl;
            cout << " * Category : " << Catalog[middle].category << endl;
            return;
        }

        if (Catalog[middle].id < id)
            left = middle + 1;
        else
            right = middle - 1;
    }

    cout << "\n Product Not Found!\n";
}

void ShowMenu()
{
    cout << "\n========== E-COMMERCE SYSTEM ==========\n\n";
    cout << " [1] Display Products\n";
    cout << " [2] Add Product\n";
    cout << " [3] Search Product (AVL)\n";
    cout << " [4] Update Product\n";
    cout << " [5] Delete Product\n";
    cout << " [6] Add Product To Cart\n";
    cout << " [7] Display Shopping Cart\n";
    cout << " [8] Recently Viewed Products\n";
    cout << " [9] Peek Recently Viewed\n";
    cout << "[10] Pop Recently Viewed\n";
    cout << "[11] Place Order\n";
    cout << "[12] Display Orders\n";
    cout << "[13] Peek Next Order\n";
    cout << "[14] Dequeue Order\n";
    cout << "[15] Display Products Graph\n";
    cout << "[16] Connect Products\n";
    cout << "[17] Display Hash Table\n";
    cout << "[18] Display AVL Tree\n";
    cout << "[19] Linear Search\n";
    cout << "[20] Binary Search\n";
    cout << " [0] Exit\n\n";
    cout << "=======================================\n";
    cout << " Enter Your Choice : ";
}

int main()
{
    int choice;

    do
    {
        ShowMenu();

        switch (choice)
        {
        case 1:
            Products.Display();
            break;

        case 2:
            AddProduct();
            break;

        case 3:
            SearchProduct();
            break;

        case 4:
            UpdateProduct();
            break;

        case 5:
            DeleteProduct();
            break;

        case 6:
            AddToShoppingCart();
            break;

        case 7:
            Cart.DisplayForward();
            break;

        case 8:
            RecentlyViewed.display();
            break;

        case 9:
            if (RecentlyViewed.IsEmpty())
                cout << "\n Stack is empty \n";
            else
            {
                Product P = RecentlyViewed.peek();
                cout << "\n Product ID   : " << P.id << endl;
                cout << " Product Name : " << P.name << endl;
            }
            break;

        case 10:
            RecentlyViewed.pop();
            break;

        case 11:
            PlaceOrder();
            break;

        case 12:
            Orders.Display();
            break;

        case 13:
            if (Orders.IsEmpty())
                cout << "\n Queue is empty \n";
            else
            {
                Order O = Orders.Peek();
                cout << "\n Next Order ID : " << O.orderId << endl;
                cout << " Customer ID   : " << O.customerId << endl;
                cout << " Product ID    : " << O.productId << endl;
                cout << " Quantity      : " << O.quantity << endl;
                cout << " Total Price   : " << O.totalPrice << endl;
            }
            break;

        case 14:
            Orders.Dequeue();
            break;

        case 15:
            ProductsGraph.Display();
            break;

        case 16:
            ConnectProducts();
            break;

        case 17:
            ProductsHash.Display();
            break;

        case 18:
            ProductsAVL.DisplayInOrder();
            break;

        case 19:
        {
            int id;
            bool found = false;

            cout << "\n Enter Product ID : ";
            cin >> id;

            for (int i = 0; i < CatalogCount; i++)
            {
                if (Catalog[i].id == id)
                {
                    cout << "\n Product Found:\n";
                    cout << " ID       : " << Catalog[i].id << endl;
                    cout << " Name     : " << Catalog[i].name << endl;
                    cout << " Price    : " << Catalog[i].price << endl;
                    cout << " Quantity : " << Catalog[i].quantity << endl;
                    found = true;
                    break;
                }
            }

            if (!found)
                cout << "\n Product Not Found!\n";

            break;
        }

        case 20:
            BinarySearchProduct();
            break;

        case 0:
            cout << "\n Thank You For Using Our System \n";
            break;

        default:
            cout << "\n Invalid Choice Try Again \n";
        }

    } while (choice != 0);

    return 0;
}
