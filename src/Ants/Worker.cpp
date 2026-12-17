#include "Ants/Worker.hpp"
#include "Action/BabyMove.hpp"

#include <algorithm>
#include <utility>

Worker::Worker() : ant::Ant(0, 10) {
    this->setAction(std::make_shared<BabyMove>());
}

int Worker::getTurnBeforeEvolution() {
    return this->turnBeforeEvolution;
}

double Worker::dropDownFood() {
    double food = this->food;
    this->food = 0;
    return food;
}

void Worker::pickUpFood(double food) {
    if (!this->hasFood() && food > 0.0) {
        this->food = std::min(food, 1.0);
    }
}

bool Worker::hasFood() const {
    return this->food > 0.0;
}

Cell* Worker::getPreviousCell() const {
    return this->previousCell;
}

void Worker::setPreviousCell(Cell* cell) {
    this->previousCell = cell;
}

void Worker::recordMove(Cell* sourceCell, Cell* targetCell) {
    if (!sourceCell || !targetCell) {
        return;
    }

    if (pathToNest.empty() || pathToNest.back() != sourceCell) {
        pathToNest.clear();
        pathToNest.push_back(sourceCell);
    }

    const auto existingStep = std::find(pathToNest.begin(), pathToNest.end(), targetCell);
    if (existingStep != pathToNest.end()) {
        pathToNest.erase(existingStep + 1, pathToNest.end());
        return;
    }

    pathToNest.push_back(targetCell);
}

void Worker::setPathToNest(std::vector<Cell*> path) {
    pathToNest = std::move(path);
}

Cell* Worker::getNextCellToNest() const {
    return pathToNest.size() > 1 ? pathToNest[pathToNest.size() - 2] : nullptr;
}

void Worker::popPathStep() {
    if (pathToNest.size() > 1) {
        pathToNest.pop_back();
    }
}

void Worker::clearPath() {
    pathToNest.clear();
}
