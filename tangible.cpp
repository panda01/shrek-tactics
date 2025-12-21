/*
* tangible.cpp
*
* Base class for all objects that can exist on the game world grid
*/

#include "tangible.h"

Tangible::Tangible() {
    sprite = nullptr;
    move_speed = 0; // Default: cannot move
    health = 100; // Default health
}

Tangible::~Tangible() {
    // Note: We don't destroy the sprite here as it may be shared
    // The sprite should be managed by whoever loaded it
}

int Tangible::get_move_speed() const {
    return move_speed;
}

int Tangible::get_health() const {
    return health;
}

void Tangible::set_health(int hp) {
    health = hp;
}

void Tangible::set_sprite(ALLEGRO_BITMAP* spr) {
    sprite = spr;
}

void Tangible::render(float screen_x, float screen_y) {
    if (sprite) {
        al_draw_bitmap(sprite, screen_x, screen_y, 0);
    }
}

// Default: no menu options
std::vector<std::string> Tangible::get_menu_options() const {
    return std::vector<std::string>();
}


