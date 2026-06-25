// RingVaccination.cpp
#include "RingVaccination.h"
#include <algorithm>

std::vector<Coord> RingVaccination::chooseVaccinations(
    const Grid& grid, size_t maxVaccinations)
{
    std::vector<Coord> ring;
    int w = grid.width(), h = grid.height();
    for (int x = 0; x < w; ++x) {
        for (int y = 0; y < h; ++y) {
            if (grid.get(x, y) == State::INFECTED) {
                for (int dx = -1; dx <= 1; ++dx) {
                    for (int dy = -1; dy <= 1; ++dy) {
                        if (dx == 0 && dy == 0) continue;
                        int nx = x + dx, ny = y + dy;
                        if (nx >= 0 && nx < w && ny >= 0 && ny < h &&
                            grid.get(nx, ny) == State::SUSCEPTIBLE)
                            ring.emplace_back(nx, ny);
                    }
                }
            }
        }
    }
    std::sort(ring.begin(), ring.end());
    ring.erase(std::unique(ring.begin(), ring.end()), ring.end());
    if (ring.size() > maxVaccinations)
        ring.resize(maxVaccinations);
    return ring;
}
