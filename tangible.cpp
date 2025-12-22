/*
* tangible.cpp
*
* Base class for all objects that can exist on the game world grid
*/

#include "tangible.h"

Tangible::Tangible() {
    sprite = nullptr;
    move_speed = 0; // Default: cannot move
    curr_health = 0; // Default health
    max_health = 0; // Default max health
    name = "Unnamed"; // Default name
}

Tangible::~Tangible() {
    // Note: We don't destroy the sprite here as it may be shared
    // The sprite should be managed by whoever loaded it
}

int Tangible::get_move_speed() const {
    return move_speed;
}

int Tangible::get_curr_health() const {
    return curr_health;
}

int Tangible::get_max_health() const {
    return max_health;
}

std::string Tangible::get_name() const {
    return name;
}

void Tangible::set_curr_health(int hp) {
    curr_health = hp;
}

void Tangible::set_max_health(int hp) {
    max_health = hp;
}

void Tangible::set_name(const std::string& n) {
    name = n;
}

void Tangible::defend_from_attack(int attack_power) {
    curr_health -= attack_power;
    if (curr_health < 0) {
        curr_health = 0;
    }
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


