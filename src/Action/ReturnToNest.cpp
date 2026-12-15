#include "Action/ReturnToNest.hpp"
#include "Action/WorkerMove.hpp"
#include "Ant.hpp"
#include "Ants/Worker.hpp"
#include "Colony.hpp"
#include "Field.hpp"

#include <iostream>
#include <queue>
#include <unordered_map>

void ReturnToNest::execute(Field& field, ant::Ant& ant) {
    auto* worker = dynamic_cast<Worker*>(&ant);
    if (!worker) {
        return;
    }

    Cell* currentCell = ant.getCurrentCell();
    Colony* colony = field.getColony();
    if (!currentCell || !colony) {
        return;
    }

    if (field.isColonyCell(currentCell)) {
        const double depositedFood = worker->dropDownFood();
        colony->addFood(depositedFood);
        std::cout << "Worker depose " << depositedFood
                  << " unite(s) de nourriture dans le nid." << std::endl;
        ant.setAction(std::make_shared<WorkerMove>());
        std::cout << "Worker change de comportement : recherche de nourriture." << std::endl;
        return;
    }

    currentCell->addPheromones(0.5);

    std::queue<Cell*> cellsToVisit;
    std::unordered_map<Cell*, Cell*> previous;
    cellsToVisit.push(currentCell);
    previous.emplace(currentCell, nullptr);

    Cell* destination = nullptr;
    while (!cellsToVisit.empty() && !destination) {
        Cell* cell = cellsToVisit.front();
        cellsToVisit.pop();

        if (field.isColonyCell(cell)) {
            destination = cell;
            break;
        }

        for (Cell* neighbor : field.getNeighbors8(cell->getX(), cell->getY())) {
            if (!neighbor->isAccessible() || !neighbor->isExplored() ||
                previous.find(neighbor) != previous.end()) {
                continue;
            }
            previous.emplace(neighbor, cell);
            cellsToVisit.push(neighbor);
        }
    }

    if (!destination) {
        return;
    }

    Cell* targetCell = destination;
    while (previous.at(targetCell) != currentCell) {
        targetCell = previous.at(targetCell);
    }
    field.moveAnt(currentCell, targetCell, ant);
}