#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>
#include <conio.h>
#include "common.h"

struct Vehicle     vehicles[MAX_VEHICLES];
struct Customer    customers[MAX_CUSTOMERS];
struct Rental      rentals[MAX_RENTALS];
struct Discount    discounts[MAX_DISCOUNTS];
struct Maintenance maints[MAX_RECORDS];
struct Damage      damages[MAX_RECORDS];
int vehicleCount = 0, customerCount = 0, rentalCount = 0;
int discountCount = 0, maintCount = 0, damageCount = 0;

const char *areaNames[] = {"", "City Center", "University Area", "Airport Road"};

/* ================= COMMON FUNCTIONS ================= */

void clearInput() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void getInput(char text[], int size) {
    fgets(text, size, stdin);
    text[strcspn(text, "\n")] = '\0';
}

int getInt() {
    char buf[50];
    int v;
    fgets(buf, sizeof(buf), stdin);
    if (sscanf(buf, "%d", &v) != 1)
        return -1;
    return v;
}

float getFloat() {
    char buf[50];
    float v;
    fgets(buf, sizeof(buf), stdin);
    if (sscanf(buf, "%f", &v) != 1)
        return -1;
    return v;
}

void pauseScreen() {
    printf("\nPress Enter to continue...");
    getchar();
}

void line() {
    printf("----------------------------------------\n");
}

void getPassword(char password[]) {
    int i = 0, show;
    char ch;

    printf("Show password? (1=Yes, 0=No): ");
    show = getInt();

    printf("Enter Password: ");

    while (1) {
        ch = getch();

        if (ch == 13)
            break;

        if (ch == 8) {
            if (i > 0) {
                i--;
                printf("\b \b");
            }
        }
        else if (ch >= 32 && ch <= 126 && i < 49) {
            password[i++] = ch;

            if (show == 1)
                printf("%c", ch);
            else
                printf("*");
        }
    }

    password[i] = '\0';
    printf("\n");
}

/* Educational hash only, not secure encryption */

void makeHash(char text[], char salt[], char output[]) {
    unsigned long hash = 2166136261UL;
    int i;

    for (i = 0; salt[i] != '\0'; i++) {
        hash ^= (unsigned char)salt[i];
        hash *= 16777619UL;
    }

    for (i = 0; text[i] != '\0'; i++) {
        hash ^= (unsigned char)text[i];
        hash *= 16777619UL;
    }

    sprintf(output, "%lu", hash);
}

int strongPassword(char p[]) {
    int i, upper = 0, lower = 0, digit = 0, special = 0;

    if (strlen(p) < 8)
        return 0;

    for (i = 0; p[i] != '\0'; i++) {
        if (isupper((unsigned char)p[i]))
            upper = 1;
        else if (islower((unsigned char)p[i]))
            lower = 1;
        else if (isdigit((unsigned char)p[i]))
            digit = 1;
        else
            special = 1;
    }

    return upper && lower && digit && special;
}

void formatTime(long t, char out[]) {
    time_t tt = (time_t)t;
    struct tm *info = localtime(&tt);

    if (info == NULL)
        strcpy(out, "-");
    else
        strftime(out, 30, "%Y-%m-%d %H:%M", info);
}

/* ================= FILE HANDLING ================= */

void loadData() {
    FILE *fp;

    vehicleCount = customerCount = rentalCount = 0;
    discountCount = maintCount = damageCount = 0;

    fp = fopen(VEHICLE_FILE, "r");
    if (fp != NULL) {
        while (vehicleCount < MAX_VEHICLES &&
               fscanf(fp, "%d,%49[^,],%19[^,],%f,%19[^\n]\n",
                      &vehicles[vehicleCount].id,
                      vehicles[vehicleCount].name,
                      vehicles[vehicleCount].type,
                      &vehicles[vehicleCount].rent,
                      vehicles[vehicleCount].status) == 5)
            vehicleCount++;
        fclose(fp);
    }

    fp = fopen(CUSTOMER_FILE, "r");
    if (fp != NULL) {
        while (customerCount < MAX_CUSTOMERS &&
               fscanf(fp, "%d,%49[^,],%19[^\n]\n",
                      &customers[customerCount].id,
                      customers[customerCount].name,
                      customers[customerCount].phone) == 3)
            customerCount++;
        fclose(fp);
    }

    fp = fopen(RENTAL_FILE, "r");
    if (fp != NULL) {
        struct Rental *r;

        while (rentalCount < MAX_RENTALS) {
            r = &rentals[rentalCount];

            if (fscanf(fp, "%d,%d,%d,%d,%f,%19[^,],%ld,%d,%f,%f,%d,%d,%d,%19[^,],%19[^,],%ld,%d\n",
                       &r->id, &r->customerID, &r->vehicleID, &r->days,
                       &r->bill, r->status, &r->startTime, &r->discount,
                       &r->rate, &r->lateFee, &r->driver, &r->area,
                       &r->people, r->payStatus, r->payMethod,
                       &r->paidTime, &r->rating) != 17)
                break;

            rentalCount++;
        }
        fclose(fp);
    }

    fp = fopen(DISCOUNT_FILE, "r");
    if (fp != NULL) {
        while (discountCount < MAX_DISCOUNTS &&
               fscanf(fp, "%19[^,],%d,%49[^\n]\n",
                      discounts[discountCount].code,
                      &discounts[discountCount].percent,
                      discounts[discountCount].desc) == 3)
            discountCount++;
        fclose(fp);
    }

    fp = fopen(MAINTENANCE_FILE, "r");
    if (fp != NULL) {
        while (maintCount < MAX_RECORDS &&
               fscanf(fp, "%d,%d,%ld,%f,%11[^,],%59[^\n]\n",
                      &maints[maintCount].id, &maints[maintCount].vehicleID,
                      &maints[maintCount].date, &maints[maintCount].cost,
                      maints[maintCount].status,
                      maints[maintCount].desc) == 6)
            maintCount++;
        fclose(fp);
    }

    fp = fopen(DAMAGE_FILE, "r");
    if (fp != NULL) {
        while (damageCount < MAX_RECORDS &&
               fscanf(fp, "%d,%d,%d,%ld,%f,%11[^,],%59[^\n]\n",
                      &damages[damageCount].id, &damages[damageCount].vehicleID,
                      &damages[damageCount].rentalID, &damages[damageCount].date,
                      &damages[damageCount].cost, damages[damageCount].status,
                      damages[damageCount].desc) == 7)
            damageCount++;
        fclose(fp);
    }
}

void saveVehicles() {
    FILE *fp = fopen(VEHICLE_FILE, "w");
    int i;

    if (fp == NULL) {
        printf("File error!\n");
        return;
    }

    for (i = 0; i < vehicleCount; i++)
        fprintf(fp, "%d,%s,%s,%.2f,%s\n", vehicles[i].id, vehicles[i].name,
                vehicles[i].type, vehicles[i].rent, vehicles[i].status);

    fclose(fp);
}

void saveCustomers() {
    FILE *fp = fopen(CUSTOMER_FILE, "w");
    int i;

    if (fp == NULL) {
        printf("File error!\n");
        return;
    }

    for (i = 0; i < customerCount; i++)
        fprintf(fp, "%d,%s,%s\n", customers[i].id,
                customers[i].name, customers[i].phone);

    fclose(fp);
}

void saveRentals() {
    FILE *fp = fopen(RENTAL_FILE, "w");
    int i;
    struct Rental *r;

    if (fp == NULL) {
        printf("File error!\n");
        return;
    }

    for (i = 0; i < rentalCount; i++) {
        r = &rentals[i];

        fprintf(fp, "%d,%d,%d,%d,%.2f,%s,%ld,%d,%.2f,%.2f,%d,%d,%d,%s,%s,%ld,%d\n",
                r->id, r->customerID, r->vehicleID, r->days, r->bill,
                r->status, r->startTime, r->discount, r->rate, r->lateFee,
                r->driver, r->area, r->people, r->payStatus, r->payMethod,
                r->paidTime, r->rating);
    }

    fclose(fp);
}

void saveDiscounts() {
    FILE *fp = fopen(DISCOUNT_FILE, "w");
    int i;

    if (fp == NULL) {
        printf("File error!\n");
        return;
    }

    for (i = 0; i < discountCount; i++)
        fprintf(fp, "%s,%d,%s\n", discounts[i].code,
                discounts[i].percent, discounts[i].desc);

    fclose(fp);
}

void saveMaintenance() {
    FILE *fp = fopen(MAINTENANCE_FILE, "w");
    int i;

    if (fp == NULL) {
        printf("File error!\n");
        return;
    }

    for (i = 0; i < maintCount; i++)
        fprintf(fp, "%d,%d,%ld,%.2f,%s,%s\n", maints[i].id,
                maints[i].vehicleID, maints[i].date, maints[i].cost,
                maints[i].status, maints[i].desc);

    fclose(fp);
}

void saveDamage() {
    FILE *fp = fopen(DAMAGE_FILE, "w");
    int i;

    if (fp == NULL) {
        printf("File error!\n");
        return;
    }

    for (i = 0; i < damageCount; i++)
        fprintf(fp, "%d,%d,%d,%ld,%.2f,%s,%s\n", damages[i].id,
                damages[i].vehicleID, damages[i].rentalID, damages[i].date,
                damages[i].cost, damages[i].status, damages[i].desc);

    fclose(fp);
}

/* ================= LOOKUP FUNCTIONS ================= */

int findVehicle(int id) {
    int i;
    for (i = 0; i < vehicleCount; i++)
        if (vehicles[i].id == id)
            return i;
    return -1;
}

int findCustomer(int id) {
    int i;
    for (i = 0; i < customerCount; i++)
        if (customers[i].id == id)
            return i;
    return -1;
}

int findRental(int id) {
    int i;
    for (i = 0; i < rentalCount; i++)
        if (rentals[i].id == id)
            return i;
    return -1;
}

int findDiscount(char code[]) {
    int i;
    for (i = 0; i < discountCount; i++)
        if (strcmp(discounts[i].code, code) == 0)
            return i;
    return -1;
}

int countAvailable() {
    int i, n = 0;
    for (i = 0; i < vehicleCount; i++)
        if (strcmp(vehicles[i].status, "Available") == 0)
            n++;
    return n;
}

int nextCustomerID() {
    int i, max = 0;
    for (i = 0; i < customerCount; i++)
        if (customers[i].id > max)
            max = customers[i].id;
    return max + 1;
}

int nextRentalID() {
    int i, max = 0;
    for (i = 0; i < rentalCount; i++)
        if (rentals[i].id > max)
            max = rentals[i].id;
    return max + 1;
}

int nextMaintenanceID() {
    int i, max = 0;
    for (i = 0; i < maintCount; i++)
        if (maints[i].id > max)
            max = maints[i].id;
    return max + 1;
}

int nextDamageID() {
    int i, max = 0;
    for (i = 0; i < damageCount; i++)
        if (damages[i].id > max)
            max = damages[i].id;
    return max + 1;
}

int hasOpenDamage(int vehicleID) {
    int i;
    for (i = 0; i < damageCount; i++)
        if (damages[i].vehicleID == vehicleID &&
            strcmp(damages[i].status, "Open") == 0)
            return 1;
    return 0;
}

/* average rating of a vehicle, "-" if nobody rated it yet */
void ratingText(int vehicleID, char out[]) {
    int i, n = 0, sum = 0;

    for (i = 0; i < rentalCount; i++) {
        if (rentals[i].vehicleID == vehicleID && rentals[i].rating > 0) {
            sum += rentals[i].rating;
            n++;
        }
    }

    if (n == 0)
        strcpy(out, "-");
    else
        sprintf(out, "%.1f", (float)sum / n);
}
