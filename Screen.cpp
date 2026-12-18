#include "Screen.h"
#include "RegularSeat.h"
#include "PremiumSeat.h"
#include <stdexcept>

void Screen::setScreenId(const string& id)
{
    screenId = id;
}

void Screen::setRows(int r)
{
    if (r <= 0 || r > 26) throw invalid_argument("Rows must be 1 to 26");
    rows = r;
}

void Screen::setCols(int c)
{
    if (c <= 0) throw invalid_argument("Columns must be positive");
    cols = c;
}

string Screen::getScreenId() const { return screenId; }
int Screen::getRows() const { return rows; }
int Screen::getCols() const { return cols; }

vector<unique_ptr<Seat>> Screen::createSeats(double basePrice) const
{
    vector<unique_ptr<Seat>> seats;

    for (int r = 0; r < rows; r++)
    {
        for (int c = 0; c < cols; c++)
        {
            unique_ptr<Seat> s;

            if (rows > 2 && r >= rows - 2)
                s = make_unique<Premium>();
            else
                s = make_unique<Regular>();

            s->setSeatNo(char('A' + r) + to_string(c + 1));
            s->setPrice(basePrice);
            seats.push_back(move(s));
        }
    }
    return seats;
}
