#include "Seat.h"

void Seat::setSeatNo(const string& number) { seatNo = number; }
string Seat::getSeatNo() const { return seatNo; }

void Seat::setPrice(double basePrice)
{
    price = basePrice;
}

bool Seat::book()
{
    if (booked) {
        return false;
    }
    booked = true;
    return true;
}

void Seat::release() { booked = false; }
bool Seat::isBooked() const { return booked; }
double Seat::getPrice() const { return price; }




