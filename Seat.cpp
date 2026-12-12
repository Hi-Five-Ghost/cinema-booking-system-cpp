#include <iostream>
#include "seat.h"
using namespace std;
//This function set seats for booking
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


