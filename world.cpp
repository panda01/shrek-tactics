/*
* world.cpp
*
* This file contains the implementation of the world class.
*
* The world class is responsible for creating and managing the world.
*
*/

#include "world.h"
#include "utils.h"

// Constructor: creates a square world of given dimension (default 15)
World::World(int dimension) {
    ALLEGRO_BITMAP* grass = al_load_bitmap("../assets/grass_small_2.png");
    must_init(grass, "grass");
    
    // Initialize TTF addon for loading custom fonts
    must_init(al_init_ttf_addon(), "ttf addon");
    
    // Load fonts
    menu_font = al_load_ttf_font("../assets/fonts/Times_New_Roman.ttf", 24, 0);
    must_init(menu_font, "menu font");
    
    title_font = al_create_builtin_font();
    must_init(title_font, "title font");
    
    size = dimension;
    grass_tile = nullptr;
    tile_size = 128; // Default tile size, will be updated when grass_tile is set

    y_offset = 40;
    x_offset = 40;
    
    // Initialize selection to center of the world
    selected_row = size / 2;
    selected_col = size / 2;

    // Allocate 2D array of GridSquares
    grid = new GridSquare*[size];
    for (int i = 0; i < size; i++) {
        grid[i] = new GridSquare[size];
    }
}

// Destructor: clean up memory
World::~World() {
    // Clean up grid and tangibles
    for (int i = 0; i < size; i++) {
        // Delete tangibles in this row
        for (int j = 0; j < size; j++) {
            Tangible* tangible = grid[i][j].get_tangible();
            if (tangible) {
                delete tangible;
                grid[i][j].set_tangible(nullptr);
            }
        }
        delete[] grid[i];
    }
    delete[] grid;
    
    // Clean up fonts
    if (menu_font) {
        al_destroy_font(menu_font);
    }
    if (title_font) {
        al_destroy_font(title_font);
    }
}

// Set the grass tile bitmap
void World::set_grass_tile(ALLEGRO_BITMAP* tile) {
    grass_tile = tile;
    if (tile) {
        tile_size = al_get_bitmap_width(tile);
    }
}

// Add a tangible to the world at position (x, y)
// Returns true if added successfully, false if position is occupied
bool World::add_tangible(Tangible* tangible, int x, int y) {
    // Check bounds
    if (x < 0 || x >= size || y < 0 || y >= size) {
        return false;
    }
    
    // Check if position is already occupied using is_empty
    if (!grid[y][x].is_empty()) {
        return false; // Position already has a tangible
    }
    
    // Add tangible to the grid square
    grid[y][x].set_tangible(tangible);
    
    return true;
}

// Get tangible at a specific grid position
Tangible* World::get_tangible_at(int x, int y) const {
    // Check bounds
    if (x < 0 || x >= size || y < 0 || y >= size) {
        return nullptr;
    }
    
    return grid[y][x].get_tangible();
}

// Update menu based on selected tile
void World::update_menu_for_selected_tile() {
    Tangible* tangible = get_tangible_at(selected_col, selected_row);
    if (tangible) {
        std::vector<std::string> options = tangible->get_menu_options();
        if (!options.empty()) {
            menu.set_options(options);
            return;
        }
    }
    // No tangible or no options - clear menu
    menu.set_options(std::vector<std::string>());
}

// Getters for world properties
int World::get_tile_size() const {
    return tile_size;
}

int World::get_x_offset() const {
    return x_offset;
}

int World::get_y_offset() const {
    return y_offset;
}

ALLEGRO_FONT* World::get_title_font() const {
    return title_font;
}

// Render the world using Allegro graphics
void World::render() {
    if (!grass_tile) {
        return; // Can't render without a texture
    }
    
    // Draw each tile in the grid
    for (int row = 0; row < size; row++) {
        for (int col = 0; col < size; col++) {
            float x = x_offset + col * tile_size;
            float y = y_offset + row * tile_size;
            al_draw_bitmap(grass_tile, x, y, 0);
        }
    }
    
    // Draw all tangibles from the grid
    for (int row = 0; row < size; row++) {
        for (int col = 0; col < size; col++) {
            Tangible* tangible = grid[row][col].get_tangible();
            if (tangible) {
                float screen_x = x_offset + col * tile_size;
                float screen_y = y_offset + row * tile_size;
                tangible->render(screen_x, screen_y);
            }
        }
    }
    
    // Draw selection highlight with glowing border effect
    float sel_x = x_offset + selected_col * tile_size;
    float sel_y = y_offset + selected_row * tile_size;
    
    // Draw multiple border rectangles with increasing opacity for glow effect
    int border_layers = 4;
    for (int i = 0; i < border_layers; i++) {
        float inset = i * 4.0f; // Distance from edge (scaled for larger tiles)
        int alpha = 50 + (i * 50); // Opacity increases outward (50, 100, 150, 200)
        float thickness = 4.0f; // Border thickness (doubled for larger tiles)
        
        // Draw each side of the border rectangle
        // Top
        al_draw_filled_rectangle(sel_x + inset, sel_y + inset,
                                sel_x + tile_size - inset, sel_y + inset + thickness,
                                al_map_rgba(255, 255, 0, alpha));
        // Bottom
        al_draw_filled_rectangle(sel_x + inset, sel_y + tile_size - inset - thickness,
                                sel_x + tile_size - inset, sel_y + tile_size - inset,
                                al_map_rgba(255, 255, 0, alpha));
        // Left
        al_draw_filled_rectangle(sel_x + inset, sel_y + inset,
                                sel_x + inset + thickness, sel_y + tile_size - inset,
                                al_map_rgba(255, 255, 0, alpha));
        // Right
        al_draw_filled_rectangle(sel_x + tile_size - inset - thickness, sel_y + inset,
                                sel_x + tile_size - inset, sel_y + tile_size - inset,
                                al_map_rgba(255, 255, 0, alpha));
    }
    
    // Render menu if it has options and font is set
    if (menu.has_options() && menu_font) {
        // Position menu to the right of the world
        float menu_x = x_offset + (size * tile_size) + 40;
        float menu_y = 20;
        float menu_width = 500;
        float menu_height = 2000 - 40; // Screen height minus margins
        
        menu.set_position(menu_x, menu_y, menu_width, menu_height);
        menu.render(menu_font);
    }
}

// Update method (placeholder for future functionality)
void World::tick() {
    // TODO: Implement world update logic
}

// Handle events (returns true if event triggers redraw)
bool World::handle_event(ALLEGRO_EVENT* event) {
    if (event->type == ALLEGRO_EVENT_KEY_DOWN) {
        // If menu is active, let it handle the event
        if (menu.get_active()) {
            std::string selected = menu.handle_event(event);
            if (!selected.empty()) {
                // An option was selected
                if (selected == "Exit") {
                    menu.set_active(false);
                    return true;
                }
                // Handle other menu options here (like "Move")
                // For now, just acknowledge the selection
                return true;
            }
            // Menu handled the event (navigation), request redraw
            return true;
        } else {
            // Normal tile navigation mode
            switch(event->keyboard.keycode) {
                case ALLEGRO_KEY_UP:
                    selected_row--;
                    if (selected_row < 0) {
                        selected_row = size - 1;
                    }
                    update_menu_for_selected_tile();
                    return true;
                case ALLEGRO_KEY_DOWN:
                    selected_row++;
                    if (selected_row >= size) {
                        selected_row = 0;
                    }
                    update_menu_for_selected_tile();
                    return true;
                case ALLEGRO_KEY_LEFT:
                    selected_col--;
                    if (selected_col < 0) {
                        selected_col = size - 1;
                    }
                    update_menu_for_selected_tile();
                    return true;
                case ALLEGRO_KEY_RIGHT:
                    selected_col++;
                    if (selected_col >= size) {
                        selected_col = 0;
                    }
                    update_menu_for_selected_tile();
                    return true;
                case ALLEGRO_KEY_ENTER:
                    // Activate menu if current tile has a tangible with options
                    if (menu.has_options()) {
                        menu.set_active(true);
                        return true;
                    }
                    break;
            }
        }
    }
    return false; // No redraw needed
}
