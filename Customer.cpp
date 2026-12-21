#include <iostream>
#include "User.h"
using namespace std;

void customer::displayMenu() override
{
	cout << "====== MAIN MENU ======" << endl;
	cout << "1. View Movies & Shows" << endl;
	cout << "2. View Seat Map" << endl;
	cout << "3. Book a Seat" << endl;
	cout << "4. Cancel Booking" << endl;
	cout << "5. View My Bookings" << endl;
	cout << "6. Logout / Back to Main Menu" << endl;
}

void customer::displayInfo() override
{
	cout << "Role: Customer" << endl;
}