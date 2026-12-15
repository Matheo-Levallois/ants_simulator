#include "Action/ScoutMove.hpp"
#include "Ant.hpp"
#include "Field.hpp"
#include <iostream>

#include <algorithm>
#include <cstdlib>
#include <vector>

void ScoutMove::execute(Field& field, ant::Ant& ant) {
    const auto neighbors = field.getNeighbors8(
        ant.getCurrentCell()->getX(),
        ant.getCurrentCell()->getY()
    );
    std::vector<Cell*> availableNeighbors;
    for (Cell* neighbor : neighbors) {
        if (neighbor->isAccessible()) {
            availableNeighbors.push_back(neighbor);
        }
    }

    if (availableNeighbors.empty()) {
        return;
    }

    Cell* targetCell = availableNeighbors[std::rand() % availableNeighbors.size()];
    field.moveAnt(ant.getCurrentCell(), targetCell, ant);
    targetCell->setExplored(true);
}