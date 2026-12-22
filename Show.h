#ifndef SHOW_H
#define SHOW_H

#include <string>
#include "seat.h"
using namespace std;

class Show {
private:
    int showId;
    int movieId;
    int screenId;
    string date;       // "YYYY-MM-DD"
    string startTime;  // "HH:MM", 24-hour
    int rows;
    int cols;
    Seat** seats;           // array of rows*cols Seat pointers

    int findSeat(const string& seatNo) const;  // index, or -1
    static int toMinutes(const string& time);

public:
    // Takes ownership of the array made by Screen::createSeats()
    Show(int showId, int movieId, int screenId,
        const string& date, const string& startTime,
        Seat** seats, int rows, int cols);
    ~Show();

    // No copying, or two Shows would delete the same seats
    Show(const Show&) = delete;
    Show& operator=(const Show&) = delete;

    void displaySeatMap() const;
    bool bookSeat(const string& seatNo);
    bool releaseSeat(const string& seatNo);
    bool overlaps(const Show& other, int myDuration, int otherDuration) const;

    double getSeatPrice(const string& seatNo) const;  // for Booking
    int getShowId() const { return showId; }
    int getMovieId() const { return movieId; }
};

#endif
