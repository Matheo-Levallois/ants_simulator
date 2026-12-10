#include "../../include/Ants/Worker.hpp"
#include "../../include/Action/BabyMove.hpp"

Worker::Worker() : ant::Ant(0, 10) {
    this->setAction(std::make_shared<BabyMove>());
}

int Worker::getTurnBeforeEvolution() {
    return this->turnBeforeEvolution;
}
