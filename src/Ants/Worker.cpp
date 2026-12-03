#include "../../include/Ant.hpp"

using namespace ant;
class Worker : public ant::Ant {
    
    public:
        Worker() {
            ant::Ant(100, 10);
        };
        
        executeAction() {
            if (this->getInternState() == InternState::MOVE) {
                this->moveStrategy->move(*this);
            } else if (this->getInternState() == InternState::ACTION) {
                this->consomeFood();
            }
        };
    private:
        int pheromoneQuantity;


};