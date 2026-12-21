#include "User.h"
#include <iostream>
#include <string>
using namespace std;

void user::getUserID() const {
	cout << "User ID: " << userID << endl;
}

void user::getUsername() const {
	cout << "Username: " << Username << endl;
}

void user::getPassword() const {
	cout << "Password: " << password << endl;
}

bool user::checkPassword(const string &inputPassword) const
{
	if (inputPassword == password) {
		cout << "Password is correct." << endl;
	}
	else {
		cout << "Password is incorrect." << endl;
	}
	return inputPassword == password;
}
	
void user::displayInfo() const {
	cout << "User Information: " << endl;
	cout << "User ID: " << userID << endl;
	cout << "Username: " << Username << endl;
}