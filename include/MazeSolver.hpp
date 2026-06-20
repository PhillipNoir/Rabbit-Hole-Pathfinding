#pragma once

/**
 * @file MazeSolver.hpp
 * @brief Class definition for a MazeSolver.
 * @author Sergio "Phillip Noir" Gonzalez
 * @date 2026-06-20
 */

#include "Grid.hpp"
#include <vector>
#include <chrono>

/**
* @brief Structure to hold the metrics of a search algorithm.
*/
struct SearchMetrics {
    /**
     * @brief The number of nodes visited during the search.
     */
    int nodesVisited;
    /**
     * @brief The time it took to complete the search in milliseconds.
     */
    double executionTimeMs;
    /**
     * @brief Whether a path was found.
     */
    bool pathFound;
    /**
     * @brief The length of the path found.
     */
    int pathLength;
    /**
     * @brief The path found.
     */
    std::vector<Point> path;
};

/**
 * @brief Class definition for a MazeSolver.
 */
class MazeSolver{
    private:
        /**
         * @brief The grid to be solved.
         */
        Grid maze;

        /**
        * @brief Traces back the shortest path from the goal to the start using the cameFrom matrix.
        * * @note Think of 'cameFrom' NOT as a historical timeline, but as a grid of sticky notes left on the floor.
        * Every time the algorithm entered a new room, it left a note saying: "I arrived here from room [Y][X]".
        * This function simply reads those notes and walks backwards.
        * * @param cameFrom A 2D matrix containing the coordinates of the parent cell for every visited cell.
        * @param current The starting point for the reconstruction (usually the Goal / Rabbit Hole).
        * @return The total length of the reconstructed path (number of steps).
        */
        std::vector<Point> reconstructPath(const std::vector<std::vector<Point>>& cameFrom, Point current);
    
    public:
        /**
         * @brief Constructor for the MazeSolver class.
         * @param generatedMaze The grid to be solved.
         */
        explicit MazeSolver(const Grid& generatedMaze) : maze(generatedMaze){};

        /**
         * @brief Solves the maze using Breadth-First Search.
         * @return The metrics of the search.
         */
        SearchMetrics solveBFS();
        
        /**
         * @brief Solves the maze using Depth-First Search.
         * @return The metrics of the search.
         */
        SearchMetrics solveDFS();

        /**
         * @brief Runs both search algorithms and prints their metrics to the console.
         */
        void runAnalysis();

        /**
         * @brief Visually prints the maze with the discovered path overlaid.
         * @param path The vector of points representing the solution path.
         */
        void printSolution(const std::vector<Point>& path);

};