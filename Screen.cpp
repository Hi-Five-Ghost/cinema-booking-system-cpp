#include "Screen.h"
#include "RegularSeat.h"
#include "PremiumSeat.h"
#include <stdexcept>

void Screen::setScreenId(const string& id)
{
    screenId = id;
}

void Screen::setRows(int rowCount)
{
    if (rowCount <= 0 || rowCount > 26) {
        throw invalid_argument("Rows must be between 1 and 26.");
    }
    rows = rowCount;
}

void Screen::setCols(int columnCount)
{
    if (columnCount <= 0) {
        throw invalid_argument("Columns must be positive.");
    }
    cols = columnCount;
}

string Screen::getScreenId() const { return screenId; }
int Screen::getRows() const { return rows; }
int Screen::getCols() const { return cols; }

void Screen::createSeats(Seat* seats[]) const {
    for (int i = 0; i < rows * cols; i++) {
        const int row = i / cols;
        const string seatNo = string(1, 'A' + row) + to_string(i % cols + 1);
        const double basePrice = 10.0;

        if (row < 2) {
            seats[i] = new PremiumSeat(seatNo);
        }
        else {
            seats[i] = new RegularSeat(seatNo);
        }
        seats[i]->setPrice(basePrice);
    }
}

int Screen::getTotalSeats()const {
    return rows * cols;
}
