#ifndef TANGIBLE_HUD_H
#define TANGIBLE_HUD_H

#include <allegro5/allegro5.h>
#include <allegro5/allegro_font.h>
#include <allegro5/allegro_primitives.h>
#include "tangible.h"

class TangibleHud {
    private:
        float x, y, width, height;
        int margin;
        int padding;
        Tangible* current_tangible;
        
    public:
        TangibleHud();
        ~TangibleHud();
        
        void set_position(float x_pos, float y_pos, float w, float h);
        void set_tangible(Tangible* tangible);
        void render(ALLEGRO_FONT* font);
        bool has_tangible() const;
        float get_height() const;
};

#endif // TANGIBLE_HUD_H

