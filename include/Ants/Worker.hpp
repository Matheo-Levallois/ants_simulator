#pragma once

#include "../Ant.hpp"
#include <vector>

class Worker : public ant::Ant {
public:
    Worker();
    int getTurnBeforeEvolution() override;
    double dropDownFood();
    void pickUpFood(double food);
    bool hasFood() const;
    Cell* getPreviousCell() const;
    void setPreviousCell(Cell* cell);
    void recordMove(Cell* sourceCell, Cell* targetCell);
    void setPathToNest(std::vector<Cell*> path);
    Cell* getNextCellToNest() const;
    void popPathStep();
    void clearPath();

private:
    int turnBeforeEvolution = 24*15;
    double food = 0.0;
    Cell* previousCell = nullptr;
    std::vector<Cell*> pathToNest;
};
