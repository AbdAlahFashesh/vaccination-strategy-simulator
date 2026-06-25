// Strategy.h
#ifndef STRATEGY_H
#define STRATEGY_H

#include "Grid.h"
#include <vector>
#include <utility>

using Coord = std::pair<int, int>;

class Strategy {
public:
    virtual ~Strategy() = default;
    // Note: now takes size_t to avoid size_t->int warnings
    virtual std::vector<Coord> chooseVaccinations(const Grid& grid, size_t maxVaccinations) = 0;
};

#endif // STRATEGY_H
