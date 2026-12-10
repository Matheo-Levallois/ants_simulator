#pragma once

#include "../Ant.hpp"

class Worker : public ant::Ant {
public:
    Worker();
    int getTurnBeforeEvolution() override;
private:
    int turnBeforeEvolution = 24*15;
};
