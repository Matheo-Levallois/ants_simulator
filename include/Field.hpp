#pragma once

#include "Cell.hpp"
#include "Colony.hpp"
#include "Ant.hpp"
#include <memory>
#include <random>
#include <vector>

class Field {
private:
    int width;
    int height;
    std::vector<std::vector<std::unique_ptr<Cell>>> grid;
    Colony* colony;
    std::vector<Cell*> colonyCells;
    std::mt19937 randomNumber;

    bool isEmptyCell(int x, int y) const;
    std::vector<std::pair<int, int>> buildBlock(int startX, int startY, int size);

public:
    Field(int width = 211, int height = 201);

    static Field createField(int width = 211, int height = 201);

    int getWidth() const;
    int getHeight() const;
    bool inLimits(int x, int y) const;

    Cell* getCell(int x, int y) const;
    Colony* getColony() const;
    Cell* getAvailableColonyCell() const;
    bool isColonyCell(const Cell* cell) const;
    bool expandColonyIfNeeded();

    std::vector<Cell*> getNeighbors4(int x, int y) const;
    std::vector<Cell*> getNeighbors8(int x, int y) const;

    void placeObstacles();
    void placeFood();
    void updatePheromones(double evaporationRate = 0.05, double diffusionRate = 0.002);
    void display() const;
    bool hasAdjacentObstacle(int x, int y) const;
    void moveAnt(Cell* sourceCell, Cell* targetCell, ant::Ant& ant);
};