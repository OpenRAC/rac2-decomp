#include "common.h"
#include "game/render.h"
extern void DrawMapOverlay(int, unsigned long long);

/* Sets two draw states, makes one more draw setup call, and returns 8. */
int map_draw_screen_overlay(void)
{
    VU1_addGSregister(66, 68);
    VU1_addGSregister(71, 11);
    DrawMapOverlay(1, 0);
    return 8;
}
