#pragma once

/**
 * @file Menu.hpp
 * @brief Class definition for the interactive interactive console menu.
 * @author Sergio "Phillip Noir" Gonzalez
 * @date 2026-06-20
 */

#include "Grid.hpp"
#include "MazeSolver.hpp"

class Menu {
    private:
        /**
         * @brief Clears the console screen (cross-platform approach).
         */
        void clearScreen() const;

        /**
         * @brief Safely asks the user for the maze dimension.
         * @return An integer representing the N x N size of the maze (minimum 5).
         */
        int promptForSize() const;

        /**
         * @brief Prints a formatted box with the execution metrics.
         * @param name The name of the algorithm (e.g., "BFS").
         * @param metrics The SearchMetrics struct returned by the solver.
         */
        void printMetrics(const std::string& name, const SearchMetrics& metrics) const;

    public:
        /**
         * @brief Default constructor.
         */
        Menu() = default;

        /**
         * @brief Starts the interactive application loop.
         */
        void run();
};