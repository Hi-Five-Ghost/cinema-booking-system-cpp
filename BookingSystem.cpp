#include "BookingSystem.h"
#include <iostream>
#include <fstream>
using namespace std;

BookingSystem::BookingSystem() {
	movieCount = 0;
	userCount = 0;
	currentUser = nullptr;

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

void BookingSystem::adminMenu() {
	while (currentUser != nullptr) {
		currentUser->displayMenu(); // polymorphic call
		int choice = readMenuChoice(1, 6);

		switch (choice) {
		case 1:
			addMovie();
			break;
		case 2:
			cout << "Add Show -> hook Hasnain's Show class here." << endl;
			break;
		case 3:
			viewMovies();
			break;
		case 4:
			cout << "View Shows -> hook Hasnain's Show array here." << endl;
			break;
		case 5:
			cout << "View Bookings -> hook Hasnain's Booking array here." << endl;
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
			break;
		case 2:
			cout << "Seat Map -> hook Hasnain's Screen/Seat here." << endl;
			break;
		case 3:
			cout << "Book Seat -> hook Hasnain's Booking here." << endl;
			break;
		case 4:
			cout << "Cancel Booking -> hook Hasnain's Booking here." << endl;
			break;
		case 5:
			currentUser->displayInfo();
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
