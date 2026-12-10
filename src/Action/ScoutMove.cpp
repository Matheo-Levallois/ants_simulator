#include "Action/ScoutMove.hpp"
#include "Ant.hpp"
#include "Field.hpp"

#include <algorithm>

void ScoutMove::execute(Field& field, ant::Ant& ant) {
    auto neighborCell = field.getNeighbors8(ant.getCurrentCell()->getX(), ant.getCurrentCell()->getY());
    std::sort(neighborCell.begin(), neighborCell.end(), [](Cell* a, Cell* b) {
        return a->getPheromones() < b->getPheromones();
    });
    Cell* targetCell = nullptr; 
    for(const auto& n: neighborCell){
        if(n->isAccessible()){
            targetCell = n;
            break;
        }
    }
    field.moveAnt(ant.getCurrentCell(), targetCell, ant);
    targetCell->setExplored(true);
}