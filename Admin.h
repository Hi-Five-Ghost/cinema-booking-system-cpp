#ifndef ADMIN_H
#define ADMIN_H
#include "User.h"
using namespace std;

class admin : public user {
public:
	admin (string id,string uname, string pass) : user(id, uname, pass) {}
	void displayMenu() override;
	void displayInfo() const override;
};

#endif