#pragma once

#include "../Colony.hpp"
#include "../Food.hpp"
#include "../Ant.hpp"

class Slaver : public ant::Ant {
public:
    Slaver() : ant::Ant(0, 10) {}

    bool consumeFood(Colony* colony) override {
        constexpr double dailyRation = 0.001;
        Cell* currentCell = getCurrentCell();

        if (auto* food = dynamic_cast<Food*>(currentCell)) {
            if (food->getUnits() >= dailyRation) {
                food->take(dailyRation);
                daysWithoutFood = 0;
                return true;
            }
        } else if (currentCell == colony && colony && colony->consumeFood(dailyRation)) {
            daysWithoutFood = 0;
            return true;
        }

        return ++daysWithoutFood <= 10;
    }

private:
    int daysWithoutFood = 0;
};
