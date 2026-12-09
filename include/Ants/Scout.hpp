#pragma once

#include "../Ant.hpp"

class Scout : public ant::Ant {
public:
    Scout();
    void move() override;
    void returnToNest() override;
};
