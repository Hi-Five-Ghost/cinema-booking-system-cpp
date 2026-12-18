#pragma once
#include "seat.h"                                                   

class Premium : public Seat
{
public:
    double getPrice() const override;
};
