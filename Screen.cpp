#include "Screen.h"
#include <iostream>
#include "RegularSeat.h"
#include "PremiumSeat.h"

void Screen::setScreenId()
{
    cout << "Enter screenId: ";
    getline(cin, screenId);
    cin.ignore();
}

void Screen::setRows()
{
    cout << "Enter number of rows: ";
    cin >> rows;
}

void Screen::setCols()
{
    cout << "Enter no of columns: ";
    cin >> cols;
}

string Screen::getScreenId() const { return screenId; }
int Screen::getRows() const { return rows; }
int Screen::getCols() const { return cols; }

void Screen:: createSeats(Seat* seats[])  {
    for (int i = 0; i < rows * cols; i++) {
        int r = i / cols;
        int c = i % cols;
        string seatNo = string(1, 'A' + r) + to_string(c + 1);

        if (r < 2)      // first row is premium
            seats[i] = new PremiumSeat(seatNo);
        else
            seats[i] = new RegularSeat(seatNo);
    }
}

int Screen::getTotalSeats()const {
    return rows * cols;
}
