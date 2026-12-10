#include "../../include/Ants/Scout.hpp"
#include "../../include/Action/BabyMove.hpp"

Scout::Scout() : ant::Ant(0, 10) {
    this->setAction(std::make_shared<BabyMove>());
}

int Scout::getTurnBeforeEvolution() {
    return this->turnBeforeEvolution;
}

void Scout::move() {}

void Scout::returnToNest() {}
