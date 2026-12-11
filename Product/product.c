#include <stdio.h>
#include <string.h>
#include "../Data/data.h"
#include "product.h"

/*****************************************************
product.c
Implements functions to search, display, add, edit, delete
pizza products and calculate the final price.
*****************************************************/

// Find product index by product ID, return -1 if not found
int findProduct(int id)
{
    int i;
    for (i = 0; i < productCount; i++)
        if (products[i].productID == id)  // Match target product ID
            return i;
    return -1;
}

// Print the full pizza menu and available options
void displayProductList(void)
{
    int i;
    puts("\n========== PIZZA MENU ==========");
    for (i = 0; i < productCount; i++)
        printf("%d. %-20s Base price: $%.2f\n", products[i].productID, products[i].name, products[i].basePrice);
    puts("Sizes: 10 / 12 / 14 / 16 inches");
    puts("Crusts: Thin / Regular / Thick");
    puts("Toppings: None / ExtraCheese / Mushroom / Olive");
}

// Add a new pizza product to the list
void addProduct(void)
{
    Product p;
    int i, maxID = 0;
    if (productCount >= MAX_PRODUCTS)  // Check if product array is full
    {
        puts("Product list full.");
        return;
    }
    for (i = 0; i < productCount; i++)
        if (products[i].productID > maxID)  // Search current maximum ID to generate new ID
            maxID = products[i].productID;
    p.productID = maxID + 1;
    printf("Pizza name (one word): ");
    scanf(" %49s", p.name);
    printf("Base price: ");
    if (scanf("%lf", &p.basePrice) != 1 || p.basePrice < 0)  // Validate price input
    {
        puts("Invalid price.");
        return;
    }
    products[productCount++] = p;
    saveProducts();
    puts("Pizza added.");
}

// Modify name and base price of an existing pizza
void editProduct(void)
{
    int id, n;
    printf("Product ID: ");
    if (scanf("%d", &id) != 1)  // Read target product ID
        return;
    n = findProduct(id);
    if (n < 0)  // Check whether this product exists
    {
        puts("Product not found.");
        return;
    }
    printf("New name (one word): ");
    scanf(" %49s", products[n].name);
    printf("New base price: ");
    if (scanf("%lf", &products[n].basePrice) != 1 || products[n].basePrice < 0)  // Validate updated price
    {
        puts("Invalid price.");
        return;
    }
    saveProducts();
    puts("Pizza updated.");
}

// Delete a pizza item from menu
void deleteProduct(void)
{
    int id, n;
    printf("Product ID: ");
    if (scanf("%d", &id) != 1)  // Read target product ID
        return;
    n = findProduct(id);
    if (n < 0)  // Check whether this product exists
    {
        puts("Product not found.");
        return;
    }
    /* Compact the array so the selected product is truly removed. */
    for (int i = n; i < productCount - 1; ++i)
        products[i] = products[i + 1];
    --productCount;
    saveProducts();
    puts("Pizza removed from menu.");
}

// Calculate final price considering size, crust and topping extra charge
double calculateProductPrice(double base, int size, const char *crust, const char *topping)
{
    double p = base;
    if (size == 12) // Add extra charge, same rule below
        p += 2;
    else if (size == 14)
        p += 4;
    else if (size == 16)
        p += 6;
    if (strcmp(crust, "Thick") == 0)
        p += 1.5;
    if (strcmp(topping, "ExtraCheese") == 0)
        p += 1.5;
    else if (strcmp(topping, "Mushroom") == 0 || strcmp(topping, "Olive") == 0)
        p += 1;
    return p;
}
