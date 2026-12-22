#include "show.h"
#include <iostream>
#include <cstdlib>

using namespace std;

Show::Show(int showId, int movieId, int screenId,
    const string& date, const string& startTime,
    Seat** seats, int rows, int cols)
    : showId(showId), movieId(movieId), screenId(screenId),
    date(date), startTime(startTime),
    rows(rows), cols(cols), seats(seats) {
}

Show::~Show() {
    for (int i = 0; i < rows * cols; i++)
        delete seats[i];   // needs Seat's virtual destructor
    delete[] seats;
}

// Turns "B3" into its position in the array
int Show::findSeat(const string& seatNo) const {
    if (seatNo.length() < 2)
        return -1;
    int r = seatNo[0] - 'A';
    int c = atoi(seatNo.substr(1).c_str()) - 1;
    if (r < 0 || r >= rows || c < 0 || c >= cols)
        return -1;
    return r * cols + c;
}

void Show::displaySeatMap() const {
    for (int i = 0; i < rows * cols; i++) {
        if (i % cols == 0)
            cout << "\n" << char('A' + i / cols) << "  ";
        if (seats[i]->isBooked())
            cout << "X ";
        else
            cout << i % cols + 1 << " ";
    }
    cout << "\nX = booked\n";
}

bool Show::bookSeat(const string& seatNo) {
    int i = findSeat(seatNo);
    if (i == -1 || seats[i]->isBooked())
        return false;
    seats[i]->book();
    return true;
}

bool Show::releaseSeat(const string& seatNo) {
    int i = findSeat(seatNo);
    if (i == -1 || !seats[i]->isBooked())
        return false;
    seats[i]->release();
    return true;
}

double Show::getSeatPrice(const string& seatNo) const {
    int i = findSeat(seatNo);
    return i == -1 ? 0 : seats[i]->getPrice();
}

int Show::toMinutes(const string& time) {
    return stoi(time.substr(0, 2)) * 60 + stoi(time.substr(3, 2));
}

// Durations are in minutes (get them from your Movie objects)
bool Show::overlaps(const Show& other, int myDuration, int otherDuration) const {
    if (screenId != other.screenId || date != other.date)
        return false;
    int start = toMinutes(startTime);
    int otherStart = toMinutes(other.startTime);
    return start < otherStart + otherDuration && otherStart < start + myDuration;
}
