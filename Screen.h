#pragma once
#include <vector>
#include <memory>
#include <string>
#include "seat.h"
using namespace std;

class Screen
{
private:
    string screenId = "";
    int rows = 0;
    int cols = 0;

public:
    void setScreenId(const string& id);
    void setRows(int r);
    void setCols(int c);
    string getScreenId() const;
    int getRows() const;
    int getCols() const;

    vector<unique_ptr<Seat>> createSeats(double basePrice) const;
};
