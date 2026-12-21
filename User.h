#ifndef USER_H
#define USER_H

#include <string>
using namespace std;

class user {
protected:
	string userID;
	string Username;
	string password;
public:
	user(string id = "", string name = "", string pass = "") : userID(id), Username(name), password(pass) {}
	void getUserID() const;
	void getUsername() const;
	void getPassword() const;
	bool checkPassword(const string& inputPassword) const;
	virtual void displayInfo() const;
	virtual void displayMenu() = 0;

};

#endif