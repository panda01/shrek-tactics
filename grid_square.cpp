/*
* grid_square.cpp
*
* Represents a single square in the world grid
*/

#include "grid_square.h"

GridSquare::GridSquare() {
    tangible = nullptr;
    height = 0; // Default height
}

GridSquare::~GridSquare() {
    // Note: We don't delete the tangible here
    // The tangible's lifecycle is managed elsewhere
}

Tangible* GridSquare::get_tangible() const {
    return tangible;
}

int GridSquare::get_height() const {
    return height;
}

void GridSquare::set_tangible(Tangible* t) {
    tangible = t;
}

void GridSquare::set_height(int h) {
    height = h;
}

bool GridSquare::is_empty() const {
    return tangible == nullptr;
}

