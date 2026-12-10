#ifndef ANT_HPP
#define ANT_HPP

#include "Cell.hpp"
#include "./IAction.hpp"
#include <memory>


namespace ant {
    class Ant {
        public:
            Ant();
            Ant(int lifeTime, int TimeBeforeDeath);
            virtual ~Ant() = default;
            virtual void move();
            virtual void returnToNest();
            Cell* getCurrentCell();
            void setCurrentCell(Cell *cell);
            virtual int consomeFood();
            void setAction(std::shared_ptr<IAction> action);
            void executeAction(Field& field);
            virtual int getTurnBeforeEvolution();
            int getLifeTime() const;
            int getTimeBeforeDeath() const;
            void incrementLifeTime();
            
        private: 
            Cell* memory = nullptr;
            int lifeTime;
            int TimeBeforeDeath;
            Cell* nest = nullptr;
            Cell *currentCell = nullptr;
            std::shared_ptr<IAction> currentAction;
    };
};

#endif