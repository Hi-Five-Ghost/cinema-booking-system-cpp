#ifndef USER_H
#define USER_H

#include <string>
using namespace std;

class user {
protected:
	string userID;
	string username;
	string password;
public:
	user(string id = "", string name = "", string pass = "") : userID(id), username(name), password(pass) {}
	const string& getUserID() const;
	const string& getUsername() const;
	const string& getPassword() const;
	bool checkPassword(const string& inputPassword) const;
	virtual void displayInfo() const;
	virtual void displayMenu() = 0;

};

#endif