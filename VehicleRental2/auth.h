#ifndef AUTH_H
#define AUTH_H

void lowerText(char s[]);
int emailExists(char email[]);
void registerAccount(char role[]);
int recoverPassword(char email[]);
int authenticate(char email[], char requiredRole[], int *customerID);
void resetPassword();
void adminLogin();
void staffLogin();
void customerLogin();

#endif
