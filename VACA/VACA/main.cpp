// main.cpp
#include <iostream>
#include <memory>
#include "Grid.h"
#include "Strategy.h"
#include "RandomVaccination.h"
#include "RingVaccination.h"
#include "HighDensity.h"
#include "Greedy.h"

int main() {
    int w, h;
    size_t maxV;
    double pInf;

    std::cout << "Grid width height: ";
    std::cin >> w >> h;
    std::cout << "Infection probability (0-1): ";
    std::cin >> pInf;
    std::cout << "Max vaccinations per turn: ";
    std::cin >> maxV;

    std::cout << "Select strategy:\n"
        << "1) Random\n"
        << "2) Ring\n"
        << "3) HighDensity\n"
        << "4) Greedy\n> ";
    int choice;
    std::cin >> choice;

    std::unique_ptr<Strategy> strat;
    switch (choice) {
    case 1: strat = std::make_unique<RandomVaccination>(); break;
    case 2: strat = std::make_unique<RingVaccination>();   break;
    case 3: strat = std::make_unique<HighDensity>();       break;
    case 4: strat = std::make_unique<Greedy>();            break;
    default:
        std::cerr << "Invalid choice\n";
        return 1;
    }

    Grid grid(w, h);
    while (grid.hasInfected()) {
        grid.display();
        auto toV = strat->chooseVaccinations(grid, maxV);
        // explicit loop, no structured bindings
        for (const auto& p : toV) {
            grid.vaccinate(p.first, p.second);
        }
        grid.stepInfection(pInf, 1);
    }
    std::cout << "Game over. Total vaccinations cost: " << grid.totalCost() << "\n";
    return 0;
}
