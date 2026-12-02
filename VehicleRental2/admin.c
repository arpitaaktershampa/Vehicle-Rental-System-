#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "common.h"
#include "admin.h"
#include "auth.h"
#include "vehicle.h"
#include "rental.h"
#include "discount.h"
#include "maintenance.h"

void adminDashboard() {
    int choice;

    do {
        printf("\n========== OWNER / ADMIN DASHBOARD ==========\n");
        printf("1. Create Staff Account\n");
        printf("2. Manage Vehicles\n");
        printf("3. View Rental Reports\n");
        printf("4. Manage Discount Offers\n");
        printf("5. View Maintenance Records\n");
        printf("6. View Damage Reports\n");
        printf("0. Logout\n");
        line();

        printf("Enter your choice: ");
        choice = getInt();

        switch (choice) {
            case 1: registerAccount("Staff"); break;
            case 2: vehicleManagement(); break;
            case 3: rentalRecords(); break;
            case 4: discountManagement(); break;
            case 5: viewMaintenance(); break;
            case 6: viewDamageReports(); break;
            case 0: printf("Admin logged out!\n"); break;
            default: printf("Invalid choice!\n");
        }

        /* sub menus already pause after each action */
        if (choice != 0 && choice != 2 && choice != 4)
            pauseScreen();

    } while (choice != 0);
}
