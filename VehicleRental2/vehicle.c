#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "common.h"
#include "vehicle.h"

/* ================= VEHICLE FUNCTIONS ================= */

void printVehicleHeader(int showStatus) {
    if (showStatus) {
        printf("%-5s%-20s%-9s%-11s%-13s%s\n", "ID", "Name", "Type", "Rent/Day", "Status", "Rating");
        printf("----------------------------------------------------------\n");
    }
    else {
        printf("%-5s%-20s%-9s%-11s%s\n", "ID", "Name", "Type", "Rent/Day", "Rating");
        printf("----------------------------------------------------\n");
    }
}

void addVehicle() {
    struct Vehicle v;

    if (vehicleCount >= MAX_VEHICLES) {
        printf("Vehicle limit reached!\n");
        return;
    }

    printf("Enter Vehicle ID (or 0 to cancel): ");
    v.id = getInt();

    if (v.id == 0) {
        printf("Cancelled.\n");
        return;
    }

    if (v.id < 0) {
        printf("Invalid ID!\n");
        return;
    }

    if (findVehicle(v.id) != -1) {
        printf("Vehicle ID already exists!\n");
        return;
    }

    printf("Enter Vehicle Name: ");
    getInput(v.name, sizeof(v.name));

    printf("Enter Vehicle Type (Car/Bike/Micro): ");
    getInput(v.type, sizeof(v.type));

    printf("Enter Rent Per Day: ");
    v.rent = getFloat();

    if (v.rent <= 0 || strlen(v.name) == 0) {
        printf("Invalid input! Vehicle not added.\n");
        return;
    }

    strcpy(v.status, "Available");
    vehicles[vehicleCount++] = v;
    saveVehicles();

    printf("Vehicle added and saved.\n");
}

void viewVehicles() {
    int i;
    char rent[20], rating[10];

    printf("\n");

    if (vehicleCount == 0) {
        printf("No vehicles found.\n");
        return;
    }

    printVehicleHeader(1);

    for (i = 0; i < vehicleCount; i++) {
        sprintf(rent, "$%.2f", vehicles[i].rent);
        ratingText(vehicles[i].id, rating);

        printf("%-5d%-20s%-9s%-11s%-13s%s\n", vehicles[i].id, vehicles[i].name,
               vehicles[i].type, rent, vehicles[i].status, rating);
    }

    printf("----------------------------------------------------------\n");
    printf("Available vehicles: %d of %d\n", countAvailable(), vehicleCount);
}

void listAvailableVehicles() {
    int i;
    char rent[20], rating[10];

    for (i = 0; i < vehicleCount; i++) {
        if (strcmp(vehicles[i].status, "Available") == 0) {
            sprintf(rent, "$%.2f", vehicles[i].rent);
            ratingText(vehicles[i].id, rating);

            printf("%-5d%-20s%-9s%-11s%s\n", vehicles[i].id, vehicles[i].name,
                   vehicles[i].type, rent, rating);
        }
    }
}

void updateVehicle() {
    int id, idx;
    char name[50], type[20];
    float rent;

    printf("Enter ID of vehicle to update (or 0 to cancel): ");
    id = getInt();

    if (id == 0) {
        printf("Cancelled.\n");
        return;
    }

    idx = findVehicle(id);

    if (idx == -1) {
        printf("Vehicle not found!\n");
        return;
    }

    printf("New name (current: %s, enter to skip): ", vehicles[idx].name);
    getInput(name, sizeof(name));

    printf("New type (current: %s, enter to skip): ", vehicles[idx].type);
    getInput(type, sizeof(type));

    printf("New rent per day (current: %.2f, enter/0 to skip): ", vehicles[idx].rent);
    rent = getFloat();

    if (strlen(name) > 0)
        strcpy(vehicles[idx].name, name);

    if (strlen(type) > 0)
        strcpy(vehicles[idx].type, type);

    if (rent > 0)
        vehicles[idx].rent = rent;

    saveVehicles();
    printf("Vehicle updated and saved.\n");
}

void deleteVehicle() {
    int id, idx, i;

    printf("Enter ID of vehicle to delete (or 0 to cancel): ");
    id = getInt();

    if (id == 0) {
        printf("Cancelled.\n");
        return;
    }

    idx = findVehicle(id);

    if (idx == -1) {
        printf("Vehicle not found!\n");
        return;
    }

    if (strcmp(vehicles[idx].status, "Rented") == 0) {
        printf("Cannot delete a rented vehicle!\n");
        return;
    }

    for (i = idx; i < vehicleCount - 1; i++)
        vehicles[i] = vehicles[i + 1];

    vehicleCount--;
    saveVehicles();

    printf("Vehicle deleted and saved.\n");
}

void vehicleManagement() {
    int choice;

    do {
        printf("\n========== MANAGE VEHICLES ==========\n");
        printf("1. Add New Vehicle\n");
        printf("2. View All Vehicles\n");
        printf("3. Update Vehicle\n");
        printf("4. Delete Vehicle\n");
        printf("0. Back to Admin Dashboard\n");
        line();

        printf("Enter your choice: ");
        choice = getInt();

        switch (choice) {
            case 1: addVehicle(); break;
            case 2: viewVehicles(); break;
            case 3: updateVehicle(); break;
            case 4: deleteVehicle(); break;
            case 0: break;
            default: printf("Invalid choice!\n");
        }

        if (choice != 0)
            pauseScreen();

    } while (choice != 0);
}
