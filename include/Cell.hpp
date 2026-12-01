#pragma once

class Cell {
protected:
    int x;
    int y;
    int antCount;
    int maxAnts;
    double pheromones;
    bool explored;

public:
    Cell(int x, int y, int maxAnts = 12);
    virtual ~Cell() = default;

    virtual bool isAccessible() const = 0;
    virtual char getSymbol() const = 0;

    int getX() const;
    int getY() const;
    int getAntCount() const;
    int getMaxAnts() const;
    double getPheromones() const;
    bool isExplored() const;

    void setExplored(bool state);
    void addPheromones(double amount);
    void setPheromones(double amount);
    void incrementAnts();
    void decrementAnts();
};