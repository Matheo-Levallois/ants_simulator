#include "Action/WorkerMove.hpp"
#include "Action/ReturnToNest.hpp"
#include "Ant.hpp"
#include "Ants/Worker.hpp"
#include "Field.hpp"
#include "Food.hpp"

#include <iostream>
#include <limits>
#include <random>
#include <vector>

void WorkerMove::execute(Field& field, ant::Ant& ant) {
    auto* worker = dynamic_cast<Worker*>(&ant);
    Cell* currentCell = ant.getCurrentCell();
    if (!worker || !currentCell) {
        return;
    }

    const auto neighborCells = field.getNeighbors8(currentCell->getX(), currentCell->getY());
    const Cell* previousCell = worker->getPreviousCell();
    std::vector<Cell*> candidateCells;

    for (Cell* neighbor : neighborCells) {
        if (neighbor->isAccessible() && neighbor->isExplored() && neighbor != previousCell) {
            candidateCells.push_back(neighbor);
        }
    }

    if (candidateCells.empty()) {
        for (Cell* neighbor : neighborCells) {
            if (neighbor->isAccessible() && !neighbor->isExplored()) {
                candidateCells.push_back(neighbor);
            }
        }
    }

    if (candidateCells.empty()) {
        for (Cell* neighbor : neighborCells) {
            if (neighbor->isAccessible()) {
                candidateCells.push_back(neighbor);
            }
        }
    }

    if (!candidateCells.empty()) {
        std::vector<Cell*> strongestPheromoneCells;
        double strongestPheromone = std::numeric_limits<double>::lowest();
        for (Cell* neighbor : candidateCells) {
            if (neighbor->getPheromones() > strongestPheromone) {
                strongestPheromone = neighbor->getPheromones();
                strongestPheromoneCells.clear();
            }
            if (neighbor->getPheromones() == strongestPheromone) {
                strongestPheromoneCells.push_back(neighbor);
            }
        }

        static std::mt19937 randomEngine(std::random_device{}());
        std::uniform_int_distribution<std::size_t> chooseCell(0, strongestPheromoneCells.size() - 1);
        Cell* targetCell = strongestPheromoneCells[chooseCell(randomEngine)];
        worker->setPreviousCell(currentCell);
        if(targetCell) {
            field.moveAnt(currentCell, targetCell, ant);
        }
        targetCell->setExplored(true);
    }

    currentCell = ant.getCurrentCell();
    if (worker->hasFood()) {
        ant.setAction(std::make_shared<ReturnToNest>());
        std::cout << "Worker change de comportement : retour au nid." << std::endl;
        return;
    }

    if (auto* food = dynamic_cast<Food*>(currentCell); food && !food->isDepleted()) {
        worker->pickUpFood(food->take(1.0));
        if (worker->hasFood()) {
            ant.setAction(std::make_shared<ReturnToNest>());
            std::cout << "Worker a ramasse 1 unite de nourriture et retourne au nid." << std::endl;
        }
    }
}