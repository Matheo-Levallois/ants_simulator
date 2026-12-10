#pragma once

#include "../IAction.hpp"

class ScoutMove : public IAction {
public:
    void execute(Field& field, ant::Ant& ant) override;
};
