#include "../../include/Ant.hpp"
#include <stdexcept>

namespace ant {
    ant::Ant::Ant() : Ant(100, 10) {}

    ant::Ant::Ant(int lifeTime, int TimeBeforeDeath)
        : lifeTime(lifeTime), TimeBeforeDeath(TimeBeforeDeath) {}

    void ant::Ant::move() {}

    void ant::Ant::returnToNest() {}

    Cell* ant::Ant::getCurrentCell() {
        return this->currentCell;
    }

    void ant::Ant::setCurrentCell(Cell *cell) {
        this->currentCell = cell;
    }

    int ant::Ant::consomeFood() {
        return 0;
    }

    void ant::Ant::setAction(std::shared_ptr<IAction> action) {
        if (!action) {
            throw std::invalid_argument("Ant action cannot be null");
        }
        this->currentAction = std::move(action);
    }

    void ant::Ant::executeAction(Field& field) {
        const auto action = this->currentAction;
        if (!action) {
            throw std::logic_error("Ant has no current action");
        }
        action->execute(field, *this);
    }

}
