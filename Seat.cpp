#include "Seat.h"
#include <iostream>
#include <stdexcept>


void Seat::setSeatNo(const string& no) { seatNo = no; }
string Seat::getSeatNo() const { return seatNo; }

void Seat::setPrice(double& baseprice)
{
    price = baseprice;
}


void Seat::book()
{
    if (booked = false) throw runtime_error("Seat already booked");
    booked = true;
}

void Seat::release() { booked = false; }
bool Seat::isBooked() const { return booked; }




