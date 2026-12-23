#include "Action/ReturnToNest.hpp"
#include "Action/ScoutMove.hpp"
#include "Action/WorkerMove.hpp"
#include "Ant.hpp"
#include "Ants/Scout.hpp"
#include "Ants/Worker.hpp"
#include "Colony.hpp"
#include "Field.hpp"

#include <algorithm>
#include <iostream>
#include <queue>
#include <unordered_map>
#include <vector>

namespace {
std::vector<Cell*> findShortestPathToNest(Field& field, Cell* start) {
    std::queue<Cell*> pending;
    std::unordered_map<Cell*, Cell*> previous;
    pending.push(start);
    previous.emplace(start, nullptr);

    Cell* destination = nullptr;
    while (!pending.empty()) {
        Cell* current = pending.front();
        pending.pop();
        if (field.isColonyCell(current)) {
            destination = current;
            break;
        }

        for (Cell* neighbor : field.getNeighbors8(current->getX(), current->getY())) {
            if (!neighbor->isAccessible() || !neighbor->isExplored() ||
                previous.find(neighbor) != previous.end()) {
                continue;
            }
            previous.emplace(neighbor, current);
            pending.push(neighbor);
        }
    }

    if (!destination) {
        return {};
    }

    std::vector<Cell*> path;
    for (Cell* cell = destination; cell; cell = previous.at(cell)) {
        path.push_back(cell);
    }
    std::reverse(path.begin(), path.end());
    return path;
}

}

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

    currentCell->addPheromones(1);

    if (field.isColonyCell(currentCell)) {
        const double depositedFood = worker->dropDownFood();
        colony->addFood(depositedFood);
        worker->clearPath();
        worker->setPreviousCell(nullptr);
        std::cout << (dynamic_cast<Scout*>(worker) ? "Scout depose " : "Worker depose ")
                  << depositedFood
                  << " unite(s) de nourriture dans le nid." << std::endl;
        if (dynamic_cast<Scout*>(worker)) {
            ant.setAction(std::make_shared<ScoutMove>());
            std::cout << "Scout reprend son exploration." << std::endl;
        } else {
            ant.setAction(std::make_shared<WorkerMove>());
            std::cout << "Worker change de comportement : recherche de nourriture." << std::endl;
        }
        return;
    }

    Cell* targetCell = worker->getNextCellToNest();
    if (!targetCell || !targetCell->isAccessible()) {
        worker->clearPath();
        std::vector<Cell*> path = findShortestPathToNest(field, currentCell);
        if (path.size() < 2) {
            return;
        }
        worker->setPathToNest(std::vector<Cell*>(path.rbegin(), path.rend()));
        targetCell = worker->getNextCellToNest();
    }

    if (!targetCell || !targetCell->isAccessible()) {
        return;
    }

    field.moveAnt(currentCell, targetCell, ant);
    worker->popPathStep();
}