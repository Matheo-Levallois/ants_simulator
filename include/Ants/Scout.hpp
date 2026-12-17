#pragma once

#include "Worker.hpp"

class Scout : public Worker {
public:
    Scout();
    void move() override;
    void returnToNest() override;
    int getTurnBeforeEvolution() override;
    
private:
    int turnBeforeEvolution = 24*2;
};
