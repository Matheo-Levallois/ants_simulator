#include "Obstacle.hpp"

Obstacle::Obstacle(int x, int y) : Cell(x, y, 0) {}

bool Obstacle::isAccessible() const {
    return false;
}

char Obstacle::getSymbol() const {
    return '#';
} 