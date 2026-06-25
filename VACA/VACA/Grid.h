// Grid.h
#ifndef GRID_H
#define GRID_H

#include <vector>
#include <utility>
#include <iostream>
#include <random>

enum class State { SUSCEPTIBLE, INFECTED, RECOVERED, VACCINATED };

struct Cell {
    State state = State::SUSCEPTIBLE;
    int timeSinceInfection = 0;
};

class Grid {
public:
    Grid(int width, int height);

    int width() const;
    int height() const;
    State get(int x, int y) const;
    void vaccinate(int x, int y);
    std::vector<std::pair<int, int>> infectedNeighbors(int x, int y) const;
    void stepInfection(double pInfection, int recoveryTime);
    bool hasInfected() const;
    void display() const;
    int totalCost() const;

private:
    int w, h;
    std::vector<std::vector<Cell>> cells;
    int cost = 0;
    std::mt19937 rng;
};

#endif // GRID_H
