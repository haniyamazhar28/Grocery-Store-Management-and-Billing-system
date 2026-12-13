#include <iostream>
#include <limits>

#include "Products.h"
#include "Sales.h"

using namespace std;

int main()
{
    int choice = 0;

    loadProducts();
    loadSalesHistory();

    do {
        cout << "\n====================================\n";
        cout << "       GROCERY STORE SYSTEM\n";
        cout << "====================================\n";

        cout << "1. Add Product\n";
        cout << "2. View Products\n";
        cout << "3. Check Low Stock\n";
        cout << "4. Record Sale\n";
        cout << "5. View Sales History\n";
        cout << "6. Exit\n";

        cout << "====================================\n";
        cout << "Enter your choice: ";

        cin >> choice;

        if (cin.fail()) {
            cout << "Invalid choice. Please enter a number.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        switch (choice) {

        case 1:
            addProduct();
            saveProducts();
            break;

        case 2:
            viewProducts();
            break;

        case 3:
            checkLowStock();
            break;

        case 4:
            recordSale();
            saveProducts();
            saveSalesHistory();
            break;

        case 5:
            viewSalesHistory();
            break;

        case 6:
            saveProducts();
            saveSalesHistory();
            cout << "Thank you for using Grocery Store System!\n";
            break;

        default:
            cout << "Invalid choice. Please try again.\n";
        }

    } while (choice != 6);

    return 0;
}