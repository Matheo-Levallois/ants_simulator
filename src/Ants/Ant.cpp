#include "../../include/Ant.hpp"

namespace ant {
    ant::Ant::Ant() {
        this->lifeTime = 100;
        this->TimeBeforeDeath = 10;
        this->internState = InternState::MOVE;
    }

    ant::Ant::Ant(int lifeTime, int TimeBeforeDeath) {
        this->lifeTime = lifeTime;
        this->TimeBeforeDeath = TimeBeforeDeath;
        this->internState = InternState::MOVE;
    }

    Cell* ant::Ant::getCurrentCell() {
        return this->currentCell;
    }

    void ant::Ant::setCurrentCell(Cell *cell) {
        this->currentCell = cell;
    }

}
