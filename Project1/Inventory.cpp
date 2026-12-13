#include "Inventory.h"
#include "Sales.h"

int productIds[MAX_PRODUCTS];
string productNames[MAX_PRODUCTS];
int productQuantities[MAX_PRODUCTS];
double productPrices[MAX_PRODUCTS];

int productCount = 0;
int nextProductId = 1;

string salesHistory[MAX_SALES];
int salesCount = 0;