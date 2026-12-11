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

/* Load user data from users.txt into the user array */
void loadData(void)
{
    FILE *fp;
    char line[256];

    fp = fopen("users.txt", "r");
    if (fp != NULL)
    {
        /* Read each line until EOF or user storage is full */
        while (userCount < MAX_USERS && fgets(line, sizeof(line), fp) != NULL)
        {
            User u;
            int fields;

            /* Expected format: ID|username|name|telephone|password|balance|active|membership tier|classic pizza coupons|pepperoni pizza coupons|snack coupons */
            fields = sscanf(line,
                            "%d|%19[^|]|%49[^|]|%19[^|]|%19[^|]|%lf|%d|%d|%d|%d|%d",
                            &u.userID, u.username, u.name, u.telephone,
                            u.password, &u.balance, &u.active, &u.membershipTier,
                            &u.classicPizzaCoupons, &u.pepperoniPizzaCoupons,
                            &u.snackCoupons);

            if (fields == 11) /* Valid record with all 11 fields parsed */
            {
                users[userCount++] = u;
            }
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
