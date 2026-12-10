#include "Colony.hpp"
#include "Ant.hpp"
#include <algorithm>
#include <exception>
#include <iostream>

Colony::Colony(int x, int y, double initialFood)
    : Cell(x, y, 100), foodUnits(std::max(0.0, initialFood)) {
    explored = true;
}

Colony::~Colony() = default;

bool Colony::isAccessible() const {
    return antCount < maxAnts;
}

char Colony::getSymbol() const {
    return 'C';
}

double Colony::getFoodUnits() const {
    return foodUnits;
}

void Colony::addFood(double amount) {
    if (amount > 0.0) {
        foodUnits += amount;
    }
}

bool Colony::consumeFood(double amount) {
    if (amount < 0.0 || foodUnits < amount) {
        return false;
    }
    foodUnits -= amount;
    return true;
}

void Colony::addAnt(std::unique_ptr<ant::Ant> ant) {
    try {
        this->incrementAnts();
    }
    catch (const std::exception& e) {
        std::cerr << "Error occurred while adding ant to colony: " << e.what() << std::endl;
    }
    if (ant) {
        ant->setCurrentCell(this);
        ants.push_back(std::move(ant));
    }
}

std::vector<std::unique_ptr<ant::Ant>>& Colony::getAnts() {
    return ants;
}