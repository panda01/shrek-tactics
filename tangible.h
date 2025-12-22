#ifndef TANGIBLE_H
#define TANGIBLE_H

#include <allegro5/allegro5.h>
#include <vector>
#include <string>

class Tangible {
    protected:
        ALLEGRO_BITMAP* sprite;
        int move_speed;
        int curr_health;
        int max_health;
        std::string name;
        
    public:
        Tangible();
        virtual ~Tangible();
        
        // Getters
        int get_move_speed() const;
        int get_curr_health() const;
        int get_max_health() const;
        std::string get_name() const;
        
        // Setters
        void set_curr_health(int hp);
        void set_max_health(int hp);
        void set_name(const std::string& n);
        
        // Combat
        void defend_from_attack(int attack_power);
        
        // Render the tangible at a given screen position
        virtual void render(float screen_x, float screen_y);
        
        // Set the sprite for this tangible
        void set_sprite(ALLEGRO_BITMAP* spr);
        
        // Get menu options for this tangible
        virtual std::vector<std::string> get_menu_options() const;
};

#endif // TANGIBLE_H

