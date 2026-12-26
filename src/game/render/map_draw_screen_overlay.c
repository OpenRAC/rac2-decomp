#include "common.h"
#include "structs/gs_packet.h"
#include "game/render.h"
extern void DrawMapOverlay(int, unsigned long long);

/* Sets two draw states, makes one more draw setup call, and returns 8. */
int map_draw_screen_overlay(void)
{
    VU1_addGSregister(GS_REG_ALPHA, GS_BLEND_MIX);
    VU1_addGSregister(GS_REG_TEST, GS_TEST_ALPHA(0));
    DrawMapOverlay(1, 0);
    return 8;
}
