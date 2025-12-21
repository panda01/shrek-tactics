#ifndef GRID_SQUARE_H
#define GRID_SQUARE_H

#include "tangible.h"

class GridSquare {
    private:
        Tangible* tangible;
        int height;
        
    public:
        GridSquare();
        ~GridSquare();
        
        // Getters
        Tangible* get_tangible() const;
        int get_height() const;
        
        // Setters
        void set_tangible(Tangible* t);
        void set_height(int h);
        
        // Check if square is empty (no tangible)
        bool is_empty() const;
};

#endif // GRID_SQUARE_H

