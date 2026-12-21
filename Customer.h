#ifndef CUSTOMER_H
#define CUSTOMER_H
#include "User.h"
using namespace std;

class customer : public user {
public:
	customer(string cid = "", string uname = "", string pass = "") : user(cid, uname, pass) {}
	void displayMenu() override;
	void displayInfo() const override;
};
#endif
