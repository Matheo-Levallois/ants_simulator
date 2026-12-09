#include "../../include/IAction.hpp"

class BabyMove : public IAction {
public:
    void execute(Field&, ant::Ant&) override {}
};