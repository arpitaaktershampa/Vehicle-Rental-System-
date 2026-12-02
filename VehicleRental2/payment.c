#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "common.h"
#include "payment.h"

/* ================= PAYMENT / RECEIPT / RATING ================= */

/* customerID = 0 means staff is taking the payment */
void makePayment(int customerID) {
    int id, idx, method, confirm;
    struct Rental *r;
    char *names[] = {"", "Cash", "Card", "Mobile"};

    printf("Enter Rental ID to pay (or 0 to cancel): ");
    id = getInt();

    if (id == 0) {
        printf("Cancelled.\n");
        return;
    }

    idx = findRental(id);

    if (idx == -1 ||
        (customerID != 0 && rentals[idx].customerID != customerID)) {
        printf("Rental not found!\n");
        return;
    }

    r = &rentals[idx];

    if (strcmp(r->status, "Rented") == 0) {
        printf("Return the vehicle first. The final bill is known after return.\n");
        return;
    }

    if (strcmp(r->payStatus, "Paid") == 0) {
        printf("This rental is already paid.\n");
        return;
    }

    printf("\nAmount due: $%.2f", r->bill);

    if (strcmp(r->status, "Cancelled") == 0)
        printf("  (cancellation fee)");

    printf("\n1. Cash\n2. Card\n3. Mobile Banking\n");
    printf("Choose payment method: ");
    method = getInt();

    if (method < 1 || method > 3) {
        printf("Invalid payment method!\n");
        return;
    }

    printf("Confirm payment of $%.2f? (1=Yes, 0=No): ", r->bill);
    confirm = getInt();

    if (confirm != 1) {
        printf("Payment stopped.\n");
        return;
    }

    strcpy(r->payStatus, "Paid");
    strcpy(r->payMethod, names[method]);
    r->paidTime = (long)time(NULL);

    saveRentals();

    printf("Payment successful! Paid $%.2f by %s.\n", r->bill, r->payMethod);
    printf("You can now download the receipt for Rental ID %d.\n", r->id);
}

/* Writes the receipt to receipt_<rentalID>.txt in the program folder */
void downloadReceipt(int customerID) {
    int id, idx, ci, vi;
    struct Rental *r;
    FILE *fp;
    char fileName[40], paidAt[30], bookedAt[30];
    float base, discountAmt;

    printf("Enter Rental ID for receipt (or 0 to cancel): ");
    id = getInt();

    if (id == 0) {
        printf("Cancelled.\n");
        return;
    }

    idx = findRental(id);

    if (idx == -1 ||
        (customerID != 0 && rentals[idx].customerID != customerID)) {
        printf("Rental not found!\n");
        return;
    }

    r = &rentals[idx];

    if (strcmp(r->payStatus, "Paid") != 0) {
        printf("No receipt yet. Please pay the bill first.\n");
        return;
    }

    ci = findCustomer(r->customerID);
    vi = findVehicle(r->vehicleID);

    sprintf(fileName, "receipt_%d.txt", r->id);
    fp = fopen(fileName, "w");

    if (fp == NULL) {
        printf("Could not create the receipt file!\n");
        return;
    }

    formatTime(r->paidTime, paidAt);
    formatTime(r->startTime, bookedAt);

    base = r->rate * r->days;
    discountAmt = base * r->discount / 100;

    fprintf(fp, "========================================\n");
    fprintf(fp, "         VEHICLE RENTAL SYSTEM\n");
    fprintf(fp, "           PAYMENT RECEIPT\n");
    fprintf(fp, "========================================\n");
    fprintf(fp, "Receipt No    : R-%04d\n", r->id);
    fprintf(fp, "Payment Date  : %s\n", paidAt);
    fprintf(fp, "Booking Date  : %s\n", bookedAt);
    fprintf(fp, "Customer      : %s (ID %d)\n",
            ci == -1 ? "Unknown" : customers[ci].name, r->customerID);
    fprintf(fp, "Vehicle       : %s (ID %d)\n",
            vi == -1 ? "Deleted" : vehicles[vi].name, r->vehicleID);
    fprintf(fp, "Rental Status : %s\n", r->status);

    if (r->driver) {
        fprintf(fp, "Service       : With driver, %s\n", areaNames[r->area]);
        fprintf(fp, "Shared By     : %d person(s)\n", r->people);
    }

    fprintf(fp, "----------------------------------------\n");

    if (strcmp(r->status, "Cancelled") == 0) {
        fprintf(fp, "Cancellation fee (%d%%)\n", (int)(CANCEL_FEE * 100));
    }
    else {
        fprintf(fp, "Rent (%d days x $%.2f) : $%.2f\n", r->days, r->rate, base);

        if (r->discount > 0)
            fprintf(fp, "Discount (%d%%)        : -$%.2f\n", r->discount, discountAmt);

        if (r->lateFee > 0)
            fprintf(fp, "Late fee              : $%.2f\n", r->lateFee);
    }

    fprintf(fp, "----------------------------------------\n");
    fprintf(fp, "TOTAL PAID    : $%.2f\n", r->bill);
    fprintf(fp, "Payment Method: %s\n", r->payMethod);
    fprintf(fp, "========================================\n");
    fprintf(fp, "      Thank you for choosing us!\n");

    fclose(fp);

    printf("Receipt downloaded: %s (saved in the program folder)\n", fileName);
}

void rateRental(int customerID) {
    int id, idx, stars;
    struct Rental *r;

    printf("Enter Rental ID to rate (or 0 to cancel): ");
    id = getInt();

    if (id == 0) {
        printf("Cancelled.\n");
        return;
    }

    idx = findRental(id);

    if (idx == -1 || rentals[idx].customerID != customerID) {
        printf("Rental not found!\n");
        return;
    }

    r = &rentals[idx];

    if (strcmp(r->status, "Returned") != 0) {
        printf("You can rate a rental only after returning the vehicle.\n");
        return;
    }

    if (r->rating > 0) {
        printf("You already rated this rental (%d stars).\n", r->rating);
        return;
    }

    printf("Give rating (1 to 5 stars): ");
    stars = getInt();

    if (stars < 1 || stars > 5) {
        printf("Invalid rating!\n");
        return;
    }

    r->rating = stars;
    saveRentals();

    printf("Thank you! You gave %d star(s).\n", stars);
}
