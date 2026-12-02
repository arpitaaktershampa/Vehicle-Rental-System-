#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>
#include <conio.h>
#include "auth.h"
#include "common.h"
#include "admin.h"
#include "staff.h"
#include "customer.h"

/* makes the recovery answer case-insensitive (Black = black) */
void lowerText(char s[]) {
    int i;

    for (i = 0; s[i] != '\0'; i++)
        s[i] = (char)tolower((unsigned char)s[i]);
}

int emailExists(char email[]) {
    FILE *fp;
    struct Account a;

    fp = fopen(ACCOUNT_FILE, "r");

    if (fp == NULL)
        return 0;

    while (fscanf(fp, "%59[^,],%29[^,],%29[^,],%19[^,],%29[^,],%d\n",
                  a.email, a.salt, a.passwordHash,
                  a.role, a.securityHash, &a.customerID) == 6) {

        if (strcmp(a.email, email) == 0) {
            fclose(fp);
            return 1;
        }
    }

    fclose(fp);
    return 0;
}

void registerAccount(char role[]) {
    FILE *fp;
    struct Account a;
    char password[50], answer[50];
    char name[50], phone[20];
    int isCustomer = (strcmp(role, "Customer") == 0);

    printf("\nEnter your email: ");
    getInput(a.email, sizeof(a.email));

    if (strchr(a.email, '@') == NULL ||
        strchr(a.email, '.') == NULL) {
        printf("Invalid email! Please enter a valid email.\n");
        return;
    }

    if (emailExists(a.email)) {
        printf("Email already exists!\n");
        return;
    }

    getPassword(password);

    if (!strongPassword(password)) {
        printf("\nWeak password! It must contain:\n");
        printf("- At least 8 characters\n");
        printf("- One uppercase letter\n");
        printf("- One lowercase letter\n");
        printf("- One number\n");
        printf("- One special character\n");
        return;
    }

    printf("What is your favorite color? (recovery answer): ");
    getInput(answer, sizeof(answer));
    lowerText(answer);

    a.customerID = 0;

    if (isCustomer) {
        if (customerCount >= MAX_CUSTOMERS) {
            printf("Customer limit reached!\n");
            return;
        }

        printf("Enter your full name: ");
        getInput(name, sizeof(name));

        printf("Enter your phone number: ");
        getInput(phone, sizeof(phone));

        a.customerID = nextCustomerID();
    }

    strcpy(a.role, role);

    sprintf(a.salt, "%lu",
            (unsigned long)time(NULL) + (unsigned long)rand());

    makeHash(password, a.salt, a.passwordHash);
    makeHash(answer, a.salt, a.securityHash);

    fp = fopen(ACCOUNT_FILE, "a");

    if (fp == NULL) {
        printf("Cannot open account file!\n");
        return;
    }

    fprintf(fp, "%s,%s,%s,%s,%s,%d\n",
            a.email, a.salt, a.passwordHash,
            a.role, a.securityHash, a.customerID);

    fclose(fp);

    if (isCustomer) {
        customers[customerCount].id = a.customerID;
        strcpy(customers[customerCount].name, name);
        strcpy(customers[customerCount].phone, phone);
        customerCount++;
        saveCustomers();
    }

    printf("\nRegistration Successful!\n");
    printf("Your Role: %s\n", isCustomer ? "CUSTOMER" : "STAFF");

    if (isCustomer)
        printf("Your Customer ID: %d\n", a.customerID);
}

/* Called after 3 wrong passwords. Asks the security question and, if the
   answer is right, lets the user set a new password.
   Returns 1 if the password was changed. */
int recoverPassword(char email[]) {
    FILE *fp, *temp;
    struct Account a;
    char answer[50], hash[30], newPass[50], confirm[50];
    int verified = 0, changed = 0;

    printf("\nToo many wrong attempts!\n");
    printf("Security question: What is your favorite color?\n");
    printf("Your answer: ");
    getInput(answer, sizeof(answer));
    lowerText(answer);

    fp = fopen(ACCOUNT_FILE, "r");

    if (fp == NULL)
        return 0;

    while (fscanf(fp, "%59[^,],%29[^,],%29[^,],%19[^,],%29[^,],%d\n",
                  a.email, a.salt, a.passwordHash,
                  a.role, a.securityHash, &a.customerID) == 6) {

        if (strcmp(email, a.email) == 0) {
            makeHash(answer, a.salt, hash);

            if (strcmp(hash, a.securityHash) == 0)
                verified = 1;

            break;
        }
    }

    fclose(fp);

    if (!verified) {
        printf("\nWrong answer! Password was not changed.\n");
        return 0;
    }

    printf("\nCorrect answer! Set a new password.\n");

    printf("Enter new password:\n");
    getPassword(newPass);

    printf("Confirm new password:\n");
    getPassword(confirm);

    if (strcmp(newPass, confirm) != 0) {
        printf("New passwords do not match!\n");
        return 0;
    }

    if (!strongPassword(newPass)) {
        printf("Weak password! Use 8+ characters with uppercase, lowercase, number and special character.\n");
        return 0;
    }

    fp = fopen(ACCOUNT_FILE, "r");
    temp = fopen("temp.txt", "w");

    if (fp == NULL || temp == NULL) {
        if (fp != NULL) fclose(fp);
        if (temp != NULL) fclose(temp);
        return 0;
    }

    while (fscanf(fp, "%59[^,],%29[^,],%29[^,],%19[^,],%29[^,],%d\n",
                  a.email, a.salt, a.passwordHash,
                  a.role, a.securityHash, &a.customerID) == 6) {

        if (strcmp(email, a.email) == 0) {
            makeHash(newPass, a.salt, a.passwordHash);
            changed = 1;
        }

        fprintf(temp, "%s,%s,%s,%s,%s,%d\n",
                a.email, a.salt, a.passwordHash,
                a.role, a.securityHash, a.customerID);
    }

    fclose(fp);
    fclose(temp);

    if (changed && remove(ACCOUNT_FILE) == 0 &&
        rename("temp.txt", ACCOUNT_FILE) == 0) {
        printf("\nPassword changed successfully! Please log in with your new password.\n");
        return 1;
    }

    remove("temp.txt");
    printf("Could not update account file!\n");
    return 0;
}

/* 3 password attempts, then the favorite color question */
int authenticate(char email[], char requiredRole[], int *customerID) {
    FILE *fp;
    struct Account a, found;
    char password[50], hash[30];
    int exists = 0, tries;

    printf("\nEnter your email: ");
    getInput(email, 60);

    fp = fopen(ACCOUNT_FILE, "r");

    if (fp == NULL) {
        printf("No registered account found!\n");
        return 0;
    }

    while (fscanf(fp, "%59[^,],%29[^,],%29[^,],%19[^,],%29[^,],%d\n",
                  a.email, a.salt, a.passwordHash,
                  a.role, a.securityHash, &a.customerID) == 6) {

        if (strcmp(email, a.email) == 0) {
            found = a;
            exists = 1;
            break;
        }
    }

    fclose(fp);

    for (tries = 1; tries <= 3; tries++) {
        getPassword(password);

        if (exists) {
            makeHash(password, found.salt, hash);

            if (strcmp(hash, found.passwordHash) == 0 &&
                strcmp(found.role, requiredRole) == 0) {
                *customerID = found.customerID;
                return 1;
            }
        }

        printf("\nIncorrect email or password!");

        if (tries < 3)
            printf(" Attempts left: %d\n", 3 - tries);
        else
            printf("\n");
    }

    /* only a real Staff or Customer account of this login type can recover */
    if (exists && strcmp(found.role, requiredRole) == 0)
        recoverPassword(email);

    return 0;
}

void resetPassword() {
    FILE *fp, *temp;
    struct Account a;
    char email[60], current[50], newPass[50], confirm[50], hash[30];
    int found = 0, changed = 0;

    printf("\nEnter account email: ");
    getInput(email, sizeof(email));

    fp = fopen(ACCOUNT_FILE, "r");

    if (fp == NULL) {
        printf("No account found!\n");
        return;
    }

    printf("Enter current password:\n");
    getPassword(current);

    printf("Enter new password:\n");
    getPassword(newPass);

    printf("Confirm new password:\n");
    getPassword(confirm);

    temp = fopen("temp.txt", "w");

    if (temp == NULL) {
        fclose(fp);
        return;
    }

    while (fscanf(fp, "%59[^,],%29[^,],%29[^,],%19[^,],%29[^,],%d\n",
                  a.email, a.salt, a.passwordHash,
                  a.role, a.securityHash, &a.customerID) == 6) {

        if (strcmp(email, a.email) == 0) {
            found = 1;
            makeHash(current, a.salt, hash);

            if (strcmp(hash, a.passwordHash) == 0) {
                if (strcmp(newPass, confirm) != 0)
                    printf("New passwords do not match!\n");
                else if (!strongPassword(newPass))
                    printf("Weak password! Use 8+ characters with uppercase, lowercase, number and special character.\n");
                else {
                    makeHash(newPass, a.salt, a.passwordHash);
                    changed = 1;
                }
            }
        }

        fprintf(temp, "%s,%s,%s,%s,%s,%d\n",
                a.email, a.salt, a.passwordHash,
                a.role, a.securityHash, a.customerID);
    }

    fclose(fp);
    fclose(temp);

    if (changed) {
        if (remove(ACCOUNT_FILE) == 0 &&
            rename("temp.txt", ACCOUNT_FILE) == 0)
            printf("Password reset process completed.\n");
        else
            printf("Could not update account file!\n");
    }
    else {
        remove("temp.txt");

        if (!found)
            printf("Incorrect email or current password!\n");
        else
            printf("Password was not changed.\n");
    }
}

void adminLogin() {
    char email[60], password[50];

    printf("\nEnter your email: ");
    getInput(email, sizeof(email));

    getPassword(password);

    if (strcmp(email, ADMIN_EMAIL) == 0 &&
        strcmp(password, ADMIN_PASS) == 0) {

        printf("\nLogin Successful!\n");
        printf("Welcome to Vehicle Rental System!\n");
        printf("Logged in as: ADMIN\n");
        adminDashboard();
    }
    else {
        printf("\nIncorrect email or password!\n");
    }
}

void staffLogin() {
    char email[60];
    int dummy;

    if (authenticate(email, "Staff", &dummy)) {
        printf("\nLogin Successful!\n");
        printf("Welcome to Vehicle Rental System!\n");
        printf("Logged in as: STAFF\n");
        staffDashboard();
    }
}

void customerLogin() {
    char email[60];
    int customerID;

    if (authenticate(email, "Customer", &customerID)) {
        printf("\nLogin Successful!\n");
        printf("Welcome to Vehicle Rental System!\n");
        printf("Logged in as: CUSTOMER\n");
        customerDashboard(customerID);
    }
}
