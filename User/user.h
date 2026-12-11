#ifndef USER_H
#define USER_H

/*****************************************************
user.h
Declares functions for user lookup, registration, login,
profile display, listing, editing and soft deletion.
*****************************************************/

#include "../Data/structures.h"

int findUser(int userID);
int findUserByUsername(const char username[]);
int registerUser(void);
int loginUser(void);
void displayUserList(void);
void editUser(int userIndex);
void deleteUser(int userIndex);
void displayUser(int userIndex);

#endif
