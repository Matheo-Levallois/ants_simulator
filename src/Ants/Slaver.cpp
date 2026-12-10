#include "../../include/Ant.hpp"

class Slaver : public ant::Ant {
public:
    Slaver() : ant::Ant(100, 10) {}
    void move() override {}
    void returnToNest() override {}
};
