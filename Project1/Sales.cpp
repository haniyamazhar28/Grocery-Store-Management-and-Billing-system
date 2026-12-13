#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
#include <sstream>
#include <limits>

#include "Sales.h"

using namespace std;

void recordSale()
{
    if (productCount == 0) {
        cout << "There are no products to sell.\n";
        return;
    }

    if (salesCount >= MAX_SALES) {
        cout << "Sales history is full. Cannot record another sale.\n";
        return;
    }

    int id;

    cout << "Enter product ID: ";
    cin >> id;

    if (cin.fail()) {
        cout << "Invalid product ID.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }

    int productIndex = -1;

    for (int i = 0; i < productCount; i++) {

        if (productIds[i] == id) {
            productIndex = i;
            break;
        }
    }

    if (productIndex == -1) {
        cout << "Product not found.\n";
        return;
    }

    int quantitySold;

    cout << "Enter quantity to sell: ";
    cin >> quantitySold;

    if (cin.fail() || quantitySold <= 0) {
        cout << "Quantity must be greater than zero.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }

    if (quantitySold > productQuantities[productIndex]) {
        cout << "Not enough stock available.\n";
        return;
    }

    double total = quantitySold * productPrices[productIndex];

    productQuantities[productIndex] -= quantitySold;

    ostringstream receipt;

    receipt << fixed << setprecision(2);

    receipt << "Product: " << productNames[productIndex]
        << " | ID: " << id
        << " | Quantity: " << quantitySold
        << " | Total: $" << total;

    salesHistory[salesCount] = receipt.str();
    salesCount++;

    cout << "\n================================\n";
    cout << "          SALE RECEIPT\n";
    cout << "================================\n";

    cout << "Product: " << productNames[productIndex] << '\n';
    cout << "Product ID: " << id << '\n';
    cout << "Quantity: " << quantitySold << '\n';

    cout << "Price: $" << fixed << setprecision(2)
        << productPrices[productIndex] << '\n';

    cout << "Total: $" << total << '\n';

    cout << "================================\n";
    cout << "Sale completed successfully!\n";
}

void viewSalesHistory()
{
    if (salesCount == 0) {
        cout << "No sales have been recorded yet.\n";
        return;
    }

    cout << "\n========== SALES HISTORY ==========\n";

    for (int i = 0; i < salesCount; i++) {
        cout << i + 1 << ". " << salesHistory[i] << '\n';
    }

    cout << "===================================\n";
}

void loadSalesHistory()
{
    ifstream file("sales.txt");

    if (!file) {
        return;
    }

    salesCount = 0;

    string line;

    while (salesCount < MAX_SALES && getline(file, line)) {
        salesHistory[salesCount] = line;
        salesCount++;
    }

    if (salesCount == MAX_SALES && getline(file, line)) {
        cout << "Sales history is full. Some records were not loaded.\n";
    }

    if (file.bad()) {
        cout << "There was a problem reading sales.txt.\n";
    }

    file.close();
}

void saveSalesHistory()
{
    ofstream file("sales.txt");

    if (!file) {
        cout << "Could not open sales.txt for saving.\n";
        return;
    }

    for (int i = 0; i < salesCount; i++) {
        file << salesHistory[i] << '\n';
    }

    if (!file) {
        cout << "There was a problem writing sales.txt.\n";
    }
    else {
        cout << "Sales history saved successfully.\n";
    }

    file.close();
}