// Greedy.cpp
#include "Greedy.h"
#include <algorithm>
#include <tuple>

std::vector<Coord> Greedy::chooseVaccinations(
    const Grid& grid, size_t maxVaccinations)
{
    int w = grid.width(), h = grid.height();
    std::vector<std::tuple<int, int, int>> scores;
    for (int x = 0; x < w; ++x) {
        for (int y = 0; y < h; ++y) {
            if (grid.get(x, y) == State::SUSCEPTIBLE) {
                int score = grid.infectedNeighbors(x, y).size();
                scores.emplace_back(score, x, y);
            }
        }
    }
    std::sort(scores.begin(), scores.end(),
        [](auto& a, auto& b) { return std::get<0>(a) > std::get<0>(b); });
    std::vector<Coord> result;
    for (size_t i = 0; i < scores.size() && i < maxVaccinations; ++i) {
        int x = std::get<1>(scores[i]);
        int y = std::get<2>(scores[i]);
        result.emplace_back(x, y);
    }
    return result;
}
