#include <allegro5/allegro5.h>
#include <allegro5/allegro_font.h>
#include <allegro5/allegro_image.h>
#include <allegro5/allegro_primitives.h>
#include <stdbool.h>
#include "world.h"
#include "soldier.h"
#include "shrub.h"
#include "utils.h"

int main(int argc, char** argv)
{
    must_init(al_init(), "allegro");
    
    must_init(al_install_keyboard(), "keyboard");

    ALLEGRO_TIMER* timer = al_create_timer(1.0 / 30.0);
    must_init(timer, "timer");

    ALLEGRO_EVENT_QUEUE* queue = al_create_event_queue();
    must_init(queue, "event queue");

    ALLEGRO_DISPLAY* disp = al_create_display(2480, 1960);
    must_init(disp, "display");

    must_init(al_init_image_addon(), "image addon");
    must_init(al_init_primitives_addon(), "primitives addon");
    
    // Enable alpha blending for transparency support
    al_set_blender(ALLEGRO_ADD, ALLEGRO_ALPHA, ALLEGRO_INVERSE_ALPHA);

    ALLEGRO_BITMAP* grass = al_load_bitmap("../assets/grass_small_2.png");
    must_init(grass, "grass");

    ALLEGRO_BITMAP* man_sprite = al_load_bitmap("../assets/man_small.png");
    must_init(man_sprite, "man sprite");
    
    ALLEGRO_BITMAP* shrub_sprite = al_load_bitmap("../assets/schrub.png");
    must_init(shrub_sprite, "shrub sprite");

    // Create world and set its grass tile
    World world(15);
    world.set_grass_tile(grass);

    // Create a soldier and add it to the top left corner (0, 0)
    Soldier* soldier = new Soldier();
    soldier->set_sprite(man_sprite);
    soldier->set_name("Soldier 1");
    if (!world.add_tangible(soldier, 0, 0)) {
        printf("Failed to add soldier to world at (0, 0)\n");
        delete soldier;
    }
    
    // Create a second soldier and add it to the middle of the board (7, 7)
    Soldier* soldier2 = new Soldier();
    soldier2->set_sprite(man_sprite);
    soldier2->set_name("Soldier 2");
    if (!world.add_tangible(soldier2, 7, 7)) {
        printf("Failed to add soldier 2 to world at (7, 7)\n");
        delete soldier2;
    }
    
    // Create 3 shrubs in a horizontal line in the second row (row 1)
    for (int i = 0; i < 3; i++) {
        Shrub* shrub = new Shrub();
        shrub->set_sprite(shrub_sprite);
        shrub->set_name("Shrub");
        if (!world.add_tangible(shrub, 5 + i, 1)) { // Positions (5,1), (6,1), (7,1)
            printf("Failed to add shrub to world at (%d, 1)\n", 5 + i);
            delete shrub;
        }
    }

    al_register_event_source(queue, al_get_keyboard_event_source());
    al_register_event_source(queue, al_get_display_event_source(disp));
    al_register_event_source(queue, al_get_timer_event_source(timer));

    bool done = false;
    bool redraw = true;
    ALLEGRO_EVENT event;

    al_start_timer(timer);
    while(1)
    {
        al_wait_for_event(queue, &event);

        switch(event.type)
        {
            case ALLEGRO_EVENT_TIMER:
                redraw = true;
                break;
            case ALLEGRO_EVENT_KEY_DOWN:
                if(event.keyboard.keycode == ALLEGRO_KEY_ESCAPE && world.get_current_mode() == SELECTION_MODE) {
                    done = true;
                } else {
                    // Let world handle the event
                    if(world.handle_event(&event)) {
                        redraw = true;
                    }
                }
                break;
            case ALLEGRO_EVENT_DISPLAY_CLOSE:
                done = true;
                break;
        }

        if(done)
        {
            break;
        }

        if(redraw && al_is_event_queue_empty(queue))
        {
            al_clear_to_color(al_map_rgb(0, 0, 0));
            
            // Let the world render itself
            world.render();
            
            al_draw_text(world.get_title_font(), al_map_rgb(255, 255, 255), 0, 0, 0, "Shrek Tactics!");
            al_flip_display();

            redraw = false;
        }
    }

    al_destroy_display(disp);
    al_destroy_timer(timer);
    al_destroy_event_queue(queue);
    al_destroy_bitmap(grass);
    al_destroy_bitmap(man_sprite);
    al_destroy_bitmap(shrub_sprite);

    return 0;
}