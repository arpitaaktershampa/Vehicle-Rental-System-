#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>
#include "common.h"
#include "rental.h"
#include "vehicle.h"

/* ================= CUSTOMER / RENTAL FUNCTIONS ================= */

void registerCustomer() {
    struct Customer c;

    if (customerCount >= MAX_CUSTOMERS) {
        printf("Customer limit reached!\n");
        return;
    }

    printf("Enter Customer ID (or 0 to cancel): ");
    c.id = getInt();

    if (c.id == 0) {
        printf("Cancelled.\n");
        return;
    }

    if (c.id < 0) {
        printf("Invalid ID!\n");
        return;
    }

    if (findCustomer(c.id) != -1) {
        printf("Customer ID already exists!\n");
        return;
    }

    printf("Enter Customer Name: ");
    getInput(c.name, sizeof(c.name));

    printf("Enter Phone Number: ");
    getInput(c.phone, sizeof(c.phone));

    customers[customerCount++] = c;
    saveCustomers();

    printf("Customer registered and saved.\n");
}

/* customerID = 0 means staff is renting, so ask for the customer.
   withDriver = 1 means a shared ride with a driver in a limited area. */
void rentVehicle(int customerID, int withDriver) {
    int cid = customerID, vid, days, vi, i;
    int area = 0, people = 1, discount = 0;
    char code[20];
    struct Rental r;
    float perDay, total;
    int left;

    if (rentalCount >= MAX_RENTALS) {
        printf("Rental limit reached!\n");
        return;
    }

    if (cid == 0) {
        printf("Enter Customer ID (or 0 to cancel): ");
        cid = getInt();

        if (cid == 0) {
            printf("Cancelled.\n");
            return;
        }

        if (findCustomer(cid) == -1) {
            printf("Customer not found! Register the customer first.\n");
            return;
        }
    }

    if (countAvailable() == 0) {
        printf("No vehicles are available right now.\n");
        return;
    }

    if (withDriver) {
        printf("\nDriver service is limited to these areas:\n");

        for (i = 1; i <= AREA_COUNT; i++)
            printf("%d. %s\n", i, areaNames[i]);

        printf("Choose area: ");
        area = getInt();

        if (area < 1 || area > AREA_COUNT) {
            printf("Invalid area!\n");
            return;
        }

        printf("Number of people sharing the ride (1-4): ");
        people = getInt();

        if (people < 1 || people > 4) {
            printf("Invalid number of people!\n");
            return;
        }
    }

    printf("\nAvailable vehicles:\n");
    printVehicleHeader(0);
    listAvailableVehicles();

    printf("\nEnter Vehicle ID to rent: ");
    vid = getInt();
    vi = findVehicle(vid);

    if (vi == -1 || strcmp(vehicles[vi].status, "Available") != 0) {
        printf("Vehicle unavailable or invalid ID!\n");
        return;
    }

    printf("Enter number of days: ");
    days = getInt();

    if (days <= 0) {
        printf("Invalid number of days!\n");
        return;
    }

    printf("Discount code (press Enter to skip): ");
    getInput(code, sizeof(code));

    for (i = 0; code[i] != '\0'; i++)
        code[i] = (char)toupper((unsigned char)code[i]);

    if (strlen(code) > 0) {
        i = findDiscount(code);

        if (i == -1)
            printf("Invalid discount code. No discount applied.\n");
        else {
            discount = discounts[i].percent;
            printf("Discount applied: %d%% off\n", discount);
        }
    }

    perDay = vehicles[vi].rent + (withDriver ? DRIVER_FEE : 0);
    total = perDay * days;
    total = total - total * discount / 100;

    r.id = nextRentalID();
    r.customerID = cid;
    r.vehicleID = vid;
    r.days = days;
    r.bill = total / people;
    strcpy(r.status, "Rented");
    r.startTime = (long)time(NULL);
    r.discount = discount;
    r.rate = perDay;
    r.lateFee = 0;
    r.driver = withDriver;
    r.area = area;
    r.people = people;
    strcpy(r.payStatus, "Unpaid");
    strcpy(r.payMethod, "-");
    r.paidTime = 0;
    r.rating = 0;

    rentals[rentalCount++] = r;
    strcpy(vehicles[vi].status, "Rented");

    saveRentals();
    saveVehicles();

    printf("Vehicle rented and saved.\n");

    if (withDriver) {
        printf("Driver included. Area: %s\n", areaNames[area]);
        printf("Trip cost: $%.2f shared by %d person(s)\n", total, people);
    }

    printf("Rental ID: %d  Expected bill: $%.2f\n", r.id, r.bill);

    left = countAvailable();

    if (left < LOW_LIMIT)
        printf("\nWarning: only %d vehicle(s) left available!\n", left);
}

/* customerID = 0 means staff, otherwise only that customer's rentals */
void returnVehicle(int customerID) {
    int id, idx, actual, vi, lateDays;
    float base, discountAmt, lateFee = 0;
    struct Rental *r;

    printf("Enter Rental ID to return (or 0 to cancel): ");
    id = getInt();

    if (id == 0) {
        printf("Cancelled.\n");
        return;
    }

    idx = findRental(id);

    if (idx == -1 || strcmp(rentals[idx].status, "Rented") != 0 ||
        (customerID != 0 && rentals[idx].customerID != customerID)) {
        printf("Active rental not found!\n");
        return;
    }

    r = &rentals[idx];

    printf("Enter actual days used: ");
    actual = getInt();

    if (actual <= 0) {
        printf("Invalid number of days!\n");
        return;
    }

    vi = findVehicle(r->vehicleID);

    if (vi == -1) {
        printf("Vehicle record missing!\n");
        return;
    }

    base = r->rate * r->days;
    discountAmt = base * r->discount / 100;
    lateDays = actual - r->days;

    if (lateDays > 0)
        lateFee = lateDays * r->rate * LATE_RATE;

    r->lateFee = lateFee;
    r->bill = (base - discountAmt + lateFee) / r->people;
    strcpy(r->status, "Returned");

    if (hasOpenDamage(r->vehicleID))
        strcpy(vehicles[vi].status, "Maintenance");
    else
        strcpy(vehicles[vi].status, "Available");

    saveRentals();
    saveVehicles();

    printf("\nRent for %d days : $%.2f\n", r->days, base);

    if (r->discount > 0)
        printf("Discount (%d%%)   : -$%.2f\n", r->discount, discountAmt);

    if (lateDays > 0)
        printf("Late fee (%d days): $%.2f\n", lateDays, lateFee);

    if (r->people > 1)
        printf("Shared by        : %d people\n", r->people);

    printf("Total bill      : $%.2f\n", r->bill);
    printf("Vehicle returned. Thank you!\n");
    printf("Please pay the bill (Make Payment) to get your receipt.\n");
}

/* Cancel within CANCEL_HOURS of booking, 40% of the bill is charged */
void cancelRental(int customerID) {
    int id, idx, vi, confirm;
    double hours;
    float fee;
    struct Rental *r;

    printf("Enter Rental ID to cancel (or 0 to cancel this action): ");
    id = getInt();

    if (id == 0) {
        printf("Cancelled.\n");
        return;
    }

    idx = findRental(id);

    if (idx == -1 || strcmp(rentals[idx].status, "Rented") != 0 ||
        (customerID != 0 && rentals[idx].customerID != customerID)) {
        printf("Active rental not found!\n");
        return;
    }

    r = &rentals[idx];
    hours = difftime(time(NULL), (time_t)r->startTime) / 3600.0;

    if (hours > CANCEL_HOURS) {
        printf("Cancellation is allowed only within %d hours of booking.\n", CANCEL_HOURS);
        printf("This rental was booked %.1f hours ago. Please return the vehicle instead.\n", hours);
        return;
    }

    fee = r->bill * CANCEL_FEE;

    printf("Cancellation fee (%d%% of $%.2f): $%.2f\n",
           (int)(CANCEL_FEE * 100), r->bill, fee);
    printf("Confirm cancel? (1=Yes, 0=No): ");
    confirm = getInt();

    if (confirm != 1) {
        printf("Cancellation stopped.\n");
        return;
    }

    r->bill = fee;
    strcpy(r->status, "Cancelled");

    vi = findVehicle(r->vehicleID);

    if (vi != -1) {
        if (hasOpenDamage(r->vehicleID))
            strcpy(vehicles[vi].status, "Maintenance");
        else
            strcpy(vehicles[vi].status, "Available");
    }

    saveRentals();
    saveVehicles();

    printf("Rental cancelled. Please pay the cancellation fee: $%.2f\n", fee);
}

void rentalRecords() {
    int i, ci, vi, available = 0, rented = 0, maintenance = 0;
    float income = 0, pending = 0;
    char bill[20];

    printf("\n");

    if (rentalCount == 0) {
        printf("No rental records found.\n");
    }
    else {
        printf("%-4s%-16s%-12s%-6s%-10s%-11s%s\n",
               "ID", "Customer", "Vehicle", "Days", "Bill", "Status", "Payment");
        printf("----------------------------------------------------------------\n");

        for (i = 0; i < rentalCount; i++) {
            ci = findCustomer(rentals[i].customerID);
            vi = findVehicle(rentals[i].vehicleID);

            sprintf(bill, "$%.2f", rentals[i].bill);

            printf("%-4d%-16s%-12s%-6d%-10s%-11s%s\n", rentals[i].id,
                   ci == -1 ? "Unknown" : customers[ci].name,
                   vi == -1 ? "Deleted" : vehicles[vi].name,
                   rentals[i].days, bill, rentals[i].status,
                   rentals[i].payStatus);

            if (strcmp(rentals[i].payStatus, "Paid") == 0)
                income += rentals[i].bill;
            else if (strcmp(rentals[i].status, "Rented") != 0)
                pending += rentals[i].bill;
        }
    }

    for (i = 0; i < vehicleCount; i++) {
        if (strcmp(vehicles[i].status, "Available") == 0)
            available++;
        else if (strcmp(vehicles[i].status, "Rented") == 0)
            rented++;
        else
            maintenance++;
    }

    printf("\n---- Rental Report ----\n");
    printf("Total vehicles : %d\n", vehicleCount);
    printf("Available      : %d\n", available);
    printf("Rented         : %d\n", rented);
    printf("In maintenance : %d\n", maintenance);
    printf("Total income   : $%.2f\n", income);
    printf("Pending payment: $%.2f\n", pending);
    printf("-----------------------\n");
}
