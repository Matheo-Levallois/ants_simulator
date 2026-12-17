#include "Action/ScoutMove.hpp"
#include "Action/ReturnToNest.hpp"
#include "Ant.hpp"
#include "Ants/Scout.hpp"
#include "Food.hpp"
#include "Field.hpp"
#include <cstdlib>
#include <vector>

void ScoutMove::execute(Field& field, ant::Ant& ant) {
    auto* scout = dynamic_cast<Scout*>(&ant);
    Cell* currentCell = ant.getCurrentCell();
    if (!scout || !currentCell) {
        return;
    }

    const auto neighbors = field.getNeighbors8(currentCell->getX(), currentCell->getY());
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
    scout->recordMove(currentCell, targetCell);
    field.moveAnt(currentCell, targetCell, ant);
    targetCell->setExplored(true);

    if (auto* food = dynamic_cast<Food*>(targetCell); food && !food->isDepleted()) {
        scout->pickUpFood(food->take(1.0));
        if (scout->hasFood()) {
            ant.setAction(std::make_shared<ReturnToNest>());
        }
    }
}