#pragma once
#include "seat.h"
using namespace std;

class RegularSeat : public Seat
{
public:
	RegularSeat(const string& seatNo) : Seat(seatNo) {}
	double getPrice() const override;
};
