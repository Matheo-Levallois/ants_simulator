#include "../../include/Ant.hpp"

using namespace ant;

class Soldier : public ant::Ant {
    
    public:
        Soldier() {
            ant::Ant(150, 15);
        };
        
        void move() {
            // Implementation of move function for Soldier class
        };
        
        void returnToNest(){
            // Implementation of returnToNest function for Soldier class
        };

        void attack() {
            // Implementation of attack function for Soldier class
        };

};