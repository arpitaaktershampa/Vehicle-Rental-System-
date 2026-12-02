
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "common.h"
#include "discount.h"

/* ================= DISCOUNT OFFERS ================= */

/* used by customers, staff and admin */
void viewDiscounts() {
    int i;

    printf("\n========== DISCOUNT OFFERS ==========\n");

    if (discountCount == 0) {
        printf("No discount offers right now.\n");
        return;
    }

    printf("%-14s%-10s%s\n", "Code", "Discount", "Details");
    printf("----------------------------------------------\n");

    for (i = 0; i < discountCount; i++)
        printf("%-14s%-10d%s\n", discounts[i].code,
               discounts[i].percent, discounts[i].desc);

    printf("----------------------------------------------\n");
    printf("Use the code when renting a vehicle.\n");
}

void createDiscount() {
    struct Discount d;
    int i, percent;

    if (discountCount >= MAX_DISCOUNTS) {
        printf("Discount limit reached!\n");
        return;
    }

    printf("Enter discount code (or 0 to cancel): ");
    getInput(d.code, sizeof(d.code));

    if (strcmp(d.code, "0") == 0) {
        printf("Cancelled.\n");
        return;
    }

    if (strlen(d.code) == 0 || strchr(d.code, ',') != NULL ||
        strchr(d.code, ' ') != NULL) {
        printf("Invalid code! Use letters and numbers only.\n");
        return;
    }

    for (i = 0; d.code[i] != '\0'; i++)
        d.code[i] = (char)toupper((unsigned char)d.code[i]);

    if (findDiscount(d.code) != -1) {
        printf("This code already exists!\n");
        return;
    }

    printf("Enter discount percent (1-90): ");
    percent = getInt();

    if (percent < 1 || percent > 90) {
        printf("Invalid percent!\n");
        return;
    }

    d.percent = percent;

    printf("Enter short details: ");
    getInput(d.desc, sizeof(d.desc));

    if (strlen(d.desc) == 0)
        strcpy(d.desc, "Special offer");

    discounts[discountCount++] = d;
    saveDiscounts();

    printf("Discount offer created and saved.\n");
}

void deleteDiscount() {
    char code[20];
    int i, idx;

    printf("Enter discount code to delete (or 0 to cancel): ");
    getInput(code, sizeof(code));

    if (strcmp(code, "0") == 0) {
        printf("Cancelled.\n");
        return;
    }

    for (i = 0; code[i] != '\0'; i++)
        code[i] = (char)toupper((unsigned char)code[i]);

    idx = findDiscount(code);

    if (idx == -1) {
        printf("Discount code not found!\n");
        return;
    }

    for (i = idx; i < discountCount - 1; i++)
        discounts[i] = discounts[i + 1];

    discountCount--;
    saveDiscounts();

    printf("Discount offer deleted.\n");
}

/* admin and staff */
void discountManagement() {
    int choice;

    do {
        printf("\n========== MANAGE DISCOUNT OFFERS ==========\n");
        printf("1. Create Discount Offer\n");
        printf("2. View Discount Offers\n");
        printf("3. Delete Discount Offer\n");
        printf("0. Back\n");
        line();

        printf("Enter your choice: ");
        choice = getInt();

        switch (choice) {
            case 1: createDiscount(); break;
            case 2: viewDiscounts(); break;
            case 3: deleteDiscount(); break;
            case 0: break;
            default: printf("Invalid choice!\n");
        }

        if (choice != 0)
            pauseScreen();

    } while (choice != 0);
}
