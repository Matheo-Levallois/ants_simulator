#include "../../include/Ants/queen.hpp"
#include "../../include/Ants/Scout.hpp"
#include "../../include/Ants/Soldier.hpp"
#include "../../include/Ants/Worker.hpp"

#include <cstdlib>
#include <memory>

Queen::Queen() : ant::Ant(1000, 100) {}

std::unique_ptr<ant::Ant> Queen::createAnt() {
    const int choice = std::rand() % 100;
    return std::make_unique<Scout>();
    if (choice < 80) {
        return std::make_unique<Worker>();
    }
    if (choice < 95) {
        return std::make_unique<Soldier>();
    }
    
}
