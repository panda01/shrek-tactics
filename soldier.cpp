/*
* soldier.cpp
*
* Soldier class - represents a soldier unit on the battlefield
*/

#include "soldier.h"

Soldier::Soldier() : Tangible() {
    // Sprite will be set externally after loading
    move_speed = 3; // Soldiers can move 3 tiles
    curr_health = 100; // Soldiers start with 100 health
    max_health = 100; // Soldiers have 100 max health
    attack_power = 10; // Soldiers have 10 attack power
    name = "Unnamed Soldier"; // Default name, can be overridden
}

Soldier::~Soldier() {
    // Base class destructor handles cleanup
}

// Soldier menu options
std::vector<std::string> Soldier::get_menu_options() const {
    std::vector<std::string> options;
    options.push_back("Move");
    options.push_back("Attack");
    options.push_back("Exit");
    return options;
}

int Soldier::get_attack_power() const {
    return attack_power;
}