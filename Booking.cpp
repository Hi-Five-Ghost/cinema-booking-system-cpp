#include "booking.h"
#include <iostream>
#include <string>

using namespace std;

void Booking::setDetails(int id, int show, const string& ph) {
    bookingId = id;
    showId = show;
    phone = ph;
    seatCount = 0;
    total = 0;
}

bool Booking::addSeat(const string& seatNo) {
    if (seatCount == MAX_SEATS)
        return false;
    seatNos[seatCount] = seatNo;
    seatCount++;
    return true;
}

void Booking::calculateTotal(const Show& show) {
    total = 0;
    for (int i = 0; i < seatCount; i++)
        total += show.getSeatPrice(seatNos[i]);
}

void Booking::displayTicket() const {
    cout << "\n------ TICKET ------\n";
    cout << "Booking ID: " << bookingId << "\n";
    cout << "Show ID:    " << showId << "\n";
    cout << "Phone:      " << phone << "\n";
    cout << "Seats:      ";
    for (int i = 0; i < seatCount; i++)
        cout << seatNos[i] << " ";
    cout << "\nTotal:      " << total << "\n";
    cout << "--------------------\n";
}
