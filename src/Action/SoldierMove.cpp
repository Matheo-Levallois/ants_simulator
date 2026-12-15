#include "Action/SoldierMove.hpp"
#include "Ant.hpp"
#include "Field.hpp"

#include <algorithm>
#include <iostream>


void SoldierMove::execute(Field& field, ant::Ant& ant) {
    auto neighborCell = field.getNeighbors8(ant.getCurrentCell()->getX(), ant.getCurrentCell()->getY());
    Cell* targetCell = nullptr;
    while (!targetCell || !targetCell->isAccessible() || !targetCell->isExplored()) {
        const int targetIndex = std::rand() % neighborCell.size();
        targetCell = neighborCell[targetIndex];
    }
    
    if(targetCell) {
        field.moveAnt(ant.getCurrentCell(), targetCell, ant);
    }
}