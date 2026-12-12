#include <iostream>
#include "seat.h"
using namespace std;

bool Seat::book()
{
	if (booked)
		return false;
	booked = true;
	return true;
}

void Seat::release() {
	booked = false;
}

bool Seat::isBooked()  {
	return booked;
}

string Seat::getSeatno()  {
	return seatno;
}

double Seat::getPrice()  {
	return price; 
}


