#include "common.h"
#include "structs/hud.h"

extern int hud_init_counter_values(void *);

/* Resets an object's counters and sets its size and limit values, then hands it to the shared setup call. */
void hud_init_counter_short_pal(HudElement *element) {
    element->anim.x_offset = 0;
    element->anim.y_offset = 0;
    element->w = 0x20;
    element->timer = 0x26;
    element->h = 0x20;
    hud_init_counter_values(element);
}


extern int hud_update_counter_element();

/* rac1-decomp src/core/00119D88.c: func_0011CCB0 */
/* Returns its callee's value: retail keeps the frame and calls, and
   2.9-ee would tail-call it (a bare `j`) if it were void. */
int level_call_helper_a_pal(void) {
    return hud_update_counter_element();
}
