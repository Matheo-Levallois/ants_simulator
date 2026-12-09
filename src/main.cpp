#include <iostream>
#include <memory>
#include <utility>

#include "Action/ScoutMove.hpp"
#include "Ants/queen.hpp"
#include "Ants/Scout.hpp"
#include "Field.hpp"


int main() {
    Field terrain = Field::createField(211, 201);

    Queen queen = Queen();
    auto nouvelleFourmi = queen.createAnt();
    terrain.getColony()->addAnt(std::move(nouvelleFourmi));
    std::cout << "Fourmi créée---------------------------------\n";
    Scout scout = Scout();
    scout.setCurrentCell(terrain.getColony());
    terrain.getColony()->addAnt(std::make_unique<Scout>(scout));
    scout.setAction(std::make_shared<ScoutMove>());
    scout.executeAction(terrain);

    return 0;
}