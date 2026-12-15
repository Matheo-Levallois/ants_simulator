#pragma once

#include "../Ant.hpp"

class Worker : public ant::Ant {
public:
    Worker();
    int getTurnBeforeEvolution() override;
    double dropDownFood();
    void pickUpFood(double food);
    bool hasFood() const;
    Cell* getPreviousCell() const;
    void setPreviousCell(Cell* cell);

private:
    int turnBeforeEvolution = 24*15;
    double food = 0.0;
    Cell* previousCell = nullptr;
};
