// RingVaccination.h
#ifndef RING_VACCINATION_H
#define RING_VACCINATION_H

#include "Strategy.h"

class RingVaccination : public Strategy {
public:
    std::vector<Coord> chooseVaccinations(const Grid& grid, size_t maxVaccinations) override;
};

#endif // RING_VACCINATION_H
