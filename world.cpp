/*
* world.cpp
*
* This file contains the implementation of the world class.
*
* The world class is responsible for creating and managing the world.
*
*/

#include "world.h"
#include <iostream>

// Constructor: creates a square world of given dimension (default 15)
World::World(int dimension) {
    size = dimension;
    
    // Allocate 2D array
    grid = new int*[size];
    for (int i = 0; i < size; i++) {
        grid[i] = new int[size];
        // Initialize all tiles to 0 (empty)
        for (int j = 0; j < size; j++) {
            grid[i][j] = 0;
        }
    }
}

// Destructor: clean up memory
World::~World() {
    for (int i = 0; i < size; i++) {
        delete[] grid[i];
    }
    delete[] grid;
}

// Render the world with ASCII border
void World::render() {
    // Top border
    std::cout << "+";
    for (int i = 0; i < size * 2 - 1; i++) {
        std::cout << "-";
    }
    std::cout << "+" << std::endl;
    
    // Render each row
    for (int i = 0; i < size; i++) {
        std::cout << "|";
        for (int j = 0; j < size; j++) {
            std::cout << grid[i][j];
            if (j < size - 1) {
                std::cout << " ";
            }
        }
        std::cout << "|" << std::endl;
    }
    
    // Bottom border
    std::cout << "+";
    for (int i = 0; i < size * 2 - 1; i++) {
        std::cout << "-";
    }
    std::cout << "+" << std::endl;
}

// Update method (placeholder for future functionality)
void World::tick() {
    // TODO: Implement world update logic
}
