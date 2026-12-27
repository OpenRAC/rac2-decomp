#include "names.h"
/* Source-shape reference: OpenRAC/rac1-decomp (GPL-3.0),
 * src/overlays/shared/hero_idle_and_animation.c. */
/* Draws the hero glow and the queued effects for the current mode. */
#include "common.h"
#include "units.h"
#include "structs/gs_packet.h"
#include "enums/game_mode.h"
#include "enums/cheat.h"
#include "structs/hero.h"
#include "enums/item_id.h"
#include "vector_math.h"
#include "game/render.h"
#include "game/hero.h"
#include "game/math.h"

extern int g_current_game_mode_l00 MACRO_ADDR;
extern unsigned char g_cheats[] __attribute__((sda));

void DrawHeroGlowQuads(void)
{
    int index, alpha;
    float value, divisor, size, step, peak;
    unsigned int color;

    if (g_current_game_mode_l00 == GAME_MODE_CUTSCENE || g_current_game_mode_l00 == GAME_MODE_SPACE) {
        for (index = 0; index < g_hero.draw_queue_count; index++)
            gfx_draw_billboard_quad_l00(g_hero.draw_queue_vec[index], ((unsigned int *)g_hero.draw_queue_color)[index],
                              g_hero.draw_queue_size[index], g_hero.draw_queue_fade[index]);
        return;
    }
    if (g_hero.glow_quads_timer) {
        value = IntToFloat(g_hero.glow_quads_timer);
        divisor = IntToFloat(18);
        value = value * PI;
        value = FastSin(value / divisor);
        alpha = FloatToInt((value * 0.5f + 0.5f) * 80.0f);
        gfx_set_clear_color_packet(0xAA, 0, 0, alpha);
        VU1_addGSregister(GS_REG_TEST, GS_TEST_ALPHA(96) | GS_FAIL_COLOUR | GS_DEPTH_CLOSER);
    }
    if (g_hero.vehicle_mode == HERO_AS_HOLOGUISE) {
        unsigned int tint = g_hero.glow_color;
        float (*glow)[4] = g_hero.glow_pos;
        int remaining = 2;
        while (remaining >= 0) {
            gfx_draw_billboard_quad_l00(*glow, tint, 0.2f, 0.08f);
            glow++;
            remaining--;
        }
    } else if (g_hero.vehicle_mode == HERO_AS_RATCHET) {
        if ((hero_slot_item_id(3) == ITEM_THRUSTER_PACK || hero_slot_item_id(3) == ITEM_HELI_PACK) && !g_hero.pack_disabled) {
            if (g_hero.scale_sequence_step) {
                peak = 1.0f;
                if (peak < g_hero.body_scale[0]) peak = g_hero.body_scale[0];
                if (peak < g_hero.body_scale[1]) peak = g_hero.body_scale[1];
                if (peak < g_hero.body_scale[2]) peak = g_hero.body_scale[2];
                FastTweenColor(0xC0000028, 0x28, peak);
            }
            gfx_draw_billboard_quad_l00(g_hero.glow_pos[3], 0xC0000028, 0.057f, 0.08f);
        }
        for (index = 0; index < g_hero.draw_queue_count; index++)
            gfx_draw_billboard_quad_l00(g_hero.draw_queue_vec[index], ((unsigned int *)g_hero.draw_queue_color)[index],
                              g_hero.draw_queue_size[index], g_hero.draw_queue_fade[index]);
    } else if (g_hero.vehicle_mode == HERO_AS_GIANT_CLANK) {
        gfx_draw_billboard_quad_l00(g_hero.glow_pos[3], 0x300000C0, 0.25f, 0.08f);
    } else if (g_hero.vehicle_mode == HERO_AS_CLANK) {
        size = g_hero.antenna_flash_timer ? 0.101500005f : 0.07f;
        if (g_cheats[CHEAT_BIG_HEAD_CLANK]) {
            g_hero.glow_pos[3][2] -= 0.01f;
            size *= 1.7f;
        } else {
            g_hero.glow_pos[3][2] -= 0.02f;
        }
        ApproachValue(&g_hero.antenna_glow_size, size, 0.003f);
        gfx_draw_billboard_quad_l00(g_hero.glow_pos[3], g_hero.antenna_glow_color, g_hero.antenna_glow_size, 0.08f);
    }
}
