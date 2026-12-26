#include "common.h"
#include "structs/gs_packet.h"
#include "structs/moby.h"
#include "game/render.h"

extern void gfx_draw_aimed_glow_sprite(char *a, unsigned int b, unsigned int c, float d);

/* the level's table, named twice: the address is materialised again for each
 * call instead of being kept in a register across them */
extern int g_meteor_gun_glow_position[];
extern int D_L00_001B2BA0_1[];

/* Puts the object in its 0x3C-tick state: a sound, two tinted texts and a
 * last sound, but only when the object is not already in it. */
/* Draws the Meteor Gun glow when the gun is visible. */
void meteor_gun_draw_glow(Moby *p)
{
    if (p->in_view == 0)
        return;

    VU1_addGSregister(GS_REG_TEST, GS_TEST_NO_ALPHA(0) | GS_FAIL_COLOUR | GS_DEPTH_CLOSER);
    gfx_draw_aimed_glow_sprite(p, (unsigned int)g_meteor_gun_glow_position, 0x7F10307F, 0.25f);
    gfx_draw_aimed_glow_sprite(p, (unsigned int)D_L00_001B2BA0_1, 0x3F08183F, 0.5f);
    VU1_addGSregister(GS_REG_TEST, GS_TEST_ALPHA(96) | GS_FAIL_COLOUR | GS_DEPTH_CLOSER);
}
