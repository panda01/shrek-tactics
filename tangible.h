#ifndef TANGIBLE_H
#define TANGIBLE_H

#include <allegro5/allegro5.h>
#include <vector>
#include <string>

class Tangible {
    protected:
        ALLEGRO_BITMAP* sprite;
        int move_speed;
        int health;
        
    public:
        Tangible();
        virtual ~Tangible();
        
        // Getters
        int get_move_speed() const;
        int get_health() const;
        
        // Setters
        void set_health(int hp);
        
        // Render the tangible at a given screen position
        virtual void render(float screen_x, float screen_y);
        
        // Set the sprite for this tangible
        void set_sprite(ALLEGRO_BITMAP* spr);
        
        // Get menu options for this tangible
        virtual std::vector<std::string> get_menu_options() const;
};

#endif // TANGIBLE_H

