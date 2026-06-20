/**
 * @file MazeSolver.cpp
 * @brief Implementation of the search algorithms (BFS & DFS) for the maze.
 */

#include "MazeSolver.hpp"
#include <queue>
#include <stack>
#include <iostream>
#include <algorithm>

// Trace back the path from the goal to the start using the cameFrom matrix
std::vector<Point> MazeSolver::reconstructPath(const std::vector<std::vector<Point>>& cameFrom, Point current) {
    std::vector<Point> path;
    Point start = maze.getStart(); // The destination of our backwards journey
    
    // Walk backwards until we hit the starting position
    while (current != start) {
        path.push_back(current); // Save the current point
        // --- THE CORE MECHANIC (Read from Right to Left) ---
        // 1. Right side (Read): We look at the 'cameFrom' matrix at our current exact coordinates. 
        //                       This returns the (Y, X) Point of the room we visited previously.
        // 2. Left side (Overwrite): We replace our 'current' variable with that previous Point.
        //                       Effectively, we just teleported one step backwards.
        current = cameFrom[current.y][current.x];
    }
    path.push_back(start);
    //reverse the path to get the correct order
    std::reverse(path.begin(), path.end());
    return path;
}

SearchMetrics MazeSolver::solveBFS() {
    SearchMetrics metrics = {0, 0.0, false, 0};
    int size = maze.getSize();
    Point start = maze.getStart();
    Point rabbitHole = maze.getRabbitHole();
    const auto& grid = maze.getGrid(); // Constant reference for fast, read-only access

    // Setup O(1) memory tracking
    std::vector<std::vector<bool>> visited(size, std::vector<bool>(size, false));
    std::vector<std::vector<Point>> cameFrom(size, std::vector<Point>(size, {-1, -1}));
    
    // BFS core data structure: Queue (FIFO - First In, First Out)
    std::queue<Point> frontier;

    // Start High-Resolution Chronometer
    auto startTime = std::chrono::high_resolution_clock::now();

    frontier.push(start);
    visited[start.y][start.x] = true;

    while (!frontier.empty()) {
        Point current = frontier.front();
        frontier.pop();
        metrics.nodesVisited++;

        // Goal Check
        if (current == rabbitHole) {
            metrics.pathFound = true;
            metrics.path = reconstructPath(cameFrom, current);
            metrics.pathLength = metrics.path.size() - 1;
            break;
        }

        // Expand neighbors
        std::vector<Point> neighbors = maze.getAdjacent(current);
        for (const Point& next : neighbors) {
            // Valid paths are anything that is NOT a solid wall ('1')
            if (!visited[next.y][next.x] && grid[next.y][next.x] != '1') {
                visited[next.y][next.x] = true;
                cameFrom[next.y][next.x] = current; // Save where we came from
                frontier.push(next);
            }
        }
    }

    // Stop Chronometer
    auto endTime = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double, std::milli> duration = endTime - startTime;
    metrics.executionTimeMs = duration.count();

    return metrics;
}

SearchMetrics MazeSolver::solveDFS() {
    SearchMetrics metrics = {0, 0.0, false, 0};
    int size = maze.getSize();
    Point start = maze.getStart();
    Point rabbitHole = maze.getRabbitHole();
    const auto& grid = maze.getGrid();

    std::vector<std::vector<bool>> visited(size, std::vector<bool>(size, false));
    std::vector<std::vector<Point>> cameFrom(size, std::vector<Point>(size, {-1, -1}));
    
    // DFS core data structure: Stack (LIFO - Last In, First Out)
    std::stack<Point> frontier;

    // Start High-Resolution Chronometer
    auto startTime = std::chrono::high_resolution_clock::now();

    frontier.push(start);
    visited[start.y][start.x] = true;

    while (!frontier.empty()) {
        Point current = frontier.top(); // .top() instead of .front()
        frontier.pop();
        metrics.nodesVisited++;

        // Goal Check
        if (current == rabbitHole) {
            metrics.pathFound = true;
            metrics.path = reconstructPath(cameFrom, current);
            metrics.pathLength = metrics.path.size() - 1;
            break;
        }

        // Expand neighbors
        std::vector<Point> neighbors = maze.getAdjacent(current);
        for (const Point& next : neighbors) {
            if (!visited[next.y][next.x] && grid[next.y][next.x] != '1') {
                visited[next.y][next.x] = true;
                cameFrom[next.y][next.x] = current;
                frontier.push(next);
            }
        }
    }

    // Stop Chronometer
    auto endTime = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double, std::milli> duration = endTime - startTime;
    metrics.executionTimeMs = duration.count();

    return metrics;
}

void MazeSolver::runAnalysis() {
    std::cout << "--- Maze Execution Analysis ---" << std::endl;
    
    SearchMetrics bfsMetrics = solveBFS();
    std::cout << "[BFS] Nodes Visited: " << bfsMetrics.nodesVisited 
              << " | Time: " << bfsMetrics.executionTimeMs << " ms"
              << " | Path Length: " << bfsMetrics.pathLength << std::endl;

    SearchMetrics dfsMetrics = solveDFS();
    std::cout << "[DFS] Nodes Visited: " << dfsMetrics.nodesVisited 
              << " | Time: " << dfsMetrics.executionTimeMs << " ms"
              << " | Path Length: " << dfsMetrics.pathLength << std::endl;
}

void MazeSolver::printSolution(const std::vector<Point>& path) {
    if (path.empty()) {
        std::cout << "No path to display." << std::endl;
        return;
    }

    // 1. Get a copy of the original clean grid
    std::vector<std::vector<char>> displayGrid = maze.getGrid();
    int size = maze.getSize();

    // 2. Overlay the path with asterisks '*'
    for (const Point& p : path) {
        // We don't overwrite the Start ('S') or the Rabbit Hole ('2') so they remain visible
        if (displayGrid[p.y][p.x] != 'S' && displayGrid[p.y][p.x] != '2') {
            displayGrid[p.y][p.x] = '*';
        }
    }

    // 3. Print the modified grid
    std::cout << "\n--- Visual Solution ---" << std::endl;
    for (int y = 0; y < size; y++) {
        for (int x = 0; x < size; x++) {
                std::cout << displayGrid[y][x] << " ";
        }
        std::cout << std::endl;
    }
    std::cout << "-----------------------\n" << std::endl;
}