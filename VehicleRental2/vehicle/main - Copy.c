#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "common.h"
#include "auth.h"

int main() {
    int choice;

    srand((unsigned int)time(NULL));
    loadData();

    do {
        printf("\n========== VEHICLE RENTAL SYSTEM ==========\n");
        printf("1. Admin Login\n");
        printf("2. Staff Login\n");
        printf("3. Customer Login\n");
        printf("4. Customer Sign Up\n");
        printf("5. Reset Password\n");
        printf("0. Exit\n");
        printf("------------------------------------------\n");

        printf("Enter your choice: ");
        choice = getInt();

        switch (choice) {
            case 1: adminLogin(); break;
            case 2: staffLogin(); break;
            case 3: customerLogin(); break;
            case 4: registerAccount("Customer"); break;
            case 5: resetPassword(); break;
            case 0: printf("Thank you for using Vehicle Rental System!\n"); break;
            default: printf("Invalid choice!\n");
        }

    } while (choice != 0);

    return 0;
}
