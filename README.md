# A pathfinding algorithm for battle units in RTS game.

## Table of contents
- [Overview](#overview)
- [Project structure](#project-structure)
- [Build instructions](#build-instructions)
- [Usage](#usage)
- [Design decisions](#design-decisions)
- [Algorithm details](#algorithm-details)
- [JSON map format](#json-map-format)
- [Sample runs](#sample-runs)
- [Testing](#testing)
- [Future modifications](#future-modifications)


## Overview

This project is to design and implement a path-finding algorithm for battle units in a Real-time strategy game. The battle unit can navigate from a starting position to a target position on a battlefield map while avoiding elevated terrain with an optimal path (list of positions from start to target). 

This project supports 32x32 battlefield maps in JSON format (compatible with RiskyLab Tilemap Editor), uses 4-directional movement.

## Project structure

```
├── main.cpp              # main application
├── PathFinder.h/.cpp     # A* pathfinding algorithm implementation
├── BattlefieldMap.h/.cpp # map loading and terrain management
├── Point.h               # 2D point structure
├── test.cpp              # unit test suite
├── unit-test/            # unit test files
├── json.hpp              # JSON parsing library (nlohmann/json)
├── Makefile              # compile & build
├── map*.json             # sample battlefield maps
└── README.md             # report
```

### Classes

- **`BattlefieldMap`**: handles map representation and JSON parsing
- **`PathFinder`**: implements A* algorithm
- **`Point`**: simple 2D coordinate with Manhattan distance calculation

## Build instructions

### Prerequisites
- C++11 compatible compiler (g++, clang++)
- Make utility

### Building the project

```bash
# Clean previous builds
make clean

# Build the main executable
make

# Build and run tests
make run-tests
```

### Running the application

```bash
# Run with default map (map.json)
./RTSPathfinding

# Run with custom map file
./RTSPathfinding map2.json
```

## Usage

The application loads the JSON map file, finds the start position (first tile with value > 3.0), finds the target position (tile with value 0.5), calculates the optimal path using A*, and displays the path with colored ASCII visualization on the map.


### Map tile values
- `-1`: ground terrain (traversable)
- `3`: elevated terrain (obstacle, non-traversable)
- `8.1` (or > 3.0 depending on different map): battle unit starting position **
- `0.5`: target position

**In the default map.json, it is 8.1. I tried to change the starting position multiple times and found that it is sometimes 8.1, 9.1, 10.11, etc... So I defined the start position as value > 3.0
## Design decisions

### Algorithm choice: A*

I chose A* over other pathfinding algorithms because of the following reasons.

At first, I think BFS can be too slow for large maps because it explores all nodes at each distance level without any guidance toward the target, so it is inefficient for single-target pathfinding in RTS games.

Greedy algorithm seems to be good because they're fast, but I think they don't guarantee optimal paths, because they only consider the heuristic and ignore the actual cost traveled so far, which could lead to units taking longer routes. 

Dijkstra's algorithm make sures that we have the shortest path, but I found it expensive for single-target scenario because it explores in all directions equally without using any information about the location of the target.

Therefore, I believe A* algorithm is great for RTS pathfinding, because it combines the optimality guarantee of Dijkstra with the efficiency of Greedy search. This A* algorithm uses both the actual cost from the start and a heuristic estimate to the goal. This means it explores nodes in a more intelligent way.

### A* Implementation
```
f(n) = g(n) + h(n)
- g(n) = actual cost from start to node n
- h(n) = Manhattan distance from n to goal
- f(n) = estimated total cost through node n
```

### Heuristic: Manhattan distance

I decided to use Manhattan distance instead of Euclidean distance, because units in my RTS system can only move horizontally or vertically, not diagonally. And Manhattan distance is also computationally efficient because it doesn't require square root calculations like Euclidean distance.

## Algorithm Details

### Data Structures

In order to design and implement the A* algorithm to find the optimal path efficiently, I used some data structures as written below.

The **openSet** is implemented as a priority queue (min-heap). It stores nodes waiting to be explored, ordered by the f-cost, so that we can examine the most promising node next. When I add a node to the openSet, it means that this position may be a part of the optimal path, and we should explore it later. The priority queue is used to make sure that nodes with lower total estimated costs are processed first.

The **closedSet** is implemented as a set that keeps track of nodes that we've explored to avoid revisiting them. So once a node is in the closedSet, it means that we've found the optimal path to this position and don't need to consider it again.

The **cameFrom** map tracks parent relationships between nodes. It stores which node we came from to reach each position. This is needed for path reconstruction, when we find the target, we follow these parent pointers backward from the target to the start to build the complete path.

The **gScore** map contains the actual cost from the start position to each node we've reached. From this map, we can know the real distance traveled to reach any position, so we can compare different paths to the same location to keep only the best one.

### Algorithm flowchart
![Flowchart](images/algorithm-flowchart-1.png) 
![Flowchart](images/algorithm-flowchart-2.png)

You can view it in details at https://mermaid.live/edit#pako:eNqdVdtu2zgQ_ZUB81BgV04lObZloe0idRo3Tew0cfdhV84DLY0uCE0aFLVZ18m_l6KuKZCiiB8MkTPnzJnhDHkgoYiQ-CRm4iFMqVTw7WzNQf9Og5XSax8ueKYyyrLvCKd_wClLhMxUur2DweADfAxOowjy0hO4pgIlQOyQQ47q3Ua-_ZAMQpEreA-2BWnzvaA8pUpRDlGmsTzEuyroR0M6O1zkLQvgdqf2fz1VDrPS4fEfzB_hLFgK2FGVQiwKHplot6gKySuIsd31YUvxCJ-COdZSH3QaoPNGrSk20gxHLMW2jV7jPxld5ybZsJASeZduyESOUc_53DjPyyT6voZcpRpDZYKqyWjeZfQ5uMVQ8FzJIlRGvsGcC6ZV6rWh2omMK5Q5bGh4_0BlVEf9bKJeaIr_tBU7eF0Tc0YDJQZV-H515m11vpjqUMaAY5akGyFzw3EyiDKJocoEp8yHYmdBJB64BQxjZYHUvk32X4yOy-BcSEAapi1Tbb809quyOo2lqoykpXC6YdiU5qrVtQhW99kOVJrlP_MtDN_ysBASO9XPKUx1r_shIeMmand4DeK6Qyz6O6WMr8GMsrBgVOlT1E0mJJV7SLreSXRz12d-nMCf4BzbtcyvRuZNqaFE1iDYoNKHWbeGnodG35u89mhk3XS16G8YnbfB37uo1NSg_eej1wtoDL-Yw2oCGnuZQtVEdfO9f9bRdWq3JrWVGY62vr17oHZbVQdVLZad-sv-TpngrNqo_nO1Z_rigThjzD9CJx7FaOkJEffoH9nOaDLdWKFgOucj27b7mLMaE8e4wQ4Tjl3P9V7AXDRxvHiEXotxcRIN3Rcw8zZOPES7xWA8Dm37BczsFZirV2CuX4G5eQVm-ZsYYpEtyi3NIv3mHEqGNdFX4hbXxNefEca0YGpN1vxJu9JCidWeh8TXNyJaRIoiSYkfU5brVWF6_iyjiaTbxmVH-b9CtEuMMiXkonrjzFNnkUSW0WtG5BHKmX4_FPFHBk78A_mf-K43PPamznDqTqfO2HVOLLIn_mA01SPtjr3xZDLUbeRMnizy3QR0jj3bHQ69sa270htPnZOnH6wpV7E
 
### Explain about the above algorithm execution flow 

The algorithm starts by adding the starting node to the openSet with a g-cost of 0 and calculating its h-cost using Manhattan distance. Then it selects the node with the lowest f-cost from the openSet, marks it as "explored" by adding it to the closedSet, and then goes examine all its neighbors.

For each neighbor that is traverable (isn't blocked by obstacles) and isn't already fully explored (neighbor not in the closed set), I calculate the temporary g-cost to reach that neighbor. If this new path is better than any previous path to that neighbor, I update the neighbor's costs and set the current node as its parent in the cameFrom map.

The search continues until the target is reached or the openSet becomes empty. So when I find the target, I reconstruct the complete path by following the parent pointers in "cameFrom" backward from the target to the start, then reverse the result to get the complete path.

### Algorithm efficiency
The **time complexity is O(W × H × log(W × H))** where W and H are the map width and height. In the worst case, we may visit every cell in the grid, and each visit requires priority queue operations that take logarithmic time.

The **space complexity is O(W × H)** because we need to store information about almost every cell in the map. In practice, the algorithm performs much better (than worst-case) because the heuristic helps guide the search toward the target efficiently

## Sample runs

### Example 1: map.json (sample file from this gist)

https://gist.github.com/dgehriger/80817b039498ed60657da048f980233f#file-take_home_project-json

![Flowchart](images/sample-test-1.png) 
### Example 2: map2.json (move the target position down a bit)
![Flowchart](images/sample-test-2.png) 

### Example 3: map3.json (move the start position up a bit)
![Flowchart](images/sample-test-3.png) 

### Example 4: map4.json (move the start position to the bottom right)
![Flowchart](images/sample-test-4.png) 

## Testing

### Unit Test Implementation

I implemented a unit test suite (9 tests) to validate all core functionalities in these three classes:
- Point class
- BattlefieldMap class
- PathFinder class

    run_test("1. Point functionality", test_point_functionality);

    run_test("2. BattlefieldMap loading", test_battlefield_map_loading);

    run_test("3. BattlefieldMap traversability" test_battlefield_map_traversability);

    run_test("4. BattlefieldMap search functions", test_battlefield_map_search);

    run_test("5. PathFinder simple path", test_pathfinder_simple_path);

    run_test("6. PathFinder with obstacles", test_pathfinder_with_obstacles);

    run_test("7. PathFinder no path available", test_pathfinder_no_path);

    run_test("8. PathFinder edge cases", test_pathfinder_edge_cases);

    run_test("9. PathFinder performance", test_pathfinder_performance);


### Test Results
![Flowchart](images/unit-test-result.png) 

## Future Modifications

1. **Multiple unit support**: implement simultaneous pathfinding for multiple units with collision avoidance and coordination between battle units moving toward the target.

2. **Bidirectional A-star implementation**: implement bidirectional search that starts from both the start and target simultaneously, meeting in the middle. This is to reduce the search space for very long paths.

## Dependencies

- **nlohmann/json** (json.hpp)
  - Header-only library included in this project
  - Used for loading RiskyLab Tilemap Editor JSON format

## References
- A* search algorithm - https://en.wikipedia.org/wiki/A*_search_algorithm
- Red Blob Games: Introduction to A* - https://www.redblobgames.com/pathfinding/a-star/introduction.html

---

**Author**: Khanh Nguyen  
**Date**: October 2025# code-challenge
