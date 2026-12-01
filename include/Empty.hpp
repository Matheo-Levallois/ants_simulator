#pragma once
#include "Cell.hpp"

class Empty : public Cell {
public:
    Empty(int x, int y);
    bool isAccessible() const override;
    char getSymbol() const override;
};