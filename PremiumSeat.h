#pragma once
#include "Seat.h"

class PremiumSeat : public Seat
{
public:
    explicit PremiumSeat(const string& seatNo) : Seat(seatNo) {}
    double getPrice() const override;
};
