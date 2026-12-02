
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "common.h"
#include "maintenance.h"

/* ================= MAINTENANCE RECORDS ================= */

void viewMaintenance() {
    int i, vi;
    char when[30], cost[20];

    printf("\n========== MAINTENANCE RECORDS ==========\n");

    if (maintCount == 0) {
        printf("No maintenance records found.\n");
        return;
    }

    printf("%-4s%-16s%-18s%-10s%-9s%s\n",
           "ID", "Vehicle", "Date", "Cost", "Status", "Details");
    printf("------------------------------------------------------------------\n");

    for (i = 0; i < maintCount; i++) {
        vi = findVehicle(maints[i].vehicleID);
        formatTime(maints[i].date, when);
        sprintf(cost, "$%.2f", maints[i].cost);

        printf("%-4d%-16s%-18s%-10s%-9s%s\n", maints[i].id,
               vi == -1 ? "Deleted" : vehicles[vi].name,
               when, cost, maints[i].status, maints[i].desc);
    }
}

void addMaintenance() {
    struct Maintenance m;
    int vid, vi;

    if (maintCount >= MAX_RECORDS) {
        printf("Record limit reached!\n");
        return;
    }

    printf("Enter Vehicle ID (or 0 to cancel): ");
    vid = getInt();

    if (vid == 0) {
        printf("Cancelled.\n");
        return;
    }

    vi = findVehicle(vid);

    if (vi == -1) {
        printf("Vehicle not found!\n");
        return;
    }

    if (strcmp(vehicles[vi].status, "Rented") == 0) {
        printf("Vehicle is rented now. Maintenance can start after it is returned.\n");
        return;
    }

    printf("Enter maintenance details: ");
    getInput(m.desc, sizeof(m.desc));

    if (strlen(m.desc) == 0 || strchr(m.desc, ',') != NULL) {
        printf("Invalid details! Do not use commas.\n");
        return;
    }

    printf("Enter estimated cost: ");
    m.cost = getFloat();

    if (m.cost < 0) {
        printf("Invalid cost!\n");
        return;
    }

    m.id = nextMaintenanceID();
    m.vehicleID = vid;
    m.date = (long)time(NULL);
    strcpy(m.status, "Open");

    maints[maintCount++] = m;
    strcpy(vehicles[vi].status, "Maintenance");

    saveMaintenance();
    saveVehicles();

    printf("Maintenance record added. Vehicle is now under maintenance.\n");
}

void completeMaintenance() {
    int id, i, vi, vid, stillOpen = 0;

    printf("Enter Maintenance ID to complete (or 0 to cancel): ");
    id = getInt();

    if (id == 0) {
        printf("Cancelled.\n");
        return;
    }

    for (i = 0; i < maintCount; i++)
        if (maints[i].id == id)
            break;

    if (i == maintCount) {
        printf("Maintenance record not found!\n");
        return;
    }

    if (strcmp(maints[i].status, "Open") != 0) {
        printf("This maintenance is already completed.\n");
        return;
    }

    strcpy(maints[i].status, "Done");
    vid = maints[i].vehicleID;

    /* the repair also resolves open damage reports of this vehicle */
    for (i = 0; i < damageCount; i++)
        if (damages[i].vehicleID == vid &&
            strcmp(damages[i].status, "Open") == 0)
            strcpy(damages[i].status, "Resolved");

    for (i = 0; i < maintCount; i++)
        if (maints[i].vehicleID == vid &&
            strcmp(maints[i].status, "Open") == 0)
            stillOpen = 1;

    vi = findVehicle(vid);

    if (vi != -1 && !stillOpen &&
        strcmp(vehicles[vi].status, "Maintenance") == 0)
        strcpy(vehicles[vi].status, "Available");

    saveMaintenance();
    saveDamage();
    saveVehicles();

    printf("Maintenance completed.");

    if (stillOpen)
        printf(" Vehicle still has other open maintenance.");
    else
        printf(" Vehicle is Available again.");

    printf("\n");
}

void maintenanceManagement() {
    int choice;

    do {
        printf("\n========== MANAGE MAINTENANCE ==========\n");
        printf("1. Add Maintenance Record\n");
        printf("2. View Maintenance Records\n");
        printf("3. Mark Maintenance Completed\n");
        printf("0. Back\n");
        line();

        printf("Enter your choice: ");
        choice = getInt();

        switch (choice) {
            case 1: addMaintenance(); break;
            case 2: viewMaintenance(); break;
            case 3: completeMaintenance(); break;
            case 0: break;
            default: printf("Invalid choice!\n");
        }

        if (choice != 0)
            pauseScreen();

    } while (choice != 0);
}

/* ================= DAMAGE REPORTS ================= */

void viewDamageReports() {
    int i, vi;
    char when[30], cost[20];

    printf("\n========== DAMAGE REPORTS ==========\n");

    if (damageCount == 0) {
        printf("No damage reports found.\n");
        return;
    }

    printf("%-4s%-16s%-8s%-18s%-10s%-10s%s\n",
           "ID", "Vehicle", "Rental", "Date", "Cost", "Status", "Details");
    printf("-----------------------------------------------------------------------\n");

    for (i = 0; i < damageCount; i++) {
        vi = findVehicle(damages[i].vehicleID);
        formatTime(damages[i].date, when);
        sprintf(cost, "$%.2f", damages[i].cost);

        printf("%-4d%-16s%-8d%-18s%-10s%-10s%s\n", damages[i].id,
               vi == -1 ? "Deleted" : vehicles[vi].name,
               damages[i].rentalID, when, cost,
               damages[i].status, damages[i].desc);
    }
}

void reportDamage() {
    struct Damage d;
    int vi, ri, charge = 0;

    if (damageCount >= MAX_RECORDS) {
        printf("Record limit reached!\n");
        return;
    }

    printf("Enter Vehicle ID (or 0 to cancel): ");
    d.vehicleID = getInt();

    if (d.vehicleID == 0) {
        printf("Cancelled.\n");
        return;
    }

    vi = findVehicle(d.vehicleID);

    if (vi == -1) {
        printf("Vehicle not found!\n");
        return;
    }

    printf("Enter Rental ID if a customer caused it (0 if none): ");
    d.rentalID = getInt();

    ri = -1;

    if (d.rentalID > 0) {
        ri = findRental(d.rentalID);

        if (ri == -1 || rentals[ri].vehicleID != d.vehicleID) {
            printf("This rental does not belong to this vehicle!\n");
            return;
        }
    }
    else
        d.rentalID = 0;

    printf("Describe the damage: ");
    getInput(d.desc, sizeof(d.desc));

    if (strlen(d.desc) == 0 || strchr(d.desc, ',') != NULL) {
        printf("Invalid description! Do not use commas.\n");
        return;
    }

    printf("Enter estimated repair cost: ");
    d.cost = getFloat();

    if (d.cost < 0) {
        printf("Invalid cost!\n");
        return;
    }

    if (ri != -1 && strcmp(rentals[ri].payStatus, "Paid") != 0 &&
        strcmp(rentals[ri].status, "Returned") == 0) {
        printf("Add repair cost to the customer's bill? (1=Yes, 0=No): ");
        charge = getInt();
    }

    d.id = nextDamageID();
    d.date = (long)time(NULL);
    strcpy(d.status, "Open");

    damages[damageCount++] = d;

    /* a damaged vehicle must not be rented until it is repaired */
    if (strcmp(vehicles[vi].status, "Available") == 0)
        strcpy(vehicles[vi].status, "Maintenance");

    if (charge == 1)
        rentals[ri].bill += d.cost;

    saveDamage();
    saveVehicles();
    saveRentals();

    printf("Damage report saved (ID %d).\n", d.id);

    if (charge == 1)
        printf("$%.2f added to Rental %d bill.\n", d.cost, d.rentalID);

    printf("Add a maintenance record to repair it, then mark it completed.\n");
}
