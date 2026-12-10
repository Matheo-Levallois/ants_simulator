#pragma once

#include "../IAction.hpp"

class SoldierMove : public IAction {
public:
    void execute(Field& field, ant::Ant& ant) override;
};