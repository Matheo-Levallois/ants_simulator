#include "Cell.hpp"
#include <algorithm>

constexpr double MAX_PHEROMONES = 1000.0;

Cell::Cell(int x, int y, int maxAnts)
    : x(x), y(y), antCount(0), maxAnts(maxAnts), pheromones(0.0), explored(false) {}

int Cell::getX() const {
    return x;
}

int Cell::getY() const {
    return y;
}

int Cell::getAntCount() const {
    return antCount;
}

int Cell::getMaxAnts() const {
    return maxAnts;
}

double Cell::getPheromones() const {
    return pheromones;
}

bool Cell::isExplored() const {
    return explored;
}

void Cell::setExplored(bool state) {
    explored = state;
}

void Cell::addPheromones(double amount) {
    if (amount > 0.0) {
        pheromones = std::min(MAX_PHEROMONES, pheromones + amount);
    }
}

void Cell::setPheromones(double amount) {
    pheromones = std::clamp(amount, 0.0, MAX_PHEROMONES);
}

void Cell::incrementAnts() {
    if (antCount < maxAnts) {
        ++antCount;
    }
}

void Cell::decrementAnts() {
    if (antCount > 0) {
        --antCount;
    }
}