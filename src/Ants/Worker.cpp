#include "../../include/Ants/Worker.hpp"
#include "../../include/Action/BabyMove.hpp"
#include <algorithm>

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
