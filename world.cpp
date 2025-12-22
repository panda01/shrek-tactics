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
#include "soldier.h"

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

    y_offset = 20;
    x_offset = 20;
    
    // Initialize selection to center of the world
    selected_row = size / 2;
    selected_col = size / 2;
    
    // Initialize world state
    current_mode = SELECTION_MODE;
    move_source_x = -1;
    move_source_y = -1;
    attack_source_x = -1;
    attack_source_y = -1;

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
        tangible_hud.set_tangible(tangible);
        if (!options.empty()) {
            menu.set_options(options);
        }
    } else {
        // No tangible or no options - clear menu and hud
        menu.set_options(std::vector<std::string>());
        tangible_hud.set_tangible(nullptr);
    }
}

// Calculate valid move positions using BFS (Manhattan distance, avoiding occupied squares)
void World::calculate_valid_moves(int source_x, int source_y, int move_speed) {
    valid_move_positions.clear();
    
    // Use BFS to find all reachable positions within move_speed
    // This ensures we can't move through occupied squares
    std::vector<std::vector<bool>> visited(size, std::vector<bool>(size, false));
    std::vector<std::vector<int>> distance(size, std::vector<int>(size, -1));
    
    // Queue for BFS: stores pairs of (x, y) coordinates
    std::vector<std::pair<int, int>> queue;
    int front = 0;
    
    // Start from source position
    queue.push_back(std::make_pair(source_x, source_y));
    visited[source_y][source_x] = true;
    distance[source_y][source_x] = 0;
    
    // Direction vectors for 4-directional movement (up, down, left, right)
    int dx[] = {0, 0, -1, 1};
    int dy[] = {-1, 1, 0, 0};
    
    while (front < (int)queue.size()) {
        std::pair<int, int> current = queue[front++];
        int curr_x = current.first;
        int curr_y = current.second;
        int curr_dist = distance[curr_y][curr_x];
        
        // If we've reached max distance, don't explore further from this node
        if (curr_dist >= move_speed) {
            continue;
        }
        
        // Explore all 4 adjacent squares
        for (int i = 0; i < 4; i++) {
            int next_x = curr_x + dx[i];
            int next_y = curr_y + dy[i];
            
            // Check bounds
            if (next_x < 0 || next_x >= size || next_y < 0 || next_y >= size) {
                continue;
            }
            
            // Skip if already visited
            if (visited[next_y][next_x]) {
                continue;
            }
            
            // Check if destination is empty
            if (grid[next_y][next_x].is_empty()) {
                visited[next_y][next_x] = true;
                distance[next_y][next_x] = curr_dist + 1;
                queue.push_back(std::make_pair(next_x, next_y));
                valid_move_positions.push_back(std::make_pair(next_x, next_y));
            }
            // If occupied, mark as visited but don't add to queue (can't move through it)
            else {
                visited[next_y][next_x] = true;
            }
        }
    }
}

// Check if a position is in the valid move list
bool World::is_valid_move_position(int x, int y) const {
    for (const auto& pos : valid_move_positions) {
        if (pos.first == x && pos.second == y) {
            return true;
        }
    }
    return false;
}

// Execute a move from source to destination
void World::execute_move(int dest_x, int dest_y) {
    Tangible* tangible = grid[move_source_y][move_source_x].get_tangible();
    if (tangible) {
        // Move the tangible
        grid[move_source_y][move_source_x].set_tangible(nullptr);
        grid[dest_y][dest_x].set_tangible(tangible);
        
        // Update selection to new position
        selected_col = dest_x;
        selected_row = dest_y;
    }
    
    // Exit move mode
    cancel_move_mode();
}

// Cancel move mode and return to normal
void World::cancel_move_mode() {
    current_mode = SELECTION_MODE;
    move_source_x = -1;
    move_source_y = -1;
    valid_move_positions.clear();
    update_menu_for_selected_tile();
}

// Calculate valid attack positions (all adjacent tiles with tangibles)
void World::calculate_valid_attacks(int source_x, int source_y) {
    valid_attack_positions.clear();
    
    // Check all 4 adjacent positions (up, down, left, right)
    int adjacent_offsets[4][2] = {
        {0, -1},  // Up
        {0, 1},   // Down
        {-1, 0},  // Left
        {1, 0}    // Right
    };
    
    for (int i = 0; i < 4; i++) {
        int check_x = source_x + adjacent_offsets[i][0];
        int check_y = source_y + adjacent_offsets[i][1];
        
        // Check bounds
        if (check_x < 0 || check_x >= size || check_y < 0 || check_y >= size) {
            continue;
        }
        
        // Check if this position has a tangible
        if (!grid[check_y][check_x].is_empty()) {
            valid_attack_positions.push_back(std::make_pair(check_x, check_y));
        }
    }
}

// Check if a position is in the valid attack list
bool World::is_valid_attack_position(int x, int y) const {
    for (const auto& pos : valid_attack_positions) {
        if (pos.first == x && pos.second == y) {
            return true;
        }
    }
    return false;
}

// Execute an attack from source to destination
void World::execute_attack(int dest_x, int dest_y) {
    Tangible* attacker = grid[attack_source_y][attack_source_x].get_tangible();
    Tangible* defender = grid[dest_y][dest_x].get_tangible();
    
    if (attacker && defender) {
        // Get attack power from attacker (need to cast to Soldier to access attack_power)
        Soldier* soldier_attacker = dynamic_cast<Soldier*>(attacker);
        if (soldier_attacker) {
            int attack_power = soldier_attacker->get_attack_power();
            defender->defend_from_attack(attack_power);
        }
    }
    
    // Exit attack mode
    cancel_attack_mode();
}

// Cancel attack mode and return to normal
void World::cancel_attack_mode() {
    current_mode = SELECTION_MODE;
    attack_source_x = -1;
    attack_source_y = -1;
    valid_attack_positions.clear();
    update_menu_for_selected_tile();
}

// Handle navigation with optional wrapping
void World::handle_navigation(int keycode) {
    switch(keycode) {
        case ALLEGRO_KEY_UP:
            selected_row--;
            if (selected_row < 0) {
                selected_row = size - 1;
            }
            break;
        case ALLEGRO_KEY_DOWN:
            selected_row++;
            if (selected_row >= size) {
                selected_row = 0;
            }
            break;
        case ALLEGRO_KEY_LEFT:
            selected_col--;
            if (selected_col < 0) {
                selected_col = size - 1;
            }
            break;
        case ALLEGRO_KEY_RIGHT:
            selected_col++;
            if (selected_col >= size) {
                selected_col = 0;
            }
            break;
    }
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

WorldMode World::get_current_mode() const {
    return current_mode;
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
    
    // Draw valid move positions if in move mode
    if (current_mode == MOVE_MODE) {
        for (const auto& pos : valid_move_positions) {
            float x = x_offset + pos.first * tile_size;
            float y = y_offset + pos.second * tile_size;
            al_draw_filled_rectangle(x, y, x + tile_size, y + tile_size,
                                    al_map_rgba(0, 150, 255, 51)); // Light blue with 20% opacity
        }
    }
    
    // Draw valid attack positions if in attack mode
    if (current_mode == ATTACK_MODE) {
        for (const auto& pos : valid_attack_positions) {
            float x = x_offset + pos.first * tile_size;
            float y = y_offset + pos.second * tile_size;
            al_draw_filled_rectangle(x, y, x + tile_size, y + tile_size,
                                    al_map_rgba(255, 0, 0, 51)); // Light red with 20% opacity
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

    // Check if menu font is set
    // if not cancel since we can't render the menu
    if (!menu_font) {
        return;
    }

    float panel_x = x_offset + (size * tile_size) + 20; // 20px spacing from grid
    float panel_margin = 20; // Same as menu margin

    // Menu settings (positioned at top)
    float menu_y = 20;
    float menu_height = 400; // Adjusted menu height
    float hud_y = menu_y + menu_height + panel_margin;
    
    // Position elements to the right of the world
    float panel_width = 500;

    // Tangible HUD settings (positioned below menu)
    float hud_height = 300;

    // Render menu if it has options and font is set
    if (menu.has_options()) {
        // Position and render menu
        menu.set_position(panel_x, menu_y, panel_width, menu_height);
        
        // Set menu visual state based on mode
        if (current_mode == MENU_MODE || current_mode == MOVE_MODE || current_mode == ATTACK_MODE) {
            menu.set_active(true);
        } else {
            menu.set_active(false);
        }
        
        menu.render(menu_font);
        
    }
    // Render tangible HUD if there's a tangible (below menu)
    if (tangible_hud.has_tangible()) {
        tangible_hud.set_position(panel_x, hud_y, panel_width, hud_height);
        tangible_hud.render(menu_font);
    }
}

// Update method (placeholder for future functionality)
void World::tick() {
    // TODO: Implement world update logic
}

// Handle events (returns true if event triggers redraw)
bool World::handle_event(ALLEGRO_EVENT* event) {
    if (event->type == ALLEGRO_EVENT_KEY_DOWN) {
        switch (current_mode) {
            case MENU_MODE:
                {
                    std::string selected = menu.handle_event(event);
                    if (!selected.empty()) {
                        // An option was selected
                        if (selected == "Exit") {
                            current_mode = SELECTION_MODE;
                            return true;
                        }
                        else if (selected == "Move") {
                            // Enter move mode
                            Tangible* tangible = get_tangible_at(selected_col, selected_row);
                            if (tangible) {
                                current_mode = MOVE_MODE;
                                move_source_x = selected_col;
                                move_source_y = selected_row;
                                calculate_valid_moves(selected_col, selected_row, tangible->get_move_speed());
                            }
                            return true;
                        }
                        else if (selected == "Attack") {
                            // Enter attack mode
                            Tangible* tangible = get_tangible_at(selected_col, selected_row);
                            if (tangible) {
                                current_mode = ATTACK_MODE;
                                attack_source_x = selected_col;
                                attack_source_y = selected_row;
                                calculate_valid_attacks(selected_col, selected_row);
                            }
                            return true;
                        }
                        return true;
                    }
                    // Menu handled the event (navigation), request redraw
                    return true;
                }
                
            case MOVE_MODE:
                switch(event->keyboard.keycode) {
                    case ALLEGRO_KEY_UP:
                    case ALLEGRO_KEY_DOWN:
                    case ALLEGRO_KEY_LEFT:
                    case ALLEGRO_KEY_RIGHT:
                        handle_navigation(event->keyboard.keycode);
                        return true;
                    case ALLEGRO_KEY_ENTER:
                        // Execute move if position is valid
                        if (is_valid_move_position(selected_col, selected_row)) {
                            execute_move(selected_col, selected_row);
                            return true;
                        }
                        break;
                    case ALLEGRO_KEY_ESCAPE:
                        // Cancel move mode
                        cancel_move_mode();
                        return true;
                }
                break;
                
            case ATTACK_MODE:
                switch(event->keyboard.keycode) {
                    case ALLEGRO_KEY_UP:
                    case ALLEGRO_KEY_DOWN:
                    case ALLEGRO_KEY_LEFT:
                    case ALLEGRO_KEY_RIGHT:
                        handle_navigation(event->keyboard.keycode);
                        return true;
                    case ALLEGRO_KEY_ENTER:
                        // Execute attack if position is valid
                        if (is_valid_attack_position(selected_col, selected_row)) {
                            execute_attack(selected_col, selected_row);
                            return true;
                        }
                        break;
                    case ALLEGRO_KEY_ESCAPE:
                        // Cancel attack mode
                        cancel_attack_mode();
                        return true;
                }
                break;
                
            case SELECTION_MODE:
                switch(event->keyboard.keycode) {
                    case ALLEGRO_KEY_UP:
                    case ALLEGRO_KEY_DOWN:
                    case ALLEGRO_KEY_LEFT:
                    case ALLEGRO_KEY_RIGHT:
                        handle_navigation(event->keyboard.keycode);
                        update_menu_for_selected_tile();
                        return true;
                    case ALLEGRO_KEY_ENTER:
                        // Activate menu if current tile has a tangible with options
                        if (menu.has_options()) {
                            current_mode = MENU_MODE;
                            return true;
                        }
                        break;
                }
                break;
        }
    }
    return false; // No redraw needed
}
