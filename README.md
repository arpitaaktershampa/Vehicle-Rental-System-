 Vehicle Rental System

A vehicle rental management system built in two versions:

1. **Console version** in C, using text files for storage
2. **Website version** in PHP, HTML and CSS, using a MySQL database (XAMPP)

Built as a Software Development Capstone project by **Group 04**, Department of Software Engineering, Daffodil International University.

## Features
- Role-based access: Admin, Staff, Customer
- Registration and secure login (strong password rule, hashed passwords)
- Vehicle management: add, update, search, list
- Booking, return and cancellation of rentals
- Discounts, late fee and cancellation fee
- Payment records and receipts
- Maintenance records
- Password recovery with a security question (console version)

## Tech stack

| Part | Console version | Website version |
|---|---|---|
| Language | C | PHP, HTML, CSS |
| Storage | Text files | MySQL (`vehicle_rental_db`, 9 tables) |
| Tools | Code::Blocks / GCC | XAMPP (Apache + MySQL), phpMyAdmin, VS Code |

## Repository structure
```
/console        C source files (.c / .h)
/website        PHP, HTML, CSS files
/database       vehicle_rental_db.sql (exported from phpMyAdmin)
/screenshots    Project screenshots
/docs           Report, slides, documentation
```

## Run the console version
```bash
cd console
gcc *.c -o VehicleRental
./VehicleRental
```
`conio.h` is used for hidden password input, so use Windows with MinGW or Code::Blocks.

## Run the website (XAMPP)
1. Install XAMPP and start **Apache** and **MySQL**.
2. Copy the `website` folder into `C:\xampp\htdocs\vehicle-rental`.
3. Open `http://localhost/phpmyadmin` and create a database named `vehicle_rental_db`.
4. Click **Import** and choose `database/vehicle_rental_db.sql`.
5. Check the database settings in the PHP connection file (host `localhost`, user `root`, empty password by default).
6. Open `http://localhost/vehicle-rental` in your browser.

## Screenshots
| Home | Registration | Database |
|---|---|---|
| ![Home](screenshots/home.png) | ![Register](screenshots/register.png) | ![DB](screenshots/database.png) |

## Testing
The console version passed 37 test cases (login, vehicles, rentals, discounts, cancellation, payment, receipt, rating, driver, maintenance, notifications).

## Future work
- Online card and mobile payment
- Email or SMS reminders
- Maps for the driver service
- Mobile-friendly interface
