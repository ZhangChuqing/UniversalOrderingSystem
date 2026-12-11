#include <stdio.h>
#include "../Product/product.h"
#include "../User/user.h"
#include "../Order/order.h"
#include "../Statistics/statistics.h"
#include "manager_ui.h"

/*****************************************************
manager_ui.c
Implements the interactive menu for the store manager,
to manage products, customer accounts, orders and sales reports.
*****************************************************/

// Main interactive menu loop for store manager
void managerMenu(void)
{
    int c, id, n;
    do
    {
        puts("\n===== MANAGER MENU =====");
        puts("1 Display menu\n2 Add pizza\n3 Edit pizza\n4 Delete pizza\n5 Display customers\n6 Edit customer\n7 Delete customer\n8 Display orders\n9 Sales statistics\n0 Logout");
        printf("Choice: ");
        if (scanf("%d", &c) != 1)  // Read manager menu option
            return;
        switch (c)
        {
        case 1:
            displayProductList();
            break;
        case 2:
            addProduct();
            break;
        case 3:
            editProduct();
            break;
        case 4:
            deleteProduct();
            break;
        case 5:
            displayUserList();
            break;
        case 6:
            printf("Customer ID: ");
            scanf("%d", &id);
            n = findUser(id);
            if (n >= 0)  // Check if target customer exists
                editUser(n);
            else
                puts("Customer not found.");
            break;
        case 7:
            printf("Customer ID: ");
            scanf("%d", &id);
            n = findUser(id);
            if (n >= 0)  // Check if target customer exists
                deleteUser(n);
            else
                puts("Customer not found.");
            break;
        case 8:
            displayAllOrders();
            break;
        case 9:
            displaySalesStatistics();
            break;
        case 0:
            puts("Manager logged out.");
            break;
        default:
            puts("Invalid choice.");
        }
    } while (c != 0);
}
