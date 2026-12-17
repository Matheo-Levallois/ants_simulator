#ifndef ANT_HPP
#define ANT_HPP

#include "Cell.hpp"
#include "Action/IAction.hpp"
#include <memory>

class Colony;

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
            virtual bool consumeFood(Colony* colony);
            void setAction(std::shared_ptr<IAction> action);
            void executeAction(Field& field);
            int getLifeTime() const;
            int getTimeBeforeDeath() const;
            void incrementLifeTime();
            virtual int getTurnBeforeEvolution();
            void setTimeBeforeDeath(int time);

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