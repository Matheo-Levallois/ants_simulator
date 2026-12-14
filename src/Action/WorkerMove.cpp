#include "Action/WorkerMove.hpp"
#include "Ant.hpp"
#include "Field.hpp"

#include <algorithm>
#include <iostream>


void WorkerMove::execute(Field& field, ant::Ant& ant) {
    auto neighborCell = field.getNeighbors8(ant.getCurrentCell()->getX(), ant.getCurrentCell()->getY());
    std::sort(neighborCell.begin(), neighborCell.end(), [](Cell* a, Cell* b) {
        return a->getPheromones() < b->getPheromones();
    });
    Cell* targetCell = nullptr; 
    for(const auto& n: neighborCell){
        if(n->isAccessible() && n->isExplored()){
            targetCell = n;
            break;
        }
    }
    if (targetCell) {
        field.moveAnt(ant.getCurrentCell(), targetCell, ant);
    }
}