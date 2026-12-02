#ifndef COMMON_H
#define COMMON_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>

#define ACCOUNT_FILE     "accounts.txt"
#define VEHICLE_FILE     "vehicles.txt"
#define CUSTOMER_FILE    "customers.txt"
#define RENTAL_FILE      "rentals.txt"
#define DISCOUNT_FILE    "discounts.txt"
#define MAINTENANCE_FILE "maintenance.txt"
#define DAMAGE_FILE      "damage.txt"

#define ADMIN_EMAIL "arpita@gmail.com"
#define ADMIN_PASS  "Arpita@12345678"

#define MAX_VEHICLES  100
#define MAX_CUSTOMERS 100
#define MAX_RENTALS   500
#define MAX_DISCOUNTS 50
#define MAX_RECORDS   200

#define LOW_LIMIT     2
#define LATE_RATE     1.25f
#define DRIVER_FEE    20.0f   /* extra per day when a driver is included */
#define CANCEL_HOURS  12      /* free-to-cancel window after booking */
#define CANCEL_FEE    0.40f   /* 40% of the bill is charged on cancel */
#define AREA_COUNT    3

struct Account {
    char email[60], salt[30], passwordHash[30];
    char role[20], securityHash[30];
    int customerID;
};

struct Vehicle {
    int id;
    char name[50], type[20];
    float rent;
    char status[20];          /* Available / Rented / Maintenance */
};

struct Customer {
    int id;
    char name[50], phone[20];
};

struct Rental {
    int id, customerID, vehicleID, days;
    float bill;               /* expected bill, then final bill */
    char status[20];          /* Rented / Returned / Cancelled */
    long startTime;           /* booking time */
    int discount;             /* discount percent used */
    float rate;               /* per day rate (vehicle + driver) */
    float lateFee;
    int driver, area, people; /* driver ride: area 1..AREA_COUNT */
    char payStatus[20];       /* Unpaid / Paid */
    char payMethod[20];
    long paidTime;
    int rating;               /* 0 = not rated, else 1..5 */
};

struct Discount {
    char code[20];
    int percent;
    char desc[50];
};

struct Maintenance {
    int id, vehicleID;
    long date;
    float cost;
    char status[12];          /* Open / Done */
    char desc[60];
};

struct Damage {
    int id, vehicleID, rentalID;
    long date;
    float cost;
    char status[12];          /* Open / Resolved */
    char desc[60];
};

extern struct Vehicle     vehicles[MAX_VEHICLES];
extern struct Customer    customers[MAX_CUSTOMERS];
extern struct Rental      rentals[MAX_RENTALS];
extern struct Discount    discounts[MAX_DISCOUNTS];
extern struct Maintenance maints[MAX_RECORDS];
extern struct Damage      damages[MAX_RECORDS];
extern int vehicleCount, customerCount, rentalCount;
extern int discountCount, maintCount, damageCount;
extern const char *areaNames[];

void clearInput();
void getInput(char text[], int size);
int getInt();
float getFloat();
void pauseScreen();
void line();
void getPassword(char password[]);
void makeHash(char text[], char salt[], char output[]);
int strongPassword(char p[]);
void formatTime(long t, char out[]);

void loadData();
void saveVehicles();
void saveCustomers();
void saveRentals();
void saveDiscounts();
void saveMaintenance();
void saveDamage();

int findVehicle(int id);
int findCustomer(int id);
int findRental(int id);
int findDiscount(char code[]);
int countAvailable();
int nextCustomerID();
int nextRentalID();
int nextMaintenanceID();
int nextDamageID();
int hasOpenDamage(int vehicleID);
void ratingText(int vehicleID, char out[]);

#endif
