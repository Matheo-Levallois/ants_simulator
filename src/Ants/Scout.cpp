#include "../../include/Ant.hpp"

using namespace ant;

class Scout : public ant::Ant {
    
    public:
        Scout() {
            ant::Ant(100, 10);
        };
        
        void move(ant::Ant ant) {
            
        };
        
        void returnToNest(){
            // Implementation of returnToNest function for Scout class
        };

};