#include "../../include/Ants/Soldier.hpp"
#include "../../include/Action/SoldierMove.hpp"

Soldier::Soldier() : ant::Ant(150, 15) {
    this->setAction(std::make_shared<SoldierMove>());
}

int Soldier::getTurnBeforeEvolution() {
    return 0;
}

void Soldier::move() {}

void Soldier::returnToNest() {}

void Soldier::attack() {}
