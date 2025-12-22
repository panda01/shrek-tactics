#ifndef WORLD_H
#define WORLD_H

#include <allegro5/allegro5.h>
#include <allegro5/allegro_primitives.h>
#include <allegro5/allegro_font.h>
#include <allegro5/allegro_ttf.h>
#include <vector>
#include "tangible.h"
#include "grid_square.h"
#include "menu.h"
#include "tangible_hud.h"

enum WorldMode {
    SELECTION_MODE,
    MENU_MODE,
    MOVE_MODE,
    ATTACK_MODE
};

class World {
    private:
        GridSquare** grid;
        int size;
        ALLEGRO_BITMAP* grass_tile;
        int tile_size;
        int y_offset;
        int x_offset;
        int selected_row;
        int selected_col;
        Menu menu;
        TangibleHud tangible_hud;
        ALLEGRO_FONT* menu_font;
        ALLEGRO_FONT* title_font;
        
        // World state
        WorldMode current_mode;
        int move_source_x;
        int move_source_y;
        std::vector<std::pair<int, int>> valid_move_positions;
        int attack_source_x;
        int attack_source_y;
        std::vector<std::pair<int, int>> valid_attack_positions;
        
        Tangible* get_tangible_at(int x, int y) const;
        void update_menu_for_selected_tile();
        void calculate_valid_moves(int source_x, int source_y, int move_speed);
        bool is_valid_move_position(int x, int y) const;
        void execute_move(int dest_x, int dest_y);
        void cancel_move_mode();
        void calculate_valid_attacks(int source_x, int source_y);
        bool is_valid_attack_position(int x, int y) const;
        void execute_attack(int dest_x, int dest_y);
        void cancel_attack_mode();
        void handle_navigation(int keycode);
        
    public:
        World(int dimension = 15);
        ~World();
        void set_grass_tile(ALLEGRO_BITMAP* tile);
        bool add_tangible(Tangible* tangible, int x, int y);
        void render();
        void tick();
        bool handle_event(ALLEGRO_EVENT* event);
        int get_tile_size() const;
        int get_x_offset() const;
        int get_y_offset() const;
        ALLEGRO_FONT* get_title_font() const;
        WorldMode get_current_mode() const;
};

#endif // WORLD_H

