#ifndef BOOKINGSYSTEM_H
#define BOOKINGSYSTEM_H

#include "User.h"
#include "Admin.h"
#include "Customer.h"
#include "Movie.h"
#include "Screen.h"
#include <string>
#include <vector>
using namespace std;

class BookingSystem {
private:
	struct ShowRecord {
		string showID;
		string movieID;
		string date;
		string startTime;
	};

	struct BookingRecord {
		string userID;
		string showID;
		string movieID;
		string seatNo;
		double price;
	};

	static const int MAX_MOVIES = 50;
	static const int MAX_USERS = 100;

	movie movies[MAX_MOVIES];
	int movieCount;
	Screen screen;
	vector<ShowRecord> shows;
	vector<vector<Seat*>> seatsByShow;
	vector<BookingRecord> bookings;

	user* users[MAX_USERS];
	string passwords[MAX_USERS];
	int userCount;

	user* currentUser;

	int readMenuChoice(int minVal, int maxVal) const;
	int findUser(const string& nameOrId) const;
	int findMovie(const string& id) const;
	int selectMovie() const;
	int selectShow() const;
	void initializeSeats(int showIndex);

	void seedUsers();
	void loadUsers();
	void saveUsers() const;
	void loadMovies();
	void saveMovies() const;

	void registerCustomer();
	void addMovie();
	void viewMovies() const;
	void addShow();
	void viewShows() const;
	void viewAllBookings() const;
	void viewSeatMap();
	void bookSeat();
	void cancelBooking();
	void viewMyBookings() const;

	void adminMenu();
	void customerMenu();

public:
	BookingSystem();
	~BookingSystem();
	void run();
};

#endif
