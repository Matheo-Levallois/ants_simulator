#pragma once

#include "Cell.hpp"

class Obstacle : public Cell {
public:
    Obstacle(int x, int y);
    bool isAccessible() const override;
    char getSymbol() const override;
};