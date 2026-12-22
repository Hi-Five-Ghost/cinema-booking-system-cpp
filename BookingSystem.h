#ifndef BOOKINGSYSTEM_H
#define BOOKINGSYSTEM_H

#include "User.h"
#include "Admin.h"
#include "Customer.h"
#include "Movie.h"
#include <string>
using namespace std;

class BookingSystem {
private:
	static const int MAX_MOVIES = 50;
	static const int MAX_USERS = 100;

	movie movies[MAX_MOVIES];
	int movieCount;

	user* users[MAX_USERS];
	string passwords[MAX_USERS];
	int userCount;

	user* currentUser;

	int readMenuChoice(int minVal, int maxVal) const;
	int findUser(const string& nameOrId) const;
	int findMovie(const string& id) const;

	void seedUsers();
	void loadUsers();
	void saveUsers() const;
	void loadMovies();
	void saveMovies() const;

	void registerCustomer();
	void addMovie();
	void viewMovies() const;

	void adminMenu();
	void customerMenu();

public:
	BookingSystem();
	~BookingSystem();
	void run();
};

#endif
