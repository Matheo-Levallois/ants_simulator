#include "../../include/Ant.hpp"

using namespace ant;
class Worker : public ant::Ant {
    
    public:
        Worker() {
            ant::Ant(100, 10);
        };
        void move() {
            // Implementation of move function for Worker class
        };
        void returnToNest(){
            // Implementation of returnToNest function for Worker class
        };
        void realesePheromone() {
            // Implementation of realesePheromone function for Worker class
        };
    private:
        int pheromoneQuantity;


};