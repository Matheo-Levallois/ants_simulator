#include "../../include/Ant.hpp"
#include <random>
#include "./Worker.cpp"
#include "./Soldier.cpp"
#include "./Scout.cpp"

using namespace ant;

class Queen : public ant::Ant {
    
    public:
        Queen(): Ant(1000, 100) {
        };
        
        Ant createAnt() {

            int X = rand() % 100;
            switch (X) {
                case 0 ... 79:
                    return Worker();
                case 80 ... 94:
                    return Soldier();
                case 95 ... 99:
                    return Scout();
            }
        }
};