#include "Movie.h"
#include <iostream>
using namespace std;

string movie::getMovieID() const {
    return movieID;
}

string movie::getTitle() const {
    return title;
}

int movie::getDuration() const {
    return durationinmins;
}

void movie::display() const {
	cout << "Movie Details: " << endl;
	cout << "Movie ID: " << movieID << endl;
	cout << "Movie Title: " << title << endl;
	cout << "Movie Duration: " << durationinmins << " mins" << endl;
}
