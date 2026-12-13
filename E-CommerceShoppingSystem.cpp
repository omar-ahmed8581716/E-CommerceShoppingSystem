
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

// Main Data Structures (Objects)
SinglyLinkedList Products;
DoublyLinkedList Cart;
Stack RecentlyViewed;
Queue Orders;
AVLTree ProductsAVL;
HashTable ProductsHash;
Graph ProductsGraph;

int NextOrderID = 0;  // Create Id Number to each Order

void UpdateCopies(Product P)
{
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
}

void AddProduct()
{
    Product P;

    cout << "\n * Enter Product ID : ";
    cin >> P.id;

    if (ProductsAVL.SearchById(P.id) != NULL) // to get it by o(log n) saving time
    {
        cout << "\n This ID already exists \n";
        return;
    }

    cout << " * Enter Product Name : ";
    getline(cin >> ws, P.name); // to get all string (include spaces)

    cout << " * Enter Product Price : ";
    cin >> P.price;

    cout << " * Enter Product Quantity : ";
    cin >> P.quantity;

    cout << " * Enter Product Category : ";
    getline(cin >> ws, P.category);

    Products.InsertEnd(P);
    ProductsAVL.Insert(P);
    ProductsHash.Insert(P);
    ProductsGraph.AddVertex(P);

    cout << "\n Product Added Successfully \n";
}

void SearchProduct()
{
    int id;

    cout << "\n Please Enter Product ID : ";
    cin >> id;

    AVLNode* avlResult = ProductsAVL.SearchById(id);

    if (avlResult == NULL)
    {
        cout << "\n Sorry , this Product Not Found!\n";
        return;
    }

    cout << "\n=============================\n";
    cout << " * ID : " << avlResult->data.id << endl;
    cout << " * Name : " << avlResult->data.name << endl;
    cout << " * Price : " << avlResult->data.price << endl;
    cout << " * Quantity : " << avlResult->data.quantity << endl;

    // search for a specific product, then last product you saw it
    RecentlyViewed.push(avlResult->data);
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

    Products.UpdateProduct(id, name, price, quantity, category);

    Product UpdatedProduct = node->data;
    UpdatedProduct.name = name;
    UpdatedProduct.price = price;
    UpdatedProduct.quantity = quantity;
    UpdatedProduct.category = category;

    UpdateCopies(UpdatedProduct); // To Update Product in All Files 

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

    Products.DeleteById(id);
    ProductsAVL.DeleteById(id);
    ProductsHash.DeleteById(id);
    ProductsGraph.RemoveVertex(id);
    Cart.deleteById(id);     // case if Product Find in Shopping Cart 

    cout << "\n Product Deleted Successfully \n";
}

void AddToCart()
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

    if (node->data.quantity <= 0)
    {
        cout << "\n This Product Is Out Of Stock \n";
        return;
    }

    Cart.InsertEnd(node->data);

    cout << "\n Product Added To Cart \n";
}

void PlaceOrder()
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

    if (quantity <= 0 || quantity > node->data.quantity) // quantity must Largest than 0 , and less than quantity in Stock 
    {
        cout << "\n Invalid Quantity or Not Enough Stock \n";
        return;
    }

    Order NewOrder;

    NextOrderID++;
    NewOrder.orderId = NextOrderID;
    NewOrder.customerId = customerId;
    NewOrder.productId  = productId;
    NewOrder.quantity   = quantity;
    NewOrder.totalPrice = node->data.price * quantity; // Price * quantity

    Orders.Enqueue(NewOrder);

    Product UpdatedProduct = node->data;
    UpdatedProduct.quantity -= quantity;  // Update quantity in stock 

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

void ConnectProducts()
{
    int sourceId, destinationId;

    cout << "\n * Enter First Product ID : ";
    cin >> sourceId;

    cout << " * Enter Second Product ID : ";
    cin >> destinationId;

    if (ProductsGraph.AddEdge(sourceId, destinationId))
        cout << "\n Products Connected Successfully \n";
}

void ShowMenu()
{
    cout << "\n========== E-COMMERCE SYSTEM ==========\n";
    cout << " [1] Display Products\n";
    cout << " [2] Add Product\n";
    cout << " [3] Search Product\n";
    cout << " [4] Update Product\n";
    cout << " [5] Delete Product\n";
    cout << " [6] Shopping Cart\n";
    cout << " [7] Recently Viewed Products\n";
    cout << " [8] Orders\n";
    cout << " [9] Products Graph\n";
    cout << "[10] Display Hash Table\n";
    cout << "[11] Display AVL Tree\n";
    cout << "[12] Exit\n";
    cout << "=======================================\n";
    cout << " Enter Your Choice : ";
}

int main()
{
    int choice;

    do
    {
        ShowMenu();
        cin >> choice;

        switch (choice)
        {
        case 1:
        {
            cout << "\n--- Products Catalog ---\n";
            Products.Display();
            break;
        }
        case 2:
        {
            AddProduct();
            break;
        }
        case 3:
        {
            SearchProduct();
            break;
        }
        case 4:
        {
            UpdateProduct();
            break;
        }
        case 5:
        {
            DeleteProduct();
            break;
        }
        case 6:
        {
            cout << "\n--- Shopping Cart ---\n";
            AddToCart();
            break;
        }

        case 7:
        {
            cout << "\n--- Recently Viewed ---\n";
            RecentlyViewed.display();
            break;
        }

        case 8:
        {
            cout << "\n--- Orders ---\n";
            PlaceOrder();
            break;
        }

        case 9:
        {
            cout << "\n--- Products Graph ---\n";
            ConnectProducts();
            break;
        }
        case 10:
        {
            cout << "\n--- Hash Table ---\n";
            ProductsHash.Display();
            break;
        }
        case 11:
        {
            cout << "\n--- AVL Tree ---\n";
            ProductsAVL.DisplayInOrder();
            break;
        }
        case 0:
        {
            cout << "\nThank You For Using Our System!\n";
            break;
        }
        default:
            cout << "\nInvalid Choice! Try Again.\n";
        }

    } while (choice != 0);

    return 0;
}
