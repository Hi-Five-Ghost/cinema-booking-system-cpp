#include "Movie.h"
#include <iostream>
using namespace std;

string Movie::getId() const {
    return id;
}

string Movie::getTitle() const {
    return title;
}

int Movie::getDurationMins() const {
    return durationMins;
}

void Movie::display() const {
	cout << "Movie Details: " << endl;
	cout << "Movie ID: " << movieID << endl;
	cout << "Movie Title: " << title << endl;
	cout << "Movie Duration: " << durationinmins << " mins" << endl;
}