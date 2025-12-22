/*
* shrub.cpp
*
* Shrub class - represents an obstacle/decoration on the battlefield
*/

#include "shrub.h"

Shrub::Shrub() : Tangible() {
    // Sprite will be set externally after loading
    move_speed = 0; // Shrubs cannot move
    curr_health = 5; // Shrubs have 5 health
    max_health = 5; // Shrubs have 5 max health
    name = "Shrub"; // Default name
}

Shrub::~Shrub() {
    // Base class destructor handles cleanup
}

// Shrub has no menu options (it's not controllable)
std::vector<std::string> Shrub::get_menu_options() const {
    return std::vector<std::string>();
}

