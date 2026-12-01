#include "Empty.hpp"

Empty::Empty(int x, int y) : Cell(x, y, 12) {}

bool Empty::isAccessible() const {
    return antCount < maxAnts;
}

char Empty::getSymbol() const {
    return '.';
}