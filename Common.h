#pragma once
// this File include Structures (Product,Customer,Order)

#include <iostream> 

using namespace std;  

struct Product {
    int id = 0;
    string name = "";
    double price = 0.0;
    int quantity = 0;
    string category = "";

    Product() {}

    Product(int pId, string pName, double pPrice, int pQuantity, string pCategory) {
        id = pId;
        name = pName;
        price = pPrice;
        quantity = pQuantity;
        category = pCategory;
    }
};

struct Customer {
    int id = 0;
    string name = "";
    string phone = "";
};

struct Order {
    int orderId = 0;
    int customerId = 0;
    int productId = 0;
    int quantity = 0;
    double totalPrice = 0.0;
};

