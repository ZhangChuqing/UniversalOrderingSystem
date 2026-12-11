#ifndef STRUCTURES_H
#define STRUCTURES_H

/*****************************************************
 structures.h
 Defines constant limits and custom data structures
 for User, Product and Order records.
****************************************************/

/* Maximum number of each type of record */
#define MAX_USERS 100
#define MAX_PRODUCTS 100
#define MAX_ORDERS 500

/* Buffer size limits for text fields */
#define MAX_NAME 50
#define MAX_TEXT 30


/* Structure storing user account information and coupon counts */
typedef struct
{
    int userID;
    char username[20];
    char name[MAX_NAME];
    char telephone[20];
    char password[20];
    double balance;
    int active;
    int membershipTier;
    int classicPizzaCoupons;
    int pepperoniPizzaCoupons;
    int snackCoupons;
} User;


/* Structure storing product information */
typedef struct
{
    int productID;
    char name[MAX_NAME];
    double basePrice;
} Product;


/* Structure storing order details */
typedef struct
{
    int orderID, userID, productID;
    char productName[MAX_NAME], crust[MAX_TEXT];
    int size;
    char topping[MAX_TEXT];
    int quantity;
    double unitPrice;
    int status;
    double totalPaid;
    char reward[MAX_TEXT];
} Order;

#endif
