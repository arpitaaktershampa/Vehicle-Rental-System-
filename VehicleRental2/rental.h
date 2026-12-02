#ifndef RENTAL_H
#define RENTAL_H

void registerCustomer();
void rentVehicle(int customerID, int withDriver);
void returnVehicle(int customerID);
void cancelRental(int customerID);
void rentalRecords();

#endif
