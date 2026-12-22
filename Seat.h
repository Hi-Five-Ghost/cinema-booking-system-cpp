#pragma once
#include <string>
using namespace std;

class Seat
{
protected:
    string seatNo;
    double price ;
    bool booked;

public:
    Seat(const string& seatNo) : seatNo(seatNo), booked(false) {}
    void setSeatNo(const string& no);
    string getSeatNo() const;
    void setPrice(double& baseprice);
    void book();
    void release();
    bool isBooked() const;
    virtual double getPrice() const = 0;
    virtual ~Seat() = default;
};
