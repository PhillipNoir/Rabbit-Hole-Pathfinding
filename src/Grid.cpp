/**
 * @file Grid.cpp
 * @brief Implementation of the Grid class.
 */

#include "Grid.hpp"
#include <random>
#include <iostream>

//Constructor with a member initializer list
//Using a member initializer list is more efficient than assigning values in the constructor body
Grid::Grid(int size) : size(size), start({0, 0}){
    //Initialize the vector with the size, and fill every value with another vector of size, filled with '0'.
    grid.resize(size, std::vector<char>(size, '0'));
    //Set the starting position of the rabbit to (0,0)
    grid[start.y][start.x] = 'S';
    generateRabbitHole();
}

//Generate rabbit hole at a random location
void Grid::generateRabbitHole() {
    //Seed the random number generator with the system's noise
    std::random_device rd;
    //Standard mersenne_twister_engine seeded with rd()
    std::mt19937 gen(rd());
    //Create a uniform distribution from 0 to size-1
    std::uniform_int_distribution<> dis(0, size-1);
    int row, col;
    //Do while loop to generate a random rabbit hole position
    //We do not want the rabbit hole to be at the same position as the starting point
    do {
        row = dis(gen);
        col = dis(gen);
    } while(row == start.y && col == start.x);
    rabbitHole = {col, row};
    grid[row][col] = '2';
}


//Generate the grid with or without walls
void Grid::generateGrid(bool withWalls) {
    // If the grid shouldn't have walls, it remains empty as initialized by the constructor.
    if (!withWalls) return;

    // 1. Fill the grid with solid walls ('1'), protecting the start and rabbit hole.
    for (int y = 0; y < size; y++) {
        for (int x = 0; x < size; x++) {
            Point current = {x, y};
            if (current == start) continue;
            grid[y][x] = '1';
        }
    }

    // 2. Randomness setup (Initialize only once outside the loop to prevent performance drops).
    std::random_device rd;
    std::mt19937 gen(rd());

    // 3. The global frontier for Prim's Algorithm.
    std::vector<Point> frontier;

    // Helper lambda function to cleanly add neighboring walls to the frontier.
    auto addNeighbors = [&](Point p) {
        //Directions used to check the neighbors
        int dx[] = {0, 0, -1, 1}; 
        int dy[] = {-1, 1, 0, 0}; 
        
        for (int i = 0; i < 4; i++) {
            Point neighbor = {p.x + dx[i], p.y + dy[i]};
            
            // Check if the neighbor is within grid boundaries.
            if (neighbor.x >= 0 && neighbor.x < size && neighbor.y >= 0 && neighbor.y < size) {
                // If it is a solid wall, add it to our frontier bag.
                if (grid[neighbor.y][neighbor.x] == '1') {
                    frontier.push_back(neighbor);
                }
            }
        }
    };

    // 4. Begin the excavation from our starting point.
    addNeighbors(start);

    // 5. Prim's expansion loop.
    while (!frontier.empty()) {
        // Pick a random wall from the frontier bag.
        std::uniform_int_distribution<> dis(0, frontier.size() - 1);
        int randomIndex = dis(gen);
        Point wall = frontier[randomIndex];

        // Remove it from the frontier (swap with the last element for O(1) efficiency).
        frontier[randomIndex] = frontier.back();
        frontier.pop_back();

        // Check if we can break this wall.
        // Condition: It must have EXACTLY ONE adjacent path. 
        // If it has more than 1, breaking it would create a cycle (loop).
        int adjacentPaths = 0;
        int dx[] = {0, 0, -1, 1};
        int dy[] = {-1, 1, 0, 0};

        for (int i = 0; i < 4; i++) {
            Point v = {wall.x + dx[i], wall.y + dy[i]};
            
            if (v.x >= 0 && v.x < size && v.y >= 0 && v.y < size) {
                // Check if the adjacent cell is a free path, the start, or the rabbit hole.
                if (grid[v.y][v.x] == '0' || grid[v.y][v.x] == 'S') {
                    adjacentPaths++;
                }
            }
        }

        // If it only touches exactly one path, it's safe to excavate!
        if (adjacentPaths == 1) {
            grid[wall.y][wall.x] = '0'; // Break the wall
            addNeighbors(wall);         // Discover new walls from this new path
        }
    }
    //6. Restore RabbitHole
    grid[rabbitHole.y][rabbitHole.x] = '2';
}

//Print the grid
void Grid::printGrid(){
    //The outer loop travels the rows
    for (int y = 0; y < size; y++) {
        //The inner loop travels the columns
        for (int x = 0; x < size; x++) {
            std::cout << grid[y][x] << " ";
        }
        //Prints a new line after each row
        std::cout << std::endl;
    }
}