#ifndef PRODUCT_H
#define PRODUCT_H

/*****************************************************
product.h
Declares functions to search, display, add, edit, delete pizza products
and calculate the final price with extra charges.
*****************************************************/

#include "../Data/structures.h"

int findProduct(int productID);
void displayProductList(void);
void addProduct(void);
void editProduct(void);
void deleteProduct(void);
double calculateProductPrice(double basePrice,int size,const char *crust,const char *topping);

#endif
