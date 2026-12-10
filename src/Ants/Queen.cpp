#include "../../include/Ants/queen.hpp"
#include "../../include/Ants/Scout.hpp"
#include "../../include/Ants/Soldier.hpp"
#include "../../include/Ants/Worker.hpp"

#include <cstdlib>
#include <memory>

Queen::Queen() : ant::Ant(1000, 100) {}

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
