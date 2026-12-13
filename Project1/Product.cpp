#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
#include <limits>

#include "Products.h"

using namespace std;

void addProduct()
{
    if (productCount >= MAX_PRODUCTS) {
        cout << "Inventory is full.\n";
        return;
    }

    cout << "Enter product name: ";
    getline(cin >> ws, productNames[productCount]);

    if (productNames[productCount].empty()) {
        cout << "Product name cannot be empty.\n";
        return;
    }

    cout << "Enter product quantity: ";
    cin >> productQuantities[productCount];

    if (cin.fail() || productQuantities[productCount] < 0) {
        cout << "Invalid quantity.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }

    cout << "Enter price: $";
    cin >> productPrices[productCount];

    if (cin.fail() || productPrices[productCount] < 0) {
        cout << "Invalid price.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }

    productIds[productCount] = nextProductId;
    nextProductId++;

    productCount++;

    cout << "Product added successfully.\n";
}

void viewProducts()
{
    if (productCount == 0) {
        cout << "No products have been added yet.\n";
        return;
    }

    cout << "\n========== PRODUCT LIST ==========\n";

    for (int i = 0; i < productCount; i++) {

        cout << "Product ID: " << productIds[i] << '\n';
        cout << "Product Name: " << productNames[i] << '\n';
        cout << "Product Quantity: " << productQuantities[i] << '\n';

        cout << "Price: $" << fixed << setprecision(2)
            << productPrices[i] << '\n';

        cout << "----------------------------------\n";
    }
}

void checkLowStock()
{
    if (productCount == 0) {
        cout << "No products available.\n";
        return;
    }

    int temp;

    cout << "Enter stock threshold: ";
    cin >> temp;

    if (cin.fail() || temp < 0) {
        cout << "Invalid stock threshold.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }

    bool foundProduct = false;

    for (int i = 0; i < productCount; i++) {

        if (productQuantities[i] <= temp) {

            cout << "\n==============================\n";
            cout << "       LOW STOCK ALERT\n";
            cout << "==============================\n";

            cout << "Product ID: " << productIds[i] << '\n';
            cout << "Product Name: " << productNames[i] << '\n';
            cout << "Product Quantity: " << productQuantities[i] << '\n';

            cout << "Price: $" << fixed << setprecision(2)
                << productPrices[i] << '\n';

            foundProduct = true;
        }
    }

    if (!foundProduct) {
        cout << "No products are at or below that stock level.\n";
    }
}

void loadProducts()
{
    ifstream file("products.txt");

    if (!file) {
        return;
    }

    productCount = 0;
    nextProductId = 1;

    int id;
    string name;
    int quantity;
    double price;

    while (file >> id) {

        file.ignore(numeric_limits<streamsize>::max(), '\n');

        if (!getline(file, name, '|')) {
            break;
        }

        if (!(file >> quantity >> price)) {
            break;
        }

        file.ignore(numeric_limits<streamsize>::max(), '\n');

        if (productCount >= MAX_PRODUCTS) {
            cout << "Product limit reached. Some saved products were not loaded.\n";
            break;
        }

        if (id <= 0 || quantity < 0 || price < 0 || name.empty()) {
            cout << "Invalid product data found in file.\n";
            continue;
        }

        productIds[productCount] = id;
        productNames[productCount] = name;
        productQuantities[productCount] = quantity;
        productPrices[productCount] = price;

        productCount++;

        if (id >= nextProductId) {
            nextProductId = id + 1;
        }
    }

    if (file.bad()) {
        cout << "There was a problem reading products.txt.\n";
    }

    file.close();
}

void saveProducts()
{
    ofstream file("products.txt");

    if (!file) {
        cout << "Could not open products.txt for saving.\n";
        return;
    }

    for (int i = 0; i < productCount; i++) {

        file << productIds[i] << '\n'
            << productNames[i] << "|\n"
            << productQuantities[i] << '\n'
            << productPrices[i] << '\n';
    }

    if (!file) {
        cout << "There was a problem writing products.txt.\n";
    }
    else {
        cout << "Products saved successfully.\n";
    }

    file.close();
}