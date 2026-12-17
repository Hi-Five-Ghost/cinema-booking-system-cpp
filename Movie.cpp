#include "Movie.h"
#include <iostream>
using namespace std;

string Movie::getMovieID() const {
    return movieID;
}

string Movie::getTitle() const {
    return title;
}

int Movie::getDuration() const {
    return durationinmins;
}

void Movie::display() const {
	cout << "Movie Details: " << endl;
	cout << "Movie ID: " << movieID << endl;
	cout << "Movie Title: " << title << endl;
	cout << "Movie Duration: " << durationinmins << " mins" << endl;
}
