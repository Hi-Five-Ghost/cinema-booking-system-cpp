#pragma once
#ifndef BOOKING_H
#define BOOKING_H

#include <string>
#include "show.h"

const int MAX_SEATS = 10;   // most seats in one booking

class Booking {
private:
    std::string bookingId;
    std::string showId;
    std::string phone;
    std::string seatNos[MAX_SEATS];
    int seatCount;
    double total;

public:
    void setDetails(int id, int show, const std::string& ph);


    bool addSeat(const std::string& seatNo);
    void calculateTotal(const Show& show);
    void displayTicket() const;
};

#endif
