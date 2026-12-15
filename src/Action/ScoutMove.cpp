#include "Action/ScoutMove.hpp"
#include "Ant.hpp"
#include "Field.hpp"
#include <iostream>

#include <algorithm>
#include <cstdlib>

void ScoutMove::execute(Field& field, ant::Ant& ant) {
    auto neighborCell = field.getNeighbors8(ant.getCurrentCell()->getX(), ant.getCurrentCell()->getY());
    Cell* targetCell = nullptr; 

    while(!targetCell || !targetCell->isAccessible() || targetCell->getAntCount() >= targetCell->getMaxAnts()) {
        const int rand = std::rand() % neighborCell.size();
        targetCell = neighborCell[rand];
    }
    
    if(targetCell) {
        field.moveAnt(ant.getCurrentCell(), targetCell, ant);
        targetCell->setExplored(true);
    }
    
}