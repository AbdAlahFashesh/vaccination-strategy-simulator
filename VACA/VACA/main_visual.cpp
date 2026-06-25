// main_visual.cpp
#include <iostream>
#include <memory>
#include "Grid.h"
#include "Strategy.h"
#include "RandomVaccination.h"
#include "RingVaccination.h"
#include "HighDensity.h"
#include "Greedy.h"
#include "raylib.h"

int main() {
    // 1) Read parameters via console (before opening window)
    int w, h, maxV;
    double pInf;
    std::cout << "Grid width height: "; std::cin >> w >> h;
    std::cout << "Infection probability (0-1): "; std::cin >> pInf;
    std::cout << "Max vaccinations per turn: "; std::cin >> maxV;
    std::cout << "Select strategy:\n"
        << "1) Random\n2) Ring\n3) HighDensity\n4) Greedy\n> ";
    int choice; std::cin >> choice;

    std::unique_ptr<Strategy> strat;
    switch (choice) {
    case 1: strat = std::make_unique<RandomVaccination>(); break;
    case 2: strat = std::make_unique<RingVaccination>();   break;
    case 3: strat = std::make_unique<HighDensity>();       break;
    case 4: strat = std::make_unique<Greedy>();            break;
    default: std::cerr << "Invalid choice\n"; return 1;
    }

    // 2) Initialize grid
    Grid grid(w, h);

    // 3) Initialize raylib
    const int CELL_SIZE = 20;
    const int screenWidth = w * CELL_SIZE;
    const int screenHeight = h * CELL_SIZE + 40; // extra for text
    InitWindow(screenWidth, screenHeight, "Vaccination Simulator");
    SetTargetFPS(10);

    // 4) Simulation loop
    while (!WindowShouldClose() && grid.hasInfected()) {
        // 4a) Vaccinate turn
        auto toV = strat->chooseVaccinations(grid, maxV);
        for (auto& p : toV)
            grid.vaccinate(p.first, p.second);
        // 4b) Spread & recover
        grid.stepInfection(pInf, /*recoveryTime=*/1);

        // 4c) Draw
        BeginDrawing();
        ClearBackground(RAYWHITE);

        // draw grid cells
        for (int x = 0; x < w; ++x) {
            for (int y = 0; y < h; ++y) {
                Rectangle cellRect = {
                    float(x * CELL_SIZE),
                    float(y * CELL_SIZE),
                    float(CELL_SIZE - 1), // leave 1px gap
                    float(CELL_SIZE - 1)
                };
                State s = grid.get(x, y);
                Color col = LIGHTGRAY;
                if (s == State::SUSCEPTIBLE)    col = LIGHTGRAY;
                else if (s == State::INFECTED)   col = RED;
                else if (s == State::RECOVERED)  col = GREEN;
                else if (s == State::VACCINATED) col = BLUE;
                DrawRectangleRec(cellRect, col);
            }
        }

        // draw info text
        int infectedCount = 0;
        for (int i = 0;i < w;i++)
            for (int j = 0;j < h;j++)
                if (grid.get(i, j) == State::INFECTED) infectedCount++;

        DrawText(TextFormat("Cost: %d  Infected: %d",
            grid.totalCost(), infectedCount),
            5, h * CELL_SIZE + 5, 20, DARKGRAY);

        EndDrawing();
    }

    // Final screen until user closes
    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(RAYWHITE);
        DrawText("Simulation complete!", 10, screenHeight / 2 - 20, 30, BLACK);
        DrawText(TextFormat("Total vaccination cost: %d", grid.totalCost()),
            10, screenHeight / 2 + 20, 20, DARKGRAY);
        EndDrawing();
    }

    CloseWindow();
    return 0;
}
