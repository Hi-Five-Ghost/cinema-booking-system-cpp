#ifndef MOVIE_H
#define MOVIE_H

#include <string>
using namespace std;

class Movie {
	string movieID;
	string title;
	int durationinmins;

public:
	Movie(string id = "", string t = "", int d = 0) : movieID(id), title(t), durationinmins(d) {}
	string getMovieID() const;
	string getTitle() const;
	int getDuration() const;
	void display() const;
};

#endif