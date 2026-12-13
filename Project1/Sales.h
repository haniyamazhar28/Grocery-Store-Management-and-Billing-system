#pragma once


#include "Inventory.h"

const int MAX_SALES = 500;

extern string salesHistory[MAX_SALES];
extern int salesCount;

void recordSale();
void viewSalesHistory();
void loadSalesHistory();
void saveSalesHistory();