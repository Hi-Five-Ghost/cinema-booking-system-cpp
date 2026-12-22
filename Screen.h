#pragma once
#include <vector>
#include <memory>
#include <string>
#include "seat.h"
using namespace std;

class Screen
{
private:
    string screenId ;
    int rows ;
    int cols ;

public:
    void setScreenId();
    void setRows();
    void setCols();
    string getScreenId() const;
    int getRows() const;
    int getCols() const;
    void createSeats(Seat* seats[]) ;
    int getTotalSeats() const;
};
