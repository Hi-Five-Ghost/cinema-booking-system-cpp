#pragma once
#include <string>
#include "Seat.h"
using namespace std;

class Screen
{
private:
    string screenId = "S1";
    int rows = 5;
    int cols = 8;

public:
    void setScreenId(const string& id);
    void setRows(int rowCount);
    void setCols(int columnCount);
    string getScreenId() const;
    int getRows() const;
    int getCols() const;
    void createSeats(Seat* seats[]) const;
    int getTotalSeats() const;
};
