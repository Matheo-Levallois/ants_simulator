#include "Field.hpp"
#include "Empty.hpp"
#include "Food.hpp"
#include "Obstacle.hpp"
#include "Ant.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <iostream>

namespace {
class ColonyExtension final : public Cell {
public:
    ColonyExtension(int x, int y) : Cell(x, y, 100) {
        explored = true;
    }

    bool isAccessible() const override {
        return antCount < maxAnts;
    }

    char getSymbol() const override {
        return 'C';
    }
};
}

Field::Field(int width, int height)
    : width(width), height(height), colony(nullptr), randomNumber(std::random_device{}()) {

    // création de la matrice terrain avec des cellules vides
    grid.resize(height);
    for (int y = 0; y < height; ++y) {
        grid[y].reserve(width);
        for (int x = 0; x < width; ++x) {
            grid[y].push_back(std::make_unique<Empty>(x, y));
        }
    }

    // on place la colonie au centre de la map
    int colony_x = width / 2;
    int colony_y = height / 2;
    auto col = std::make_unique<Colony>(colony_x, colony_y, 20.0);
    colony = col.get();
    grid[colony_y][colony_x] = std::move(col);
    colonyCells.push_back(colony);
}

Field Field::createField(int width, int height) {
    Field Field(width, height);
    Field.placeObstacles();
    Field.placeFood();
    return Field;
}

int Field::getWidth() const {
    return width;
}

int Field::getHeight() const {
    return height;
}

bool Field::inLimits(int x, int y) const {
    return x >= 0 && x < width && y >= 0 && y < height;
}

Cell* Field::getCell(int x, int y) const {
    if (!inLimits(x, y)) {
        return nullptr;
    }
    return grid[y][x].get();
}

Colony* Field::getColony() const {
    return colony;
}

Cell* Field::getAvailableColonyCell() const {
    Cell* leastOccupied = nullptr;
    for (Cell* cell : colonyCells) {
        if (cell->isAccessible() &&
            (!leastOccupied || cell->getAntCount() < leastOccupied->getAntCount())) {
            leastOccupied = cell;
        }
    }
    return leastOccupied;
}

bool Field::isColonyCell(const Cell* cell) const {
    return std::find(colonyCells.begin(), colonyCells.end(), cell) != colonyCells.end();
}

bool Field::expandColonyIfNeeded() {
    int occupiedSlots = 0;
    int totalCapacity = 0;
    for (const Cell* cell : colonyCells) {
        occupiedSlots += cell->getAntCount();
        totalCapacity += cell->getMaxAnts();
    }

    if (occupiedSlots * 2 <= totalCapacity) {
        return false;
    }

    Cell* expansionSite = nullptr;
    for (Cell* colonyCell : colonyCells) {
        for (Cell* neighbor : getNeighbors8(colonyCell->getX(), colonyCell->getY())) {
            if (dynamic_cast<Empty*>(neighbor) && neighbor->getAntCount() == 0) {
                expansionSite = neighbor;
                break;
            }
        }
        if (expansionSite) {
            break;
        }
    }

    if (!expansionSite) {
        return false;
    }

    const int x = expansionSite->getX();
    const int y = expansionSite->getY();
    grid[y][x] = std::make_unique<ColonyExtension>(x, y);
    colonyCells.push_back(grid[y][x].get());
    return true;
}

bool Field::isEmptyCell(int x, int y) const {
    if (!inLimits(x, y)) {
        return false;
    }
    return dynamic_cast<Empty*>(grid[y][x].get()) != nullptr;
}

std::vector<Cell*> Field::getNeighbors4(int x, int y) const {
    static constexpr int dx[4] = {0, 0, -1, 1};
    static constexpr int dy[4] = {-1, 1, 0, 0};

    std::vector<Cell*> neighbors;
    neighbors.reserve(4);
    for (int i = 0; i < 4; ++i) {
        int nx = x + dx[i];
        int ny = y + dy[i];
        if (inLimits(nx, ny)) {
            neighbors.push_back(grid[ny][nx].get());
        }
    }
    return neighbors;
}

std::vector<Cell*> Field::getNeighbors8(int x, int y) const {
    static constexpr int dx[8] = {-1, -1, -1, 0, 0, 1, 1, 1};
    static constexpr int dy[8] = {-1, 0, 1, -1, 1, -1, 0, 1};

    std::vector<Cell*> neighbors;
    neighbors.reserve(8);
    for (int i = 0; i < 8; ++i) {
        int nx = x + dx[i];
        int ny = y + dy[i];
        if (inLimits(nx, ny)) {
            neighbors.push_back(grid[ny][nx].get());
        }
    }
    return neighbors;
}

std::vector<std::pair<int, int>> Field::buildBlock(int startX, int startY, int size) {
    static constexpr int dx[4] = {0, 0, -1, 1};
    static constexpr int dy[4] = {-1, 1, 0, 0};

    if (!isEmptyCell(startX, startY) || hasAdjacentObstacle(startX, startY)) {
        return {};
    }
    
    // création d'une liste de coordonnées et ajout de la cellule de départ
    std::vector<std::pair<int, int>> block;
    block.emplace_back(startX, startY);

    int attempts = 0;
    while (static_cast<int>(block.size()) < size && attempts < 50) { // tant que le bloc n'a pas la bonne taille et on ajoute une limite en cas de blocage
        ++attempts;
        std::uniform_int_distribution<std::size_t> pickCell(0, block.size() - 1);
        std::uniform_int_distribution<int> pickDir(0, 3);

        auto [bx, by] = block[pickCell(randomNumber)]; // on prend les coordonnées d'une case aléatoire du bloc
        int dir = pickDir(randomNumber); // et une direction aléatoire
        int nx = bx + dx[dir]; // calcul les coordonnées de la nouvelle cellule
        int ny = by + dy[dir];

        if (!isEmptyCell(nx, ny) || hasAdjacentObstacle(nx, ny)) {
            continue;
        }

        bool alreadyInBlock = std::any_of(block.begin(), block.end(), [&](const auto& p) {
            return p.first == nx && p.second == ny;
        });
        if (!alreadyInBlock) {
            block.emplace_back(nx, ny);
        }
    }

    if (static_cast<int>(block.size()) < size) {
        return {};
    }
    return block;
}


bool Field::hasAdjacentObstacle(int x, int y) const {
    for (Cell* neighbor : getNeighbors4(x, y)) {
        if (dynamic_cast<Obstacle*>(neighbor) != nullptr) {
            return true;
        }
    }
    return false;
}

void Field::placeObstacles() {
    int nbTargetCells = static_cast<int>(std::round(width * height * 0.30)); // nb d'obstacles à placer
    int countCells = 0; // compteur d'obstacles

    // loi de distribution: 50% taille 1, 30% taille 2, 10% taille 3, 5% taille 4, 4% taille 5, 1% taille 6
    std::discrete_distribution<int> sizeDist({50, 30, 10, 5, 4, 1});
    std::uniform_int_distribution<int> xDist(0, width - 1);
    std::uniform_int_distribution<int> yDist(0, height - 1);

    int maxAttempts = nbTargetCells * 20;
    int attempts = 0;

    while (countCells < nbTargetCells && attempts < maxAttempts) {
        ++attempts;
        int blockSize = sizeDist(randomNumber) + 1;
        if (countCells + blockSize > nbTargetCells) {
            blockSize = nbTargetCells - countCells;
        }

        auto block = buildBlock(xDist(randomNumber), yDist(randomNumber), blockSize);
        if (block.empty()) {
            continue;
        }

        for (const auto& [x, y] : block) {
            grid[y][x] = std::make_unique<Obstacle>(x, y);
            ++countCells;
        }
    }
}

void Field::placeFood() {
    int smallStockCount = std::max(1, static_cast<int>(std::round(width * height * 0.0002)));
    std::uniform_int_distribution<int> xDist(0, width - 1);
    std::uniform_int_distribution<int> yDist(0, height - 1);

    int placedSmall = 0;
    int attempts = 0;
    while (placedSmall < smallStockCount && attempts < smallStockCount * 200) {
        ++attempts;
        int x = xDist(randomNumber);
        int y = yDist(randomNumber);

        if (!isEmptyCell(x, y)) {
            continue;
        }

        bool isolated = true;
        for (Cell* neighbor : getNeighbors8(x, y)) {
            if (dynamic_cast<Food*>(neighbor) != nullptr) {
                isolated = false;
                break;
            }
        }
        if (!isolated) {
            continue;
        }

        grid[y][x] = std::make_unique<Food>(x, y, 10.0);
        ++placedSmall;
    }

    int placedLarge = 0;
    int margin = std::min({10, width / 4, height / 4});
    attempts = 0;

    while (placedLarge < 2 && attempts < 2000) {
        ++attempts;
        int x = xDist(randomNumber);
        int y = yDist(randomNumber);

        bool nearBorder = (x < margin || x >= width - margin || y < margin || y >= height - margin);
        if (!nearBorder) {
            continue;
        }

        auto block = buildBlock(x, y, 5);
        if (block.empty()) {
            continue;
        }

        for (const auto& [bx, by] : block) {
            grid[by][bx] = std::make_unique<Food>(bx, by, 20000.0);
        }
        ++placedLarge;
    }
}

void Field::updatePheromones(double evaporationRate, double diffusionRate) {
    std::vector<double> nextPheromones(static_cast<std::size_t>(width) * height, 0.0);
    static constexpr int dx[8] = {-1, -1, -1, 0, 0, 1, 1, 1};
    static constexpr int dy[8] = {-1, 0, 1, -1, 1, -1, 0, 1};

    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            Cell* cell = grid[y][x].get();
            if (!cell->isAccessible() && dynamic_cast<Obstacle*>(cell) != nullptr) {
                continue;
            }

            const std::size_t cellIndex = static_cast<std::size_t>(y) * width + x;
            double current = cell->getPheromones();
            double remaining = current - 0.25;
            nextPheromones[cellIndex] += remaining;

            if (current > 0.0 && diffusionRate > 0.0) {
                double diffused = current * diffusionRate;
                for (int neighborIndex = 0; neighborIndex < 8; ++neighborIndex) {
                    const int neighborX = x + dx[neighborIndex];
                    const int neighborY = y + dy[neighborIndex];
                    if (!inLimits(neighborX, neighborY)) {
                        continue;
                    }

                    Cell* neighbor = grid[neighborY][neighborX].get();
                    if (dynamic_cast<Obstacle*>(neighbor) == nullptr) {
                        const std::size_t neighborCellIndex =
                            static_cast<std::size_t>(neighborY) * width + neighborX;
                        nextPheromones[neighborCellIndex] += diffused;
                    }
                }
            }
        }
    }

    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            const std::size_t cellIndex = static_cast<std::size_t>(y) * width + x;
            grid[y][x]->setPheromones(nextPheromones[cellIndex]);
        }
    }
}

void Field::display() const {
    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            std::cout << grid[y][x]->getSymbol() << ' ';
        }
        std::cout << '\n';
    }
}

void Field::moveAnt(Cell* sourceCell, Cell* targetCell, ant::Ant& ant) {
    if (!sourceCell || !targetCell) {
        throw std::invalid_argument("Source or target cell is null");
    }
    if (!targetCell->isAccessible()) {
        throw std::invalid_argument("Target cell is not accessible");
    }
    if (sourceCell->getAntCount() <= 0) {
        throw std::logic_error("No ants in the source cell to move");
    }

    sourceCell->decrementAnts();
    targetCell->incrementAnts();
    ant.setCurrentCell(targetCell);
}
