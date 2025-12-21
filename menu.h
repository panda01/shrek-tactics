#ifndef MENU_H
#define MENU_H

#include <allegro5/allegro5.h>
#include <allegro5/allegro_font.h>
#include <allegro5/allegro_primitives.h>
#include <vector>
#include <string>

class Menu {
    private:
        std::vector<std::string> options;
        int selected_index;
        bool is_active;
        float x, y, width, height;
        int margin;
        int padding;
        
    public:
        Menu();
        ~Menu();
        
        void set_options(const std::vector<std::string>& opts);
        void set_position(float x_pos, float y_pos, float w, float h);
        void set_active(bool active);
        bool get_active() const;
        void move_selection_up();
        void move_selection_down();
        std::string get_selected_option() const;
        int get_selected_index() const;
        void render(ALLEGRO_FONT* font);
        bool has_options() const;
        std::string handle_event(ALLEGRO_EVENT* event);
};

#endif // MENU_H

