#pragma once
#include "Cell.hpp"

class Food : public Cell {
private:
    double units;

public:
    Food(int x, int y, double units);
    bool isAccessible() const override;
    char getSymbol() const override;

    double getUnits() const;
    double take(double amount);
    bool isDepleted() const;
};