/**
 * @file Menu.cpp
 * @brief Implementation of the Menu class.
 */

#include "Menu.hpp"
#include <iostream>
#include <limits>
#include <string>

void Menu::clearScreen() const {
    // Simple cross-platform way to push the terminal down
    std::cout << std::string(50, '\n');
}

int Menu::promptForSize() const {
    int size = 0;
    while (true) {
        std::cout << "\nEnter the dimension of the maze (N x N) [Minimum 5]: ";
        
        // Check if the input is a valid integer
        if (std::cin >> size && size >= 5) {
            break; // Valid input, exit the loop
        } else {
            // The user typed a letter or a number < 5. We must clean the error flag!
            std::cout << "[ERROR] Invalid input. Please enter an integer of 5 or greater." << std::endl;
            std::cin.clear(); // Clear the error state of the stream
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // Discard the garbage in the buffer
        }
    }
    return size;
}

void Menu::printMetrics(const std::string& name, const SearchMetrics& metrics) const {
    std::cout << ">>> " << name << " Results <<<" << std::endl;
    if (metrics.pathFound) {
        std::cout << " - Status:       Path Found!" << std::endl;
        std::cout << " - Path Length:  " << metrics.pathLength << " steps" << std::endl;
    } else {
        std::cout << " - Status:       NO PATH FOUND" << std::endl;
    }
    std::cout << " - Visited:      " << metrics.nodesVisited << " nodes" << std::endl;
    std::cout << " - Time Elapsed: " << metrics.executionTimeMs << " ms\n" << std::endl;
}

void Menu::run() {
    clearScreen();
    std::cout << "=========================================" << std::endl;
    std::cout << "      MAZE GENERATOR & PATHFINDER        " << std::endl;
    std::cout << "=========================================" << std::endl;

    // 1. Get user input
    int size = promptForSize();

    // 2. Generate the Maze
    std::cout << "\nGenerating a " << size << "x" << size << " maze using Prim's Algorithm..." << std::endl;
    Grid maze(size);
    maze.generateGrid(true); // true = with walls

    // 3. Print Initial Maze
    std::cout << "\n--- INITIAL MAZE ---" << std::endl;
    std::cout << "('S' = Start, '2' = Rabbit Hole, '1' = Wall, '0' = Path)\n" << std::endl;
    maze.printGrid();

    // 4. Instantiate the Solver
    MazeSolver solver(maze);

    // 5. Execute BFS
    std::cout << "\n=========================================" << std::endl;
    std::cout << "       BREADTH-FIRST SEARCH (BFS)        " << std::endl;
    std::cout << "=========================================" << std::endl;
    SearchMetrics bfsMetrics = solver.solveBFS();
    solver.printSolution(bfsMetrics.path);
    printMetrics("BFS", bfsMetrics);

    // 6. Execute DFS
    std::cout << "\n=========================================" << std::endl;
    std::cout << "         DEPTH-FIRST SEARCH (DFS)        " << std::endl;
    std::cout << "=========================================" << std::endl;
    SearchMetrics dfsMetrics = solver.solveDFS();
    solver.printSolution(dfsMetrics.path);
    printMetrics("DFS", dfsMetrics);

    std::cout << "=========================================" << std::endl;
    std::cout << "         ANALYSIS COMPLETE               " << std::endl;
    std::cout << "=========================================" << std::endl;
}