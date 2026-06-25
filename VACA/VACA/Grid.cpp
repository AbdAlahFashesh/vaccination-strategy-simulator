// Grid.cpp
#include "Grid.h"
#include <algorithm>
#include <chrono>

Grid::Grid(int width, int height)
    : w(width), h(height), cells(width, std::vector<Cell>(height)), rng(std::random_device{}()) {
    std::uniform_int_distribution<int> dx(0, w - 1), dy(0, h - 1);
    int ix = dx(rng), iy = dy(rng);
    cells[ix][iy].state = State::INFECTED;
}

int Grid::width() const { return w; }
int Grid::height() const { return h; }
State Grid::get(int x, int y) const { return cells[x][y].state; }

void Grid::vaccinate(int x, int y) {
    if (cells[x][y].state == State::SUSCEPTIBLE) {
        cells[x][y].state = State::VACCINATED;
        cost += 1;
    }
}

std::vector<std::pair<int, int>> Grid::infectedNeighbors(int x, int y) const {
    std::vector<std::pair<int, int>> result;
    for (int dx = -1; dx <= 1; ++dx) {
        for (int dy = -1; dy <= 1; ++dy) {
            if (dx == 0 && dy == 0) continue;
            int nx = x + dx, ny = y + dy;
            if (nx >= 0 && nx < w && ny >= 0 && ny < h
                && cells[nx][ny].state == State::INFECTED) {
                result.emplace_back(nx, ny);
            }
        }
    }
    return result;
}

void Grid::stepInfection(double pInfection, int recoveryTime) {
    std::vector<std::vector<Cell>> newCells = cells;
    std::uniform_real_distribution<double> dist(0.0, 1.0);
    for (int x = 0; x < w; ++x) {
        for (int y = 0; y < h; ++y) {
            State s = cells[x][y].state;
            if (s == State::SUSCEPTIBLE) {
                auto nbrs = infectedNeighbors(x, y);
                if (!nbrs.empty() && dist(rng) < pInfection) {
                    newCells[x][y].state = State::INFECTED;
                    newCells[x][y].timeSinceInfection = 0;
                }
            }
            else if (s == State::INFECTED) {
                newCells[x][y].timeSinceInfection = cells[x][y].timeSinceInfection + 1;
                if (newCells[x][y].timeSinceInfection >= recoveryTime) {
                    newCells[x][y].state = State::RECOVERED;
                }
            }
        }
    }
    cells.swap(newCells);
}

bool Grid::hasInfected() const {
    for (const auto& col : cells)
        for (const auto& cell : col)
            if (cell.state == State::INFECTED)
                return true;
    return false;
}

void Grid::display() const {
    for (int y = 0; y < h; ++y) {
        for (int x = 0; x < w; ++x) {
            char c = '.';
            switch (cells[x][y].state) {
            case State::SUSCEPTIBLE: c = '.'; break;
            case State::INFECTED:    c = 'I'; break;
            case State::RECOVERED:   c = 'R'; break;
            case State::VACCINATED:  c = 'V'; break;
            }
            std::cout << c;
        }
        std::cout << "\n";
    }
}

int Grid::totalCost() const {
    return cost;
}
