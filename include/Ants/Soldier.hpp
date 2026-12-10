#pragma once

#include "../Ant.hpp"

class Soldier : public ant::Ant {
public:
    Soldier();
    void move() override;
    void returnToNest() override;
    void attack();
    int getTurnBeforeEvolution() override;
};
