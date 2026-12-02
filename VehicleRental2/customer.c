#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "common.h"
#include "customer.h"
#include "rental.h"
#include "payment.h"
#include "discount.h"

/* ================= CUSTOMER FEATURES ================= */

void customerAvailableVehicles() {
    int i;
    char rent[20], rating[10];

    printf("\n========== AVAILABLE VEHICLES ==========\n");
    printf("%-5s%-20s%-11s%-11s%s\n", "ID", "Name", "Type", "Rent/Day", "Rating");
    printf("--------------------------------------------------------\n");

    for (i = 0; i < vehicleCount; i++) {
        if (strcmp(vehicles[i].status, "Available") == 0) {
            sprintf(rent, "$%.2f", vehicles[i].rent);
            ratingText(vehicles[i].id, rating);

            printf("%-5d%-20s%-11s%-11s%s\n", vehicles[i].id, vehicles[i].name,
                   vehicles[i].type, rent, rating);
        }
    }

    printf("--------------------------------------------------------\n");
    printf("Driver service costs $%.2f extra per day (limited areas only).\n", DRIVER_FEE);
}

void myRentalHistory(int customerID) {
    int i, vi, found = 0;
    char bill[20], status[80], stars[10];

    printf("\n========== MY RENTAL HISTORY ==========\n");
    printf("%-11s%-12s%-6s%-10s%-24s%-9s%s\n",
           "Rental ID", "Vehicle ID", "Days", "Bill", "Status", "Payment", "Rating");
    printf("--------------------------------------------------------------------------\n");

    for (i = 0; i < rentalCount; i++) {
        if (rentals[i].customerID == customerID) {
            vi = findVehicle(rentals[i].vehicleID);
            sprintf(bill, "$%.2f", rentals[i].bill);
            sprintf(status, "%s (%s)", rentals[i].status,
                    vi == -1 ? "deleted" : vehicles[vi].name);

            if (rentals[i].rating > 0)
                sprintf(stars, "%d/5", rentals[i].rating);
            else
                strcpy(stars, "-");

            printf("%-11d%-12d%-6d%-10s%-24s%-9s%s\n", rentals[i].id,
                   rentals[i].vehicleID, rentals[i].days, bill, status,
                   rentals[i].payStatus, stars);
            found = 1;
        }
    }

    if (!found)
        printf("No rental history found.\n");

    printf("--------------------------------------------------------------------------\n");
}

/* Tells the customer when each vehicle must be returned.
   Returns how many notifications were shown. */
int showNotifications(int customerID) {
    int i, vi, count = 0;
    long now = (long)time(NULL), due, left;
    char dueText[30];

    printf("\n========== NOTIFICATIONS ==========\n");

    for (i = 0; i < rentalCount; i++) {
        if (rentals[i].customerID != customerID)
            continue;

        vi = findVehicle(rentals[i].vehicleID);

        if (strcmp(rentals[i].status, "Rented") == 0) {
            due = rentals[i].startTime + (long)rentals[i].days * 86400L;
            left = due - now;
            formatTime(due, dueText);

            if (left < 0)
                printf("[OVERDUE] Return %s (Rental %d) now! It was due on %s. Late fee applies.\n",
                       vi == -1 ? "vehicle" : vehicles[vi].name,
                       rentals[i].id, dueText);
            else if (left <= 86400L)
                printf("[REMINDER] Return %s (Rental %d) within %ld hour(s), by %s.\n",
                       vi == -1 ? "vehicle" : vehicles[vi].name,
                       rentals[i].id, (left + 3599) / 3600, dueText);
            else
                printf("[INFO] Return %s (Rental %d) by %s.\n",
                       vi == -1 ? "vehicle" : vehicles[vi].name,
                       rentals[i].id, dueText);

            count++;
        }
        else if (strcmp(rentals[i].payStatus, "Paid") != 0) {
            printf("[PAYMENT] Rental %d has an unpaid bill of $%.2f.\n",
                   rentals[i].id, rentals[i].bill);
            count++;
        }
    }

    if (count == 0)
        printf("No new notifications.\n");

    return count;
}

void customerDashboard(int customerID) {
    int choice;

    /* notifications are shown right after login */
    showNotifications(customerID);

    do {
        printf("\n========== CUSTOMER DASHBOARD ==========\n");
        printf("1. View Available Vehicles\n");
        printf("2. View Discount Offers\n");
        printf("3. Rent a Vehicle\n");
        printf("4. Rent with Driver (Shared, Limited Area)\n");
        printf("5. Return a Vehicle\n");
        printf("6. Cancel a Rental\n");
        printf("7. Make Payment\n");
        printf("8. Download Payment Receipt\n");
        printf("9. Rate a Rental\n");
        printf("10. View My Rental History\n");
        printf("11. View Notifications\n");
        printf("0. Logout\n");
        line();

        printf("Enter your choice: ");
        choice = getInt();

        switch (choice) {
            case 1: customerAvailableVehicles(); break;
            case 2: viewDiscounts(); break;
            case 3: rentVehicle(customerID, 0); break;
            case 4: rentVehicle(customerID, 1); break;
            case 5: returnVehicle(customerID); break;
            case 6: cancelRental(customerID); break;
            case 7: makePayment(customerID); break;
            case 8: downloadReceipt(customerID); break;
            case 9: rateRental(customerID); break;
            case 10: myRentalHistory(customerID); break;
            case 11: showNotifications(customerID); break;
            case 0: printf("Customer logged out!\n"); break;
            default: printf("Invalid choice!\n");
        }

        if (choice != 0)
            pauseScreen();

    } while (choice != 0);
}
