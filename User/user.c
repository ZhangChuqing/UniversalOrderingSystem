#include <stdio.h>
#include <string.h>
#include "../Data/data.h"
#include "user.h"

/*****************************************************
user.c
Handles user searching, registration, login, display,
editing and soft-deactivation for customer accounts.
*****************************************************/

// Find active user index by user ID, return -1 if not found
int findUser(int id)
{
    int i;
    for (i = 0; i < userCount; i++)
        if (users[i].userID == id && users[i].active)  // Match active user with target ID
            return i;
    return -1;
}

// Find active user index by username, return -1 if not found
int findUserByUsername(const char username[])
{
    int i;
    for (i = 0; i < userCount; i++)
        if (users[i].active && strcmp(users[i].username, username) == 0)  // Match active user username
            return i;
    return -1;
}

// Register a new customer account, return userID or -1 on failure
int registerUser(void)
{
    User u;
    int i, maxID = 1000;

    if (userCount >= MAX_USERS)  // Check if user array is full
    {
        puts("User list is full.");
        return -1;
    }

    for (i = 0; i < userCount; i++)
        if (users[i].userID > maxID)  // Find current largest ID to generate new ID
            maxID = users[i].userID;

    printf("Choose username (no spaces): ");
    if (scanf(" %19s", u.username) != 1)
        return -1;

    if (findUserByUsername(u.username) >= 0)  // Check duplicate username
    {
        puts("This username is already taken. Please register with another username.");
        return -1;
    }

    u.userID = maxID + 1;

    printf("Name: ");
    if (scanf(" %49[^\n]", u.name) != 1)
        return -1;
    printf("Telephone: ");
    if (scanf(" %19s", u.telephone) != 1)
        return -1;
    printf("Password: ");
    if (scanf(" %19s", u.password) != 1)
        return -1;

    u.balance = 0;
    u.active = 1;
    u.membershipTier = 0;
    u.classicPizzaCoupons = 0;
    u.pepperoniPizzaCoupons = 0;
    u.snackCoupons = 0;

    users[userCount] = u;
    userCount++;
    saveUsers();
    printf("Registered successfully. Your account number is %d.\n", u.userID);
    printf("You can now log in using username: %s\n", u.username);
    return u.userID;
}

// Verify username and password, return user index if valid, -1 otherwise
int loginUser(void)
{
    int index;
    char username[20], password[20];

    printf("Username: ");
    if (scanf(" %19s", username) != 1)
        return -1;
    printf("Password: ");
    if (scanf(" %19s", password) != 1)
        return -1;

    index = findUserByUsername(username);
    if (index >= 0 && strcmp(users[index].password, password) == 0)
        return index;

    puts("Invalid username or password.");
    return -1;
}

// Print full detailed profile of one customer
void displayUser(int n)
{
    double discount;
    if (n < 0 || n >= userCount)  // Check valid user index
        return;

    discount = users[n].membershipTier == 3 ? 15.0 :
               users[n].membershipTier == 2 ? 12.0 :
               users[n].membershipTier == 1 ? 10.0 : 0.0;

    printf("\nAccount: %d\nUsername: %s\nName: %s\nTelephone: %s\nBalance: $%.2f\n",
           users[n].userID, users[n].username, users[n].name,
           users[n].telephone, users[n].balance);
    printf("Membership tier: %s\n",
           users[n].membershipTier == 3 ? "Gold ($500)" :
           users[n].membershipTier == 2 ? "Silver ($200)" :
           users[n].membershipTier == 1 ? "Bronze ($100)" : "None");
    printf("Membership discount: %.0f%%\n", discount);
    printf("Coupons: Classic Cheese x%d | Pepperoni x%d | Snack x%d\n",
           users[n].classicPizzaCoupons, users[n].pepperoniPizzaCoupons,
           users[n].snackCoupons);
}

// Print summary list of all active customers
void displayUserList(void)
{
    int i;
    puts("\n--- Customers ---");
    for (i = 0; i < userCount; i++)
        if (users[i].active)  // Only show active accounts
            printf("%d | %s | %s | %s | Balance $%.2f | Tier %d\n",
                   users[i].userID, users[i].username, users[i].name,
                   users[i].telephone, users[i].balance, users[i].membershipTier);
}

// Update name and telephone for an active customer
void editUser(int n)
{
    if (n < 0 || n >= userCount || !users[n].active)  // Check valid active user
        return;
    printf("New name: ");
    scanf(" %49[^\n]", users[n].name);
    printf("New telephone: ");
    scanf(" %19s", users[n].telephone);
    saveUsers();
    puts("Customer updated.");
}

// Soft delete: mark user as inactive instead of erasing record
void deleteUser(int n)
{
    if (n < 0 || n >= userCount || !users[n].active)
        return;
    users[n].active = 0;
    saveUsers();
    puts("Customer deactivated.");
}
