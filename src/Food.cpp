#include "Food.hpp"
#include <algorithm>

Food::Food(int x, int y, double units)
    : Cell(x, y, 12), units(std::max(0.0, units)) {}

bool Food::isAccessible() const {
    return antCount < maxAnts;
}

char Food::getSymbol() const {
    return isDepleted() ? '.' : 'F';
}

double Food::getUnits() const {
    return units;
}

double Food::take(double amount) {
    if (amount <= 0.0 || isDepleted()) {
        return 0.0;
    }
    double taken = std::min(units, amount);
    units -= taken;
    return taken;
}

bool Food::isDepleted() const {
    return units <= 0.0;
}