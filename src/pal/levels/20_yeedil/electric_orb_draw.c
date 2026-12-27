#include "common.h"

extern void electric_orb_draw_arms(char *);
extern void electric_orb_draw_ball(char *);
extern void electric_orb_update_trails(char *);

/* Draws the electric orb effect by running its three drawing steps in order. */
void electric_orb_draw_pal(char *moby) {
    electric_orb_draw_arms(moby);
    electric_orb_draw_ball(moby);
    electric_orb_update_trails(moby);
}
