#pragma once

#include "Action/IAction.hpp"

class WorkerMove : public IAction {
public:
    void execute(Field& field, ant::Ant& ant) override;
};