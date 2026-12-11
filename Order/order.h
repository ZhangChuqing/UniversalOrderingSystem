#ifndef ORDER_H
#define ORDER_H

/*****************************************************
order.h
Declares functions for order creation, order history display,
full order list display and order ID generation.
*****************************************************/

void placeOrder(int userIndex);
void displayOrderHistory(int userID);
void displayAllOrders(void);
int getNextOrderID(void);

#endif
