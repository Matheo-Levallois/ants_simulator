#include "Ants/Scout.hpp"
#include "Action/BabyMove.hpp"

Scout::Scout() : Worker() {
    this->setAction(std::make_shared<BabyMove>());
}

int Scout::getTurnBeforeEvolution() {
    return this->turnBeforeEvolution;
}

void Scout::move() {}

void Scout::returnToNest() {}
