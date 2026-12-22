#include "BookingSystem.h"
#include <iostream>
#include <fstream>
using namespace std;

BookingSystem::BookingSystem() {
	movieCount = 0;
	userCount = 0;
	currentUser = nullptr;
	screen.setScreenId("S1");
	screen.setRows(5);
	screen.setCols(8);

	for (int i = 0; i < MAX_USERS; i++) {
		users[i] = nullptr;
	}

	loadUsers();
	if (userCount == 0) {
		seedUsers();
		saveUsers();
	}

	loadMovies();
}

BookingSystem::~BookingSystem() {
	saveMovies();
	saveUsers();

	for (vector<Seat*>& showSeats : seatsByShow) {
		for (Seat* seat : showSeats) {
			delete seat;
		}
	}

	for (int i = 0; i < userCount; i++) {
		delete users[i];
		users[i] = nullptr;
	}
}

int BookingSystem::readMenuChoice(int minVal, int maxVal) const {
	int choice;
	cin >> choice;

	if (cin.fail()) {
		cin.clear();
		cin.ignore(1000, '\n');
		return -1;
	}

	cin.ignore(1000, '\n'); 

	if (choice < minVal || choice > maxVal) {
		return -1;
	}
	return choice;
}

int BookingSystem::findUser(const string& nameOrId) const {
	for (int i = 0; i < userCount; i++) {
		if (users[i] != nullptr) {
			if (users[i]->getUserID() == nameOrId || users[i]->getUsername() == nameOrId) {
				return i;
			}
		}
	}
	return -1;
}

int BookingSystem::findMovie(const string& id) const {
	for (int i = 0; i < movieCount; i++) {
		if (movies[i].getMovieID() == id) {
			return i;
		}
	}
	return -1;
}

int BookingSystem::selectMovie() const {
	if (movieCount == 0) {
		cout << "No movies found." << endl;
		return -1;
	}

	viewMovies();
	string movieId;
	cout << "Enter Movie ID: ";
	getline(cin, movieId);

	const int movieIndex = findMovie(movieId);
	if (movieIndex == -1) {
		cout << "Movie not found." << endl;
	}
	return movieIndex;
}

int BookingSystem::selectShow() const {
	if (shows.empty()) {
		cout << "No shows are available. Ask an admin to add a show." << endl;
		return -1;
	}

	viewShows();
	string showID;
	cout << "Enter Show ID: ";
	getline(cin, showID);
	for (size_t i = 0; i < shows.size(); i++) {
		if (shows[i].showID == showID) {
			return static_cast<int>(i);
		}
	}
	cout << "Show not found." << endl;
	return -1;
}

void BookingSystem::initializeSeats(int showIndex) {
	if (seatsByShow.size() < shows.size()) {
		seatsByShow.resize(shows.size());
	}
	if (seatsByShow[showIndex].empty()) {
		seatsByShow[showIndex].resize(screen.getTotalSeats(), nullptr);
		screen.createSeats(seatsByShow[showIndex].data());
	}
}

void BookingSystem::seedUsers() {
	if (userCount < MAX_USERS) {
		users[userCount] = new admin("A1", "admin", "admin123");
		passwords[userCount] = "admin123";
		userCount++;
	}
	if (userCount < MAX_USERS) {
		users[userCount] = new customer("C1", "customer", "1234");
		passwords[userCount] = "1234";
		userCount++;
	}
}


void BookingSystem::loadUsers() {
	ifstream inFile("users.txt", ios::in);
	if (!inFile) {
		cout << "File not found" << endl;
		return;
	}


	userCount = 0;
	string role, id, uname, pass;

	while (userCount < MAX_USERS && getline(inFile, role, '|')) {
		if (!getline(inFile, id, '|')) break;
		if (!getline(inFile, uname, '|')) break;
		if (!getline(inFile, pass)) break;

		if (role == "ADMIN") {
			users[userCount] = new admin(id, uname, pass);
		}
		else {
			users[userCount] = new customer(id, uname, pass);
		}
		passwords[userCount] = pass;
		userCount++;
	}
	inFile.close();
}

void BookingSystem::saveUsers() const {
	ofstream outFile("users.txt", ios::out);
	if (!outFile) {
		cout << "File not found" << endl;
		return;
	}

	for (int i = 0; i < userCount; i++) {
		if (users[i] == nullptr) continue;

		string role = (dynamic_cast<admin*>(users[i]) != nullptr) ? "ADMIN" : "CUSTOMER";
		outFile << role << "|" << users[i]->getUserID() << "|"
			<< users[i]->getUsername() << "|" << passwords[i] << "\n";
	}
	outFile.close();
}

void BookingSystem::loadMovies() {
	ifstream inFile("movies.txt", ios::in);
	if (!inFile) {
		cout << "File not found" << endl;
		return;
	}

	movieCount = 0;
	string id, title, restOfLine;
	int duration;

	while (movieCount < MAX_MOVIES && getline(inFile, id, '|')) {
		if (!getline(inFile, title, '|')) break;
		if (!(inFile >> duration)) break;
		getline(inFile, restOfLine); 

		movies[movieCount] = movie(id, title, duration);
		movieCount++;
	}
	inFile.close();
}

void BookingSystem::saveMovies() const {
	ofstream outFile("movies.txt", ios::out);
	if (!outFile) {
		cout << "File not found" << endl;
		return;
	}

	for (int i = 0; i < movieCount; i++) {
		outFile << movies[i].getMovieID() << "|"
			<< movies[i].getTitle() << "|"
			<< movies[i].getDuration() << "\n";
	}
	outFile.close();
}

void BookingSystem::registerCustomer() {
	if (userCount >= MAX_USERS) {
		cout << "User limit reached." << endl;
		return;
	}

	string id, uname, pass;
	cout << "Enter Customer ID: ";
	getline(cin, id);
	cout << "Enter Username: ";
	getline(cin, uname);
	cout << "Enter Password: ";
	getline(cin, pass);

	if (findUser(id) != -1 || findUser(uname) != -1) {
		cout << "User already exists." << endl;
		return;
	}

	users[userCount] = new customer(id, uname, pass);
	passwords[userCount] = pass;
	userCount++;
	saveUsers();
	cout << "Registered successfully." << endl;
}

void BookingSystem::addMovie() {
	if (movieCount >= MAX_MOVIES) {
		cout << "Movie limit reached." << endl;
		return;
	}

	string id, title;
	int duration;

	cout << "Enter Movie ID: ";
	getline(cin, id);
	if (findMovie(id) != -1) {
		cout << "Movie ID already exists." << endl;
		return;
	}

	cout << "Enter Title: ";
	getline(cin, title);
	cout << "Enter Duration (minutes): ";
	duration = readMenuChoice(1, 600);
	if (duration == -1) {
		cout << "Invalid duration." << endl;
		return;
	}

	movies[movieCount] = movie(id, title, duration);
	movieCount++;
	saveMovies();
	cout << "Movie added." << endl;
}

void BookingSystem::viewMovies() const {
	if (movieCount == 0) {
		cout << "No movies found." << endl;
		return;
	}

	for (int i = 0; i < movieCount; i++) {
		movies[i].display();
		cout << "-------------------" << endl;
	}
}

void BookingSystem::addShow() {
	const int movieIndex = selectMovie();
	if (movieIndex == -1) {
		return;
	}

	string showID;
	cout << "Enter Show ID: ";
	getline(cin, showID);
	for (const ShowRecord& show : shows) {
		if (show.showID == showID) {
			cout << "Show ID already exists." << endl;
			return;
		}
	}

	string date, startTime;
	cout << "Enter show date (YYYY-MM-DD): ";
	getline(cin, date);
	cout << "Enter start time (HH:MM): ";
	getline(cin, startTime);
	shows.push_back({ showID, movies[movieIndex].getMovieID(), date, startTime });
	cout << "Show added successfully." << endl;
}

void BookingSystem::viewShows() const {
	if (shows.empty()) {
		cout << "No shows found." << endl;
		return;
	}

	for (const ShowRecord& show : shows) {
		const int movieIndex = findMovie(show.movieID);
		cout << "Show ID: " << show.showID
			<< " | Movie: " << (movieIndex == -1 ? show.movieID : movies[movieIndex].getTitle())
			<< " | Date: " << show.date
			<< " | Time: " << show.startTime << endl;
	}
}

void BookingSystem::viewAllBookings() const {
	if (bookings.empty()) {
		cout << "No bookings found." << endl;
		return;
	}

	for (const BookingRecord& booking : bookings) {
		const int movieIndex = findMovie(booking.movieID);
		cout << "Customer: " << booking.userID
			<< " | Show: " << booking.showID
			<< " | Movie: " << (movieIndex == -1 ? booking.movieID : movies[movieIndex].getTitle())
			<< " | Seat: " << booking.seatNo
			<< " | Price: $" << booking.price << endl;
	}
}

void BookingSystem::viewSeatMap() {
	const int showIndex = selectShow();
	if (showIndex == -1) {
		return;
	}

	initializeSeats(showIndex);
	const int movieIndex = findMovie(shows[showIndex].movieID);
	cout << "Seat map for " << movies[movieIndex].getTitle()
		<< " (Show " << shows[showIndex].showID << ", O = available, X = booked)" << endl;
	for (size_t i = 0; i < seatsByShow[showIndex].size(); i++) {
		if (i % screen.getCols() == 0) {
			cout << endl;
		}
		const Seat& seat = *seatsByShow[showIndex][i];
		cout << "[" << seat.getSeatNo() << ":"
			<< (seat.isBooked() ? "X" : "O") << "] ";
	}
	cout << endl;
}

void BookingSystem::bookSeat() {
	const int showIndex = selectShow();
	if (showIndex == -1) {
		return;
	}

	initializeSeats(showIndex);
	cout << "Enter seat number (for example A1): ";
	string seatNo;
	getline(cin, seatNo);

	Seat* selectedSeat = nullptr;
	for (Seat* seat : seatsByShow[showIndex]) {
		if (seat->getSeatNo() == seatNo) {
			selectedSeat = seat;
			break;
		}
	}
	if (selectedSeat == nullptr) {
		cout << "Seat not found." << endl;
		return;
	}
	if (!selectedSeat->book()) {
		cout << "That seat is already booked." << endl;
		return;
	}

	bookings.push_back({ currentUser->getUserID(), shows[showIndex].showID,
		shows[showIndex].movieID, selectedSeat->getSeatNo(), selectedSeat->getPrice() });
	cout << "Seat booked successfully. Price: $" << selectedSeat->getPrice() << endl;
}

void BookingSystem::cancelBooking() {
	const int showIndex = selectShow();
	if (showIndex == -1) {
		return;
	}

	const string userID = currentUser->getUserID();
	const string showID = shows[showIndex].showID;
	bool hasBookings = false;
	for (const BookingRecord& booking : bookings) {
		if (booking.userID == userID && booking.showID == showID) {
			if (!hasBookings) {
				cout << "Your booked seats for this show: ";
				hasBookings = true;
			}
			cout << booking.seatNo << " ";
		}
	}
	if (!hasBookings) {
		cout << "You have no bookings for this show." << endl;
		return;
	}

	cout << endl << "Enter seat number to cancel: ";
	string seatNo;
	getline(cin, seatNo);
	for (size_t i = 0; i < bookings.size(); i++) {
		const BookingRecord& booking = bookings[i];
		if (booking.userID == userID && booking.showID == showID && booking.seatNo == seatNo) {
			initializeSeats(showIndex);
			for (Seat* seat : seatsByShow[showIndex]) {
				if (seat->getSeatNo() == seatNo) {
					seat->release();
					break;
				}
			}
			bookings.erase(bookings.begin() + i);
			cout << "Booking cancelled." << endl;
			return;
		}
	}
	cout << "You do not have a booking for that seat." << endl;
}

void BookingSystem::viewMyBookings() const {
	const string userID = currentUser->getUserID();
	bool found = false;
	for (const BookingRecord& booking : bookings) {
		if (booking.userID == userID) {
			const int movieIndex = findMovie(booking.movieID);
			cout << "Movie: " << (movieIndex == -1 ? booking.movieID : movies[movieIndex].getTitle())
				<< " | Show: " << booking.showID
				<< " | Seat: " << booking.seatNo
				<< " | Price: $" << booking.price << endl;
			found = true;
		}
	}
	if (!found) {
		cout << "You have no bookings." << endl;
	}
}

void BookingSystem::adminMenu() {
	while (currentUser != nullptr) {
		currentUser->displayMenu(); // polymorphic call
		int choice = readMenuChoice(1, 6);

		switch (choice) {
		case 1:
			addMovie();
			break;
		case 2:
			addShow();
			break;
		case 3:
			viewMovies();
			break;
		case 4:
			viewShows();
			break;
		case 5:
			viewAllBookings();
			break;
		case 6:
			currentUser = nullptr;
			cout << "Logged out." << endl;
			break;
		default:
			cout << "Invalid choice." << endl;
			break;
		}
	}
}

void BookingSystem::customerMenu() {
	while (currentUser != nullptr) {
		currentUser->displayMenu(); // polymorphic call
		int choice = readMenuChoice(1, 6);

		switch (choice) {
		case 1:
			viewMovies();
			viewShows();
			break;
		case 2:
			viewSeatMap();
			break;
		case 3:
			bookSeat();
			break;
		case 4:
			cancelBooking();
			break;
		case 5:
			viewMyBookings();
			break;
		case 6:
			currentUser = nullptr;
			cout << "Logged out." << endl;
			break;
		default:
			cout << "Invalid choice." << endl;
			break;
		}
	}
}

void BookingSystem::run() {
	while (true) {
		cout << "\n1. Login" << endl;
		cout << "2. Register Customer" << endl;
		cout << "3. Exit" << endl;

		int choice = readMenuChoice(1, 3);
		if (choice == 3) {
			break;
		}
		if (choice == 2) {
			registerCustomer();
			continue;
		}
		if (choice == -1) {
			cout << "Invalid choice." << endl;
			continue;
		}

		string nameOrId, pass;
		cout << "Username or ID: ";
		getline(cin, nameOrId);
		cout << "Password: ";
		getline(cin, pass);

		int idx = findUser(nameOrId);
		if (idx == -1 || !users[idx]->checkPassword(pass)) {
			cout << "Login failed." << endl;
			continue;
		}

		currentUser = users[idx];
		if (dynamic_cast<admin*>(currentUser) != nullptr) {
			adminMenu();
		}
		else {
			customerMenu();
		}
	}
}
