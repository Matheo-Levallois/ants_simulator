#include "Action/BabyMove.hpp"
#include "Ant.hpp"
#include "Field.hpp"
#include "Ants/Scout.hpp"
#include "../../include/Action/ScoutMove.hpp"
#include "../../include/Action/WorkerMove.hpp"
#include <algorithm>

void BabyMove::execute(Field& field, ant::Ant& ant) {


    auto neighborCell = field.getNeighbors8(ant.getCurrentCell()->getX(), ant.getCurrentCell()->getY());
    Cell* targetCell = nullptr; 
    for(const auto& n: neighborCell){
        if(n->isAccessible() && n->getMaxAnts() == 100){
            targetCell = n;
            break;
        }
    }
    if (targetCell) {
        field.moveAnt(ant.getCurrentCell(), targetCell, ant);
    }
    
    if (ant.getLifeTime() >= ant.getTurnBeforeEvolution()) {
        if (dynamic_cast<Scout*>(&ant) != nullptr) {
            ant.setAction(std::make_shared<ScoutMove>());

        } else {
            ant.setAction(std::make_shared<WorkerMove>());
        }
    }
}
