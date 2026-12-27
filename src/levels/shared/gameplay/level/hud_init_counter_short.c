#include "common.h"
#include "structs/hud.h"

extern int hud_init_counter_values(HudElement *);

/* Sets up a 32 by 32 number counter that shows for 40 frames. */
void hud_init_counter_short(HudElement *element) {
    element->anim.x_offset = 0;
    element->anim.y_offset = 0;
    element->w = 32;
    element->timer = 40;
    element->h = 32;
    hud_init_counter_values(element);
}
