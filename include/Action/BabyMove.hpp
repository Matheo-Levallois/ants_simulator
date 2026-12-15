#pragma once

#include "Action/IAction.hpp"

class BabyMove : public IAction {
public:
    void execute(Field& field, ant::Ant& ant) override;
};