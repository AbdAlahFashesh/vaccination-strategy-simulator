# Vaccination Strategy Simulator (C++ + Raylib)

A grid-based epidemic simulation where four different vaccination strategies compete to contain an outbreak at minimum cost. Built with C++ using the Strategy design pattern.

## What it does

An infection starts at a random cell and spreads across a 2D grid each turn. Before each spread step, a vaccination strategy selects which susceptible cells to vaccinate. The goal is to contain the outbreak with as few vaccinations as possible.

## Vaccination strategies

| Strategy | Description |
|---|---|
| Random | Vaccinates randomly chosen susceptible cells |
| Ring | Vaccinates susceptible cells directly neighbouring infected cells |
| High Density | Prioritises cells with the most infected neighbours |
| Greedy | Same as High Density — ranks by infected-neighbour count descending |

## Features

- Pluggable strategy system using an abstract `Strategy` base class and runtime polymorphism (`std::unique_ptr<Strategy>`)
- SIR-style infection model: cells transition Susceptible → Infected → Recovered
- Configurable grid size, infection probability, recovery time, and vaccinations per turn
- CLI version for benchmarking; Raylib visual version for real-time observation
- Colour-coded cell states: gray (susceptible), red (infected), green (recovered), blue (vaccinated)
- Live cost and infection count display

## Tech stack

- C++17
- Raylib (visual version)
- STL (vectors, random, algorithm)
- Design pattern: Strategy (polymorphism via abstract base class)

## How to build

```bash
# CLI version
g++ -std=c++17 -o sim main.cpp Grid.cpp RandomVaccination.cpp RingVaccination.cpp HighDensity.cpp Greedy.cpp
./sim

# Visual version (requires Raylib)
g++ -std=c++17 -o sim_visual main_visual.cpp Grid.cpp RandomVaccination.cpp RingVaccination.cpp HighDensity.cpp Greedy.cpp -lraylib
./sim_visual
```

## Project structure

```
├── Grid.cpp/.h              # Grid simulation: infection spread, cell states, vaccination
├── Strategy.h               # Abstract base class for all strategies
├── RandomVaccination.cpp/.h # Random strategy
├── RingVaccination.cpp/.h   # Ring containment strategy
├── HighDensity.cpp/.h       # High-density priority strategy
├── Greedy.cpp/.h            # Greedy scoring strategy
├── main.cpp                 # CLI entry point
└── main_visual.cpp          # Raylib visual entry point
```
