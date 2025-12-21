#ifndef WORLD_H
#define WORLD_H

#include <allegro5/allegro5.h>
#include <allegro5/allegro_primitives.h>
#include <allegro5/allegro_font.h>
#include <allegro5/allegro_ttf.h>
#include "tangible.h"
#include "grid_square.h"
#include "menu.h"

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
        ALLEGRO_FONT* menu_font;
        ALLEGRO_FONT* title_font;
        
        Tangible* get_tangible_at(int x, int y) const;
        void update_menu_for_selected_tile();
        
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
};

#endif // WORLD_H

