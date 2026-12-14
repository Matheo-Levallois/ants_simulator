#include "../Ant.hpp"
#include <memory>

class Queen : public ant::Ant {
    
public:
    Queen();
    std::unique_ptr<ant::Ant> createAnt(Cell* spawnCell);
    bool consumeFood(Colony* colony) override;
};