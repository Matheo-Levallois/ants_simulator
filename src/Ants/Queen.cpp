#include "../../include/Ant.hpp"

using namespace ant;

class Queen : public ant::Ant {
    
    public:
        Queen() {
            ant::Ant(200, 20);
        };
        
        Ant createAnt() {
            return Ant(100, 10);
        }
};