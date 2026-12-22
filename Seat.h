#pragma once
#include <string>
using namespace std;

class Seat
{
protected:
    string seatNo;
    double price;
    bool booked;

public:
    explicit Seat(const string& number) : seatNo(number), price(0.0), booked(false) {}
    void setSeatNo(const string& number);
    string getSeatNo() const;
    void setPrice(double basePrice);
    bool book();
    void release();
    bool isBooked() const;
    virtual double getPrice() const;
    virtual ~Seat() = default;
};
