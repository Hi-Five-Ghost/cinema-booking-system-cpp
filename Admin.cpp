#include "Admin.h"
#include <iostream>
using namespace std;

void admin::displayMenu()
{
	cout << "====== ADMIN MENU ======" << endl;
	cout << "1. Add Movie" << endl;
	cout << "2. Add Show" << endl;
	cout << "3. View All Movies" << endl;
	cout << "4. View All Shows" << endl;
	cout << "5. View All Bookings" << endl;
	cout << "6. Logout / Back to Main Menu" << endl;
	cout << "=========================" << endl;
	cout << endl;
}

void admin::displayInfo() const
{
	cout << "Role: Admin" << endl;
}