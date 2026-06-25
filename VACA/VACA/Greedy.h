// Greedy.h
#ifndef GREEDY_H
#define GREEDY_H

#include "Strategy.h"

class Greedy : public Strategy {
public:
    std::vector<Coord> chooseVaccinations(const Grid& grid, size_t maxVaccinations) override;
};

#endif // GREEDY_H
