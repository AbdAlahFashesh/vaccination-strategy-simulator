// RandomVaccination.cpp
#include "RandomVaccination.h"
#include <algorithm>

std::vector<Coord> RandomVaccination::chooseVaccinations(
    const Grid& grid, size_t maxVaccinations)
{
    std::vector<Coord> susceptibles;
    for (int x = 0; x < grid.width(); ++x) {
        for (int y = 0; y < grid.height(); ++y) {
            if (grid.get(x, y) == State::SUSCEPTIBLE)
                susceptibles.emplace_back(x, y);
        }
    }
    std::shuffle(susceptibles.begin(), susceptibles.end(),
        std::mt19937{ std::random_device{}() });
    if (susceptibles.size() > maxVaccinations)
        susceptibles.resize(maxVaccinations);
    return susceptibles;
}
