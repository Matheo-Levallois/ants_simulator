#pragma once

#include "../IAction.hpp"

class WorkerMove : public IAction {
public:
    void execute(Field& field, ant::Ant& ant) override;
};