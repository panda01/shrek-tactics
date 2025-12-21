/*
* menu.cpp
*
* Menu system for interacting with tangibles
*/

#include "menu.h"

Menu::Menu() {
    selected_index = 0;
    is_active = false;
    margin = 20;
    padding = 15;
    x = y = width = height = 0;
}

Menu::~Menu() {
}

void Menu::set_options(const std::vector<std::string>& opts) {
    options = opts;
    selected_index = 0;
}

void Menu::set_position(float x_pos, float y_pos, float w, float h) {
    x = x_pos;
    y = y_pos;
    width = w;
    height = h;
}

void Menu::set_active(bool active) {
    is_active = active;
    if (active && selected_index >= (int)options.size()) {
        selected_index = 0;
    }
}

bool Menu::get_active() const {
    return is_active;
}

void Menu::move_selection_up() {
    if (options.empty()) return;
    selected_index--;
    if (selected_index < 0) {
        selected_index = options.size() - 1;
    }
}

void Menu::move_selection_down() {
    if (options.empty()) return;
    selected_index++;
    if (selected_index >= (int)options.size()) {
        selected_index = 0;
    }
}

std::string Menu::get_selected_option() const {
    if (selected_index >= 0 && selected_index < (int)options.size()) {
        return options[selected_index];
    }
    return "";
}

int Menu::get_selected_index() const {
    return selected_index;
}

bool Menu::has_options() const {
    return !options.empty();
}

void Menu::render(ALLEGRO_FONT* font) {
    if (options.empty()) return;
    
    // Draw background
    ALLEGRO_COLOR bg_color = is_active ? al_map_rgb(40, 40, 40) : al_map_rgb(30, 30, 30);
    al_draw_filled_rectangle(x, y, x + width, y + height, bg_color);
    
    // Draw border
    ALLEGRO_COLOR border_color = al_map_rgb(128, 128, 128);
    al_draw_rectangle(x, y, x + width, y + height, border_color, 3.0f);
    
    // Draw title
    ALLEGRO_COLOR title_color = al_map_rgb(255, 255, 255);
    al_draw_text(font, title_color, x + padding, y + padding, 0, "ACTIONS");
    
    // Draw options
    float option_y = y + padding + 40;
    for (size_t i = 0; i < options.size(); i++) {
        ALLEGRO_COLOR text_color;
        if ((int)i == selected_index && is_active) {
            // Highlight selected option when menu is active
            al_draw_filled_rectangle(x + padding, option_y - 5,
                                    x + width - padding, option_y + 25,
                                    al_map_rgb(100, 100, 0));
            text_color = al_map_rgb(255, 255, 0);
        } else if ((int)i == selected_index) {
            // Selected but not active
            text_color = al_map_rgb(200, 200, 200);
        } else {
            text_color = al_map_rgb(150, 150, 150);
        }
        
        al_draw_text(font, text_color, x + padding + 10, option_y, 0, options[i].c_str());
        option_y += 40;
    }
}

// Handle keyboard events when menu is active
// Returns selected option name if an option was chosen, empty string otherwise
std::string Menu::handle_event(ALLEGRO_EVENT* event) {
    if (!is_active || event->type != ALLEGRO_EVENT_KEY_DOWN) {
        return "";
    }
    
    switch(event->keyboard.keycode) {
        case ALLEGRO_KEY_UP:
            move_selection_up();
            break;
        case ALLEGRO_KEY_DOWN:
            move_selection_down();
            break;
        case ALLEGRO_KEY_ENTER:
            return get_selected_option();
    }
    
    return "";
}

