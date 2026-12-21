#include <iostream>
#include "Customer.h"
using namespace std;

void customer::displayMenu()
{
	cout << "====== CUSTOMER MENU ======" << endl;
	cout << "1. View Movies & Shows" << endl;
	cout << "2. View Seat Map" << endl;
	cout << "3. Book a Seat" << endl;
	cout << "4. Cancel Booking" << endl;
	cout << "5. View My Bookings" << endl;
	cout << "6. Logout / Back to Main Menu" << endl;
	cout << "============================" << endl;
	cout << endl;
}

void customer::displayInfo() const
{
	cout << "Role: Customer" << endl;
}