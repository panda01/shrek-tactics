/*
* tangible_hud.cpp
*
* HUD display for showing tangible information (name, health bar)
*/

#include "tangible_hud.h"
#include <string>
#include <allegro5/allegro_ttf.h>

TangibleHud::TangibleHud() {
    x = y = width = height = 0;
    margin = 20;
    padding = 15;
    current_tangible = nullptr;
}

TangibleHud::~TangibleHud() {
    // Don't delete tangible - we don't own it
}

void TangibleHud::set_position(float x_pos, float y_pos, float w, float h) {
    x = x_pos;
    y = y_pos;
    width = w;
    height = h;
}

void TangibleHud::set_tangible(Tangible* tangible) {
    current_tangible = tangible;
}

bool TangibleHud::has_tangible() const {
    return current_tangible != nullptr;
}

float TangibleHud::get_height() const {
    return height;
}

void TangibleHud::render(ALLEGRO_FONT* font) {
    if (!current_tangible || !font) return;
    
    // Draw background
    ALLEGRO_COLOR bg_color = al_map_rgb(30, 30, 30);
    al_draw_filled_rectangle(x, y, x + width, y + height, bg_color);
    
    // Draw border
    ALLEGRO_COLOR border_color = al_map_rgb(128, 128, 128);
    al_draw_rectangle(x, y, x + width, y + height, border_color, 3.0f);
    
    // Draw tangible name
    ALLEGRO_COLOR text_color = al_map_rgb(255, 255, 255);
    al_draw_text(font, text_color, x + padding, y + padding, 0, current_tangible->get_name().c_str());
    
    // Draw health numbers in top-right corner
    int curr_health = current_tangible->get_curr_health();
    int max_health = current_tangible->get_max_health();
    std::string health_text = std::to_string(curr_health) + " / " + std::to_string(max_health);
    al_draw_text(font, text_color, x + width - padding, y + padding, ALLEGRO_ALIGN_RIGHT, health_text.c_str());
    
    // Draw health bar
    float health_bar_x = x + padding;
    float health_bar_y = y + padding + 40; // Below the name
    float health_bar_width = width - (2 * padding);
    float health_bar_height = 15;
    
    // Draw health bar border (completely rounded)
    ALLEGRO_COLOR bar_border_color = al_map_rgb(100, 100, 100);
    float radius = health_bar_height / 2.0f; // Fully rounded
    al_draw_rounded_rectangle(health_bar_x, health_bar_y, 
                              health_bar_x + health_bar_width, 
                              health_bar_y + health_bar_height,
                              radius, radius, bar_border_color, 2.0f);
    
    // Calculate health percentage (already have curr_health and max_health from above)
    float health_percentage = 0.0f;
    
    if (max_health > 0) {
        health_percentage = (float)curr_health / (float)max_health;
        // Clamp between 0 and 1
        if (health_percentage < 0.0f) health_percentage = 0.0f;
        if (health_percentage > 1.0f) health_percentage = 1.0f;
    }
    
    // Determine health bar color based on percentage
    ALLEGRO_COLOR bar_color;
    if (health_percentage >= 0.5f) {
        bar_color = al_map_rgb(0, 200, 0); // Green
    } else if (health_percentage > 0.2f) {
        bar_color = al_map_rgb(255, 255, 0); // Yellow
    } else {
        bar_color = al_map_rgb(255, 0, 0); // Red
    }
    
    // Draw filled health bar (adjusted for border width)
    float fill_width = (health_bar_width - 4) * health_percentage; // -4 for border width
    if (fill_width > 0) {
        al_draw_filled_rounded_rectangle(health_bar_x + 2, health_bar_y + 2,
                                        health_bar_x + 2 + fill_width,
                                        health_bar_y + health_bar_height - 2,
                                        radius - 2, radius - 2, bar_color);
    }
}

