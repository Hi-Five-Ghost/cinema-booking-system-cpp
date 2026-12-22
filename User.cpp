#include "User.h"
#include <iostream>
#include <string>
using namespace std;

const string& user::getUserID() const {
	return userID;
}

const string& user::getUsername() const {
	return username;
}

const string& user::getPassword() const {
	return password;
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
	cout << "Username: " << username << endl;
}
