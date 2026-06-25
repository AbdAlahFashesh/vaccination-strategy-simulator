// RandomVaccination.h
#ifndef RANDOM_VACCINATION_H
#define RANDOM_VACCINATION_H

#include "Strategy.h"
#include <vector>
#include <random>

class RandomVaccination : public Strategy {
public:
    std::vector<Coord> chooseVaccinations(const Grid& grid, size_t maxVaccinations) override;
};

#endif // RANDOM_VACCINATION_H
