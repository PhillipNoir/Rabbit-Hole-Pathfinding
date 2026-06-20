# Rabbit Hole Pathfinding 🐇🕳️

![C++](https://img.shields.io/badge/C++-23-blue.svg)
![CMake](https://img.shields.io/badge/CMake-3.10+-green.svg)
![Linux](https://img.shields.io/badge/OS-Linux-orange.svg)
![License](https://img.shields.io/badge/License-MIT-green.svg)

## Overview
An interactive console-based simulator for procedural maze generation and empirical complexity analysis of graph traversal algorithms. 

This project establishes a rigorous testing environment to compare the real-world performance against the theoretical asymptotic complexity $O(V+E)$ of different search approaches. It is designed with a strict focus on computational efficiency, low-level memory management, and modular software architecture.

## Core Features
* **Flawless Procedural Generation:** Implementation of an adapted Prim's Algorithm to generate dense mazes (Minimum Spanning Trees), mathematically guaranteeing connectivity between the start and the goal without creating closed loops.
* **Breadth-First Search (BFS):** Radial exploration based on queues (FIFO) that guarantees the discovery of the absolute shortest path.
* **Depth-First Search (DFS):** Deep exploration based on stacks (LIFO) to contrast expansion metrics and execution time in worst-case scenarios.
* **$O(1)$ Memory Tracking:** Path reconstruction system utilizing a two-dimensional topological matrix (`cameFrom`), eliminating hash table collision bottlenecks and ensuring constant-time access.
* **Empirical Profiling:** Utilization of `std::chrono::high_resolution_clock` to measure pure algorithmic execution times at the nanosecond level (excluding setup and rendering times).

## Prerequisites
This project is designed to be native and highly optimized for Linux environments.

* **Compiler:** GCC or Clang with C++23 standard support.
* **Build System:** CMake (Version 3.10 or higher).
* **Make**

## Build & Run Instructions
The project utilizes CMake configured in `Release` mode by default. This automatically applies the maximum compiler optimization flags (`-O3`), a crucial step to avoid statistical noise during the complexity analysis.

Clone the repository and run the following commands in your terminal:

```bash
# 1. Create the build directory
mkdir build
cd build

# 2. Generate the Makefiles (Ensuring Release mode)
cmake ..

# 3. Compile the executable
make

# 4. Start the simulator
./rabbit_hole
```

## Algorithmic Analysis & Design Choices

### Maze Generation (Prim's Algorithm)
The core of the project is a procedural maze generation algorithm that creates a "perfect maze" (a maze with no loops and exactly one path between any two points).

* **Why Prim's?** Standard maze generation algorithms like Recursive Backtracker (DFS-based) can be slow to start in large grids and might favor certain wall configurations. Prim's algorithm, adapted for grids, creates a Minimum Spanning Tree (MST) structure. This guarantees perfect maze properties and often results in more visually "random" or "organic" looking mazes compared to simple random wall placement.
* **The "Frontier" Technique:** The algorithm uses a "frontier" set (implemented as a dynamic vector) to keep track of walls that are adjacent to the existing maze paths. By randomly selecting from this frontier, the algorithm expands the maze outward. This ensures that every new path carved creates a new connection without accidentally closing off sections of the maze, which would prevent the rabbit from reaching the hole.

### Path Reconstruction (The $O(1)$ Memory Strategy)
A critical requirement for the project is the ability to reconstruct the path taken by the search algorithms without using excessive memory or running into performance issues associated with hash tables.

* **The `cameFrom` Matrix:** Instead of using a hash table (like `std::unordered_map<Point, Point>`) to store the parent of each visited cell, the project uses a 2D vector `std::vector<std::vector<Point>> cameFrom`. This is often called a "topological matrix" or a "parent pointer matrix".
* **Performance Benefit:** Accessing and updating a value in a 2D vector `cameFrom[y][x]` is a constant time operation, $O(1)$. In contrast, `std::unordered_map` operations can degrade to $O(N)$ in worst-case scenarios (e.g., when many keys hash to the same bucket), though they are typically $O(1)$ on average. In a memory-constrained competitive programming scenario or a performance-critical simulation, the vector approach is safer and often faster due to better cache locality (data is stored contiguously in memory).

### BFS (Breadth-First Search)
* **Queue-Based Exploration:** BFS explores the maze layer by layer, radiating outward from the starting point. This "radial" expansion guarantees that the first time the rabbit hole is encountered, it is via the shortest possible path in terms of the number of steps.
* **Computational Cost:** While BFS guarantees the shortest path, it can be memory-intensive. In a large or complex maze, the queue must store a significant number of frontier nodes, potentially leading to high memory usage.

### DFS (Depth-First Search)
* **Stack-Based Exploration:** DFS explores as far as possible along each branch before backtracking. This "deep" exploration can find a path quickly in simple mazes, but it does not guarantee that the path found is the shortest.
* **Computational Cost:** DFS is generally more memory-efficient than BFS because the stack only needs to store the current path being explored. In many mazes, DFS will find a path faster than BFS simply because it doesn't waste time exploring "dead ends" layer by layer.

## Usage

Upon running the simulator, an interactive menu will be displayed.

1. Enter the N dimension for the maze grid (minimum size of 5). It is highly recommended to use an script file to run the simulator for large N values, since the output is quite long.

2. The system will generate the maze, printig the initial top-down view.

3. Both algorithms will be executed and timed automatically, and the results will be printed to the console.

4. The maze will be printed step by step for both algorithms, showing the path taken by the rabbit.

## Author
Sergio "Phillip Noir" Gonzalez Cruz -- Computer Engineering Student and video game enthusiast.
This project was completed as a requirement for the Analysis and Design of Algorithms course at Universidad Autonoma Metropolitana (UAM Azcapotzalco). If it has helped you, please consider giving it a star! or buying me a coffee:

https://coff.ee/phillipnoir
