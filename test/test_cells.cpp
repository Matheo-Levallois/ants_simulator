#include "Cell.hpp"
#include "Empty.hpp"
#include "Obstacle.hpp"
#include "Food.hpp"
#include "Colony.hpp"
#include "Ant.hpp"
#include "Ants/Worker.hpp"
#include "Action/ReturnToNest.hpp"
#include "Action/ScoutMove.hpp"
#include "Action/SoldierMove.hpp"
#include "Action/WorkerMove.hpp"
#include "Field.hpp"

#include <cassert>
#include <cmath>
#include <iostream>
#include <memory>
#include <vector>

static bool approxEqual(double a, double b, double eps = 1e-6) {
    return std::fabs(a - b) < eps;
}

void testEmpty() {
    Empty cell(3, 5);

    assert(cell.getX() == 3);
    assert(cell.getY() == 5);
    assert(cell.getAntCount() == 0);
    assert(cell.getMaxAnts() == 12);
    assert(cell.isAccessible() == true);
    assert(cell.isExplored() == false);
    assert(cell.getSymbol() == '.');
    assert(approxEqual(cell.getPheromones(), 0.0));

    // Exploration
    cell.setExplored(true);
    assert(cell.isExplored() == true);

    // Pheromones (saturation at 1000.0, clamping at 0.0)
    cell.addPheromones(400.0);
    assert(approxEqual(cell.getPheromones(), 400.0));
    cell.addPheromones(-50.0); // ignored
    assert(approxEqual(cell.getPheromones(), 400.0));
    cell.addPheromones(800.0); // saturates at 1000.0
    assert(approxEqual(cell.getPheromones(), 1000.0));
    cell.setPheromones(-10.0); // clamped to 0.0
    assert(approxEqual(cell.getPheromones(), 0.0));
    cell.setPheromones(2000.0); // clamped to 1000.0
    assert(approxEqual(cell.getPheromones(), 1000.0));

    // Ant capacity (max 12)
    for (int i = 0; i < 12; ++i) {
        assert(cell.isAccessible() == true);
        cell.incrementAnts();
    }
    assert(cell.getAntCount() == 12);
    assert(cell.isAccessible() == false);

    // Increment beyond max should not exceed 12
    cell.incrementAnts();
    assert(cell.getAntCount() == 12);

    // Decrement
    cell.decrementAnts();
    assert(cell.getAntCount() == 11);
    assert(cell.isAccessible() == true);

    // Decrement below 0 should stay at 0
    for (int i = 0; i < 20; ++i) {
        cell.decrementAnts();
    }
    assert(cell.getAntCount() == 0);
}

void testObstacle() {
    Obstacle obs(1, 2);

    assert(obs.getX() == 1);
    assert(obs.getY() == 2);
    assert(obs.getMaxAnts() == 0);
    assert(obs.isAccessible() == false);
    assert(obs.getSymbol() == '#');

    obs.incrementAnts();
    assert(obs.getAntCount() == 0);
    assert(obs.isAccessible() == false);
}

void testFood() {
    Food food(10, 20, 10.0);

    assert(food.getX() == 10);
    assert(food.getY() == 20);
    assert(food.getMaxAnts() == 12);
    assert(food.isAccessible() == true);
    assert(approxEqual(food.getUnits(), 10.0));
    assert(food.isDepleted() == false);
    assert(food.getSymbol() == 'F');

    // Take normal amount
    double taken = food.take(1.0);
    assert(approxEqual(taken, 1.0));
    assert(approxEqual(food.getUnits(), 9.0));

    // Take negative amount
    assert(approxEqual(food.take(-5.0), 0.0));
    assert(approxEqual(food.getUnits(), 9.0));

    // Take more than remaining
    taken = food.take(20.0);
    assert(approxEqual(taken, 9.0));
    assert(approxEqual(food.getUnits(), 0.0));
    assert(food.isDepleted() == true);
    assert(food.getSymbol() == '.');

    // Take when already depleted
    assert(approxEqual(food.take(1.0), 0.0));

    // Negative initial food should clamp to 0
    Food invalidFood(0, 0, -5.0);
    assert(approxEqual(invalidFood.getUnits(), 0.0));
    assert(invalidFood.isDepleted() == true);
}

void testColony() {
    Colony colony(105, 100); // default initialFood = 2.0

    assert(colony.getX() == 105);
    assert(colony.getY() == 100);
    assert(colony.getMaxAnts() == 100);
    assert(colony.isExplored() == true);
    assert(colony.isAccessible() == true);
    assert(colony.getSymbol() == 'C');
    assert(approxEqual(colony.getFoodUnits(), 2.0));

    // Add food
    colony.addFood(3.5);
    assert(approxEqual(colony.getFoodUnits(), 5.5));
    colony.addFood(-2.0); // ignored
    assert(approxEqual(colony.getFoodUnits(), 5.5));

    // Consume food
    assert(colony.consumeFood(1.5) == true);
    assert(approxEqual(colony.getFoodUnits(), 4.0));
    assert(colony.consumeFood(10.0) == false); // not enough food
    assert(approxEqual(colony.getFoodUnits(), 4.0));
    assert(colony.consumeFood(-1.0) == false); // invalid amount

    // Null ant ignored
    colony.addAnt(nullptr);
    assert(colony.getAnts().empty());
}

void testColonyExpansion() {
    Field field(5, 5);
    Colony* colony = field.getColony();

    for (int i = 0; i < 50; ++i) {
        colony->incrementAnts();
    }
    assert(!field.expandColonyIfNeeded());

    colony->incrementAnts();
    assert(field.expandColonyIfNeeded());
    assert(field.getAvailableColonyCell() != colony);

    Cell* extension = field.getAvailableColonyCell();
    assert(extension->getMaxAnts() == 100);
    assert(extension->isExplored());

    for (int i = 0; i < 50; ++i) {
        extension->incrementAnts();
    }
    assert(field.expandColonyIfNeeded());
}

void testPolymorphism() {
    std::vector<std::unique_ptr<Cell>> grid;
    grid.push_back(std::make_unique<Empty>(0, 0));
    grid.push_back(std::make_unique<Obstacle>(0, 1));
    grid.push_back(std::make_unique<Food>(0, 2, 5.0));
    grid.push_back(std::make_unique<Colony>(0, 3));

    assert(grid[0]->getSymbol() == '.' && grid[0]->isAccessible());
    assert(grid[1]->getSymbol() == '#' && !grid[1]->isAccessible());
    assert(grid[2]->getSymbol() == 'F' && grid[2]->isAccessible());
    assert(grid[3]->getSymbol() == 'C' && grid[3]->isAccessible());
}

void testWorkerPathMemory() {
    Worker worker;
    Empty nest(0, 0);
    Empty firstStep(1, 0);
    Empty secondStep(2, 0);

    worker.recordMove(&nest, &firstStep);
    worker.recordMove(&firstStep, &secondStep);
    assert(worker.getNextCellToNest() == &firstStep);

    worker.popPathStep();
    assert(worker.getNextCellToNest() == &nest);

    worker.popPathStep();
    assert(worker.getNextCellToNest() == nullptr);

    worker.recordMove(&nest, &firstStep);
    worker.recordMove(&firstStep, &secondStep);
    worker.recordMove(&secondStep, &firstStep);
    assert(worker.getNextCellToNest() == &nest);

    Empty thirdStep(3, 0);
    worker.recordMove(&firstStep, &secondStep);
    worker.recordMove(&secondStep, &thirdStep);
    worker.recordMove(&thirdStep, &firstStep);
    assert(worker.getNextCellToNest() == &nest);

    worker.clearPath();
    assert(worker.getNextCellToNest() == nullptr);
}

void testWorkerDoesNotBounceBetweenTwoCells() {
    Field field(2, 1);
    Worker worker;
    Cell* nest = field.getColony();
    Cell* deadEnd = field.getCell(0, 0);
    worker.setCurrentCell(deadEnd);
    deadEnd->incrementAnts();
    nest->incrementAnts();
    worker.setPreviousCell(nest);

    WorkerMove move;
    move.execute(field, worker);

    assert(worker.getCurrentCell() == deadEnd);
    assert(deadEnd->getAntCount() == 1);
    assert(nest->getAntCount() == 1);
}

void testWorkerCachesShortestRouteForReturn() {
    Field field(5, 5);
    for (int y = 0; y < field.getHeight(); ++y) {
        for (int x = 0; x < field.getWidth(); ++x) {
            field.getCell(x, y)->setExplored(true);
        }
    }

    Worker worker;
    Cell* start = field.getCell(0, 0);
    Cell* nest = field.getColony();
    start->incrementAnts();
    worker.setCurrentCell(start);
    worker.pickUpFood(1.0);

    ReturnToNest action;
    action.execute(field, worker);

    assert(worker.getCurrentCell() != start);
    assert(worker.getNextCellToNest() == nest);
    assert(approxEqual(start->getPheromones(), 0.0));

    action.execute(field, worker);

    assert(worker.getCurrentCell() == nest);
}

int main() {
    testWorkerPathMemory();
    testWorkerDoesNotBounceBetweenTwoCells();
    testWorkerCachesShortestRouteForReturn();
    testEmpty();
    testObstacle();
    testFood();
    testColony();
    testColonyExpansion();
    testPolymorphism();

    std::cout << "All Cell tests passed!" << std::endl;
    return 0;
}