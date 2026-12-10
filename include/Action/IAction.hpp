#ifndef IACTION_HPP
#define IACTION_HPP

class Field;

namespace ant {
    class Ant;
}

class IAction {
public:
    virtual ~IAction() = default;
    virtual void execute(Field& field, ant::Ant& ant) = 0;
};

#endif