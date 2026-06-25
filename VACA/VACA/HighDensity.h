// HighDensity.h
#ifndef HIGH_DENSITY_H
#define HIGH_DENSITY_H

#include "Strategy.h"

class HighDensity : public Strategy {
public:
    std::vector<Coord> chooseVaccinations(const Grid& grid, size_t maxVaccinations) override;
};

#endif // HIGH_DENSITY_H
