#ifndef DATA_H
#define DATA_H

#include "structures.h"

/*****************************************************
 data.h
 Declares global data references and file I/O function prototypes 
 for loading and saving user, product and order records.
****************************************************/

/* Global storage arrays for application records */
extern User users[MAX_USERS];
extern Product products[MAX_PRODUCTS];
extern Order orders[MAX_ORDERS];

/* Counters tracking the current number of stored records */
extern int userCount, productCount, orderCount;

/* Load user records from file */
void loadData(void);

/* Save individual record sets to corresponding text files */
void saveUsers(void);
void saveProducts(void);
void saveOrders(void);

/* Convenience function to save all data at once */
void saveAllData(void);

#endif
