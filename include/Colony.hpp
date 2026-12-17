#pragma once

#include "Cell.hpp"
#include <memory>
#include <vector>

namespace ant {
    class Ant;
}

class Colony : public Cell {
private:
    double foodUnits;
    std::vector<std::unique_ptr<ant::Ant>> ants;

public:
    Colony(int x, int y, double initialFood = 20.0);
    ~Colony() override;

    bool isAccessible() const override;
    char getSymbol() const override;

    double getFoodUnits() const;
    void addFood(double amount);
    bool consumeFood(double amount);

    bool addAnt(std::unique_ptr<ant::Ant> ant);
    std::vector<std::unique_ptr<ant::Ant>>& getAnts();
};