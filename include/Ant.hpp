#include "Cell.hpp"
#include "../src/enum/InternState.cpp"
#include "../src/Movement/IMove.cpp"


namespace ant {
    class Ant {
        public:
            Ant();
            Ant(int lifeTime, int TimeBeforeDeath);
            virtual void move();
            virtual void returnToNest();
            Cell* getCurrentCell();
            void setCurrentCell(Cell *cell);
            InternState getInternState();
            virtual int consomeFood();

        private: 
            Cell* memory;
            int lifeTime;
            int TimeBeforeDeath;
            Cell* nest;
            Cell *currentCell;
            InternState internState;
            IMove *moveStrategy;
    };
};