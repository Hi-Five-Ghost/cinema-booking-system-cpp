#pragma once
using namespace std;
#include <string>
class Seat {
private:
    string seatno;
    double price;
    bool booked;

public:
    Seat(string sn): seatno(sn),booked(false){}
    string getSeatno();
    bool book();
    void release();
    bool isBooked();
    double getPrice()const;
};
