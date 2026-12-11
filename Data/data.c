#include <stdio.h>
#include <string.h>
#include "data.h"

/*****************************************************
 data.c
 Implements file I/O functions to load user records
 and save user, product and order data to text files.
****************************************************/


/* Global arrays to store user, product and order records, with counters */
User users[MAX_USERS];
Product products[MAX_PRODUCTS];
Order orders[MAX_ORDERS];
int userCount = 0, productCount = 0, orderCount = 0;

/* Load all persistent records before the menus are displayed. */
void loadData(void)
{
    FILE *fp;
    char line[512];

    userCount = productCount = orderCount = 0;

    fp = fopen("users.txt", "r");
    if (fp != NULL)
    {
        while (userCount < MAX_USERS && fgets(line, sizeof(line), fp) != NULL)
        {
            User u;
            int fields = sscanf(line,
                "%d|%19[^|]|%49[^|]|%19[^|]|%19[^|]|%lf|%d|%d|%d|%d|%d",
                &u.userID, u.username, u.name, u.telephone, u.password,
                &u.balance, &u.active, &u.membershipTier,
                &u.classicPizzaCoupons, &u.pepperoniPizzaCoupons, &u.snackCoupons);
            if (fields == 11)
                users[userCount++] = u;
        }
        fclose(fp);
    }

    fp = fopen("products.txt", "r");
    if (fp != NULL)
    {
        while (productCount < MAX_PRODUCTS && fgets(line, sizeof(line), fp) != NULL)
        {
            Product p;
            if (sscanf(line, "%d %49s %lf", &p.productID, p.name, &p.basePrice) == 3
                && p.productID > 0 && p.basePrice >= 0)
                products[productCount++] = p;
        }
        fclose(fp);
    }

    /* Create the initial menu if the product file is missing or empty. */
    if (productCount == 0)
    {
        const Product defaults[] = {
            {1, "ClassicCheese", 8.00},
            {2, "Pepperoni", 10.00},
            {3, "Vegetarian", 9.00},
            {4, "fruit", 8.00}
        };
        size_t i;
        for (i = 0; i < sizeof(defaults) / sizeof(defaults[0]); ++i)
            products[productCount++] = defaults[i];
        saveProducts();
    }

    fp = fopen("orders.txt", "r");
    if (fp != NULL)
    {
        while (orderCount < MAX_ORDERS && fgets(line, sizeof(line), fp) != NULL)
        {
            Order o;
            if (sscanf(line, "%d %d %d %49s %29s %d %29s %d %lf %d %lf %29s",
                       &o.orderID, &o.userID, &o.productID, o.productName,
                       o.crust, &o.size, o.topping, &o.quantity, &o.unitPrice,
                       &o.status, &o.totalPaid, o.reward) == 12)
                orders[orderCount++] = o;
        }
        fclose(fp);
    }
}

/* Write all user records to users.txt */
void saveUsers(void)
{
    FILE *fp;
    int i;

    fp = fopen("users.txt", "w");
    if (fp == NULL)
    {
        puts("Error: could not save users.txt.");
        return;
    }

    /* Iterate over all stored users and write each record */
    for (i = 0; i < userCount; i++)
    {
        fprintf(fp, "%d|%s|%s|%s|%s|%.2f|%d|%d|%d|%d|%d\n",
                users[i].userID, users[i].username, users[i].name,
                users[i].telephone, users[i].password,
                users[i].balance, users[i].active, users[i].membershipTier,
                users[i].classicPizzaCoupons, users[i].pepperoniPizzaCoupons,
                users[i].snackCoupons);
    }
    fclose(fp);
}

/* Write all product records to products.txt */
void saveProducts(void)
{
    FILE *fp;
    int i;

    fp = fopen("products.txt", "w");
    if (fp == NULL)
        return;

    for (i = 0; i < productCount; i++)
    {
        /* Format: productID, product name, base price */
        fprintf(fp, "%d %s %.2f\n",
                products[i].productID, products[i].name,
                products[i].basePrice);
    }
    fclose(fp);
}

/* Write all order records to orders.txt */
void saveOrders(void)
{
    FILE *fp;
    int i;

    fp = fopen("orders.txt", "w");
    if (fp == NULL)
        return;

    for (i = 0; i < orderCount; i++)
    {
        fprintf(fp, "%d %d %d %s %s %d %s %d %.2f %d %.2f %s\n",
                orders[i].orderID, orders[i].userID,
                orders[i].productID, orders[i].productName,
                orders[i].crust, orders[i].size,
                orders[i].topping, orders[i].quantity,
                orders[i].unitPrice, orders[i].status,
                orders[i].totalPaid, orders[i].reward);
    }
    fclose(fp);
}

/* Trigger saving users, products and orders together */
void saveAllData(void)
{
    saveUsers();
    saveProducts();
    saveOrders();
}
