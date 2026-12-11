#ifndef TRANSACTION_H
#define TRANSACTION_H

/*****************************************************
transaction.h
Declares functions for balance checking, top-up, membership discount,
payment processing and balance display.
*****************************************************/

int checkBalance(int userIndex,double amount);
int depositMoney(int userIndex,double amount);
double getMemberDiscount(int userIndex);
int processPayment(int userIndex,double amount);
void displayBalance(int userIndex);

#endif
