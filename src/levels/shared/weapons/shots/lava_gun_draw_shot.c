#include "common.h"
#include "structs/gs_packet.h"
#include "structs/moby.h"
#include "pvars/lava_gun.h"
#include "game/render.h"

extern void DrawPositionRingTrail(char *, unsigned int, int, float);
extern void lava_gun_draw_glow_sprite(char *, void *, unsigned int, float);
extern void DrawEffectSlots(char *);

/* Draws the Lava Gun shot: a glowing trail, plus flashes at the front while the shot is still active. */
void lava_gun_draw_shot(Moby *moby)
{
    LavaGunVars *vars = moby->pvars;

    VU1_addGSregister(GS_REG_TEST, GS_TEST_NO_ALPHA(0) | GS_FAIL_COLOUR | GS_DEPTH_CLOSER);
    DrawPositionRingTrail(moby, 0x7F7F7F7F, 0x4B, 0.05f);
    if (vars->stream_speed != 0.0f) {
        lava_gun_draw_glow_sprite(moby, vars->nozzle, 0x7F10307F, 0.25f);
        lava_gun_draw_glow_sprite(moby, vars->nozzle, 0x3F08183F, 0.5f);
    }
    DrawEffectSlots(moby);
    VU1_addGSregister(GS_REG_TEST, GS_TEST_ALPHA(96) | GS_FAIL_COLOUR | GS_DEPTH_CLOSER);
}
