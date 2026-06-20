#pragma once

/**
 * @file Grid.hpp
 * @brief Class definition for a NxN 2D grid. This class will generate a grid of values (S for start, 2 for Rabbit Hole, 0 for path, 1 for wall).
 * @author Sergio "Phillip Noir" Gonzalez
 * @date 2026-06-20
 */

#include <vector>

/**
 * @brief Structure to represent a point in the 2D grid.
 * @note We use Row, Column to represent the point in the grid. When we have a geometric point (x, y), we will translate it to (y, x) for the matrix.
 */
struct Point {
    /**
     * @brief The x-coordinate of the point (column).
     */
    int x;
    /**
     * @brief The y-coordinate of the point (row).
     */
    int y;
    /**
     * @brief Overload for the equality operator to compare two points.
     * * @param other The point to compare.
     * @return true if the points are equal, false otherwise.
     */
    bool operator==(const Point& other) const { return x == other.x && y == other.y;}
    /**
     * @brief Overload for the inequality operator.
     * * @param other The point to compare.
     * @return true if the points are not equal, false otherwise.
     */
    bool operator!=(const Point& other) const { return !(*this == other); }
};

/**
 * @brief Class definition for a NxN 2D grid.
 */
class Grid {
    private:
        /**
         * @brief The side length of the grid, size x size.
         */
        int size;
        /**
         * @brief The 2D grid represented as a vector of vectors.
         */
        std::vector<std::vector<char>> grid;
        /**
         * @brief The starting position of the rabbit (Always 0,0).
         */
        Point start;
        /**
         * @brief The position of the rabbit hole (randomly generated).
         */
        Point rabbitHole;

        /**
         * @brief Generates a random rabbit hole position.
         */
        void generateRabbitHole();

    public:
        /**
         * @brief Default constructor for the Grid class.
         * * @param size The side length of the grid, size x size.
         */
        explicit Grid(int size);

        /**
         * @brief Generates a random grid with or without walls.
         * * @param withWalls A boolean indicating whether to generate walls in the grid.
         */
        void generateGrid(bool withWalls);

        /**
         * @brief Prints the grid to the console.
         */
        void printGrid();

        /**
         * @brief Getter for the dimension size x size
         * * @return The size of the grid.
         */
        int getSize() const { return size; }
        
        /**
         * @brief Getter for the start position
         * * @return The starting position of the rabbit.
         */
        Point getStart() const { return start; }
        
        /**
         * @brief Getter for the rabbit hole position
         * * @return The position of the rabbit hole.
         */
        Point getRabbitHole() const { return rabbitHole; }
        
        /**
         * @brief Getter for the grid
         * * @return The grid.
         */
        const std::vector<std::vector<char>>& getGrid() const { return grid; }

        /**
         * @brief Gets the adjacent points to a given point within the grid limits.
         * @param p The point to get the adjacent points of.
         * @return A vector of points adjacent to the given point.
         */
        std::vector<Point> getAdjacent(const Point& p) const { 
            std::vector<Point> adj;
            int dx[] = {0, 0, -1, 1}; 
            int dy[] = {-1, 1, 0, 0}; 
            
            for (int i = 0; i < 4; i++) {
                Point neighbor = {p.x + dx[i], p.y + dy[i]};
                // Ensure the neighbor is inside the boundaries
                if (neighbor.x >= 0 && neighbor.x < size && neighbor.y >= 0 && neighbor.y < size) {
                    adj.push_back(neighbor);
                }
            }
            return adj; 
        }
};