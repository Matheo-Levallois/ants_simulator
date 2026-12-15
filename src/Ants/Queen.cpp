#include "Ants/queen.hpp"
#include "Ants/Scout.hpp"
#include "Ants/Soldier.hpp"
#include "Ants/Worker.hpp"
#include "Colony.hpp"

#include <cstdlib>
#include <memory>

Queen::Queen() : ant::Ant(1000, 100) {}

bool Queen::consumeFood(Colony* colony) {
    return colony && colony->consumeFood(0.01);
}

std::unique_ptr<ant::Ant> Queen::createAnt(Cell* spawnCell) {
    const int choice = std::rand() % 100;
    Ant *newAnt = nullptr;
    if (choice < 80) {
        newAnt = new Worker();
    }
    else if (choice >= 80 && choice < 95) {
        newAnt = new Soldier();
    }   
    else if(choice >= 95){
        newAnt = new Scout();
    }
    newAnt->setCurrentCell(spawnCell);
    return std::unique_ptr<ant::Ant>(newAnt);
}
