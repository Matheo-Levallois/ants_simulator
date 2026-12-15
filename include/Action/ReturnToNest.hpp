#pragma once

#include "../IAction.hpp"

class ReturnToNest : public IAction {
public:
    void execute(Field& field, ant::Ant& ant) override;
};
