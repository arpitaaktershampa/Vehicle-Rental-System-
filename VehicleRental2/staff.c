
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "common.h"
#include "staff.h"
#include "vehicle.h"
#include "rental.h"
#include "payment.h"
#include "discount.h"
#include "maintenance.h"

void staffDashboard() {
    int choice;

    do {
        printf("\n========== RENTAL STAFF DASHBOARD ==========\n");
        printf("1. Register Customer\n");
        printf("2. View All Vehicles\n");
        printf("3. Rent a Vehicle\n");
        printf("4. Return a Vehicle\n");
        printf("5. Cancel a Rental\n");
        printf("6. Receive Payment\n");
        printf("7. View Rental Records\n");
        printf("8. Manage Vehicle Maintenance\n");
        printf("9. Report Vehicle Damage\n");
        printf("10. Manage Discount Offers\n");
        printf("0. Logout\n");
        line();

        printf("Enter your choice: ");
        choice = getInt();

        switch (choice) {
            case 1: registerCustomer(); break;
            case 2: viewVehicles(); break;
            case 3: rentVehicle(0, 0); break;
            case 4: returnVehicle(0); break;
            case 5: cancelRental(0); break;
            case 6: makePayment(0); break;
            case 7: rentalRecords(); break;
            case 8: maintenanceManagement(); break;
            case 9: reportDamage(); break;
            case 10: discountManagement(); break;
            case 0: printf("Staff logged out!\n"); break;
            default: printf("Invalid choice!\n");
        }

        /* sub menus already pause after each action */
        if (choice != 0 && choice != 8 && choice != 10)
            pauseScreen();

    } while (choice != 0);
}
