// HighDensity.cpp
#include "HighDensity.h"
#include <algorithm>

std::vector<Coord> HighDensity::chooseVaccinations(
    const Grid& grid, size_t maxVaccinations)
{
    int w = grid.width(), h = grid.height();
    std::vector<std::pair<int, Coord>> densities;
    for (int x = 0; x < w; ++x) {
        for (int y = 0; y < h; ++y) {
            if (grid.get(x, y) == State::SUSCEPTIBLE) {
                int cnt = grid.infectedNeighbors(x, y).size();
                densities.emplace_back(cnt, Coord{ x,y });
            }
        }
    }
    std::sort(densities.begin(), densities.end(),
        [](auto& a, auto& b) { return a.first > b.first; });
    std::vector<Coord> result;
    for (size_t i = 0; i < densities.size() && i < maxVaccinations; ++i) {
        result.push_back(densities[i].second);
    }
    return result;
}
