/* Source-shape reference: OpenRAC/rac1-decomp (GPL-3.0),
 * src/overlays/shared/hero_idle_and_animation.c. */
/* Draws the hero glow and the queued effects for the current mode. */
#include "common.h"
#include "structs/hero.h"
#include "enums/item_id.h"

typedef struct {
    unsigned char pad0[0x21C];
    short f21C;                       /* 0x21C */
    unsigned char pad21E[0x186C - 0x21E];
    float f186C;                      /* 0x186C */
    unsigned char pad1870[0x1FE0 - 0x1870];
    float glow[3][4];                 /* 0x1FE0 */
    float v2010[4];                   /* 0x2010 */
    float v2020[4];                   /* 0x2020 */
    unsigned char pad2030[0x2080 - 0x2030];
    float queue[8][4];                /* 0x2080 */
    unsigned int queueColor[8];       /* 0x2100 */
    float queueSize[8];               /* 0x2120 */
    float queueFade[8];               /* 0x2140 */
    short queueCount;                 /* 0x2160 */
    unsigned char pad2162[0x22B4 - 0x2162];
    unsigned char mode;               /* 0x22B4 */
    unsigned char pad22B5[0x24FC - 0x22B5];
    short f24FC;                      /* 0x24FC */
    short pad24FE;
    short f2500;                      /* 0x2500 */
    unsigned char pad2502[0x2508 - 0x2502];
    unsigned int f2508;               /* 0x2508 */
    unsigned char pad250C[0x2520 - 0x250C];
    short f2520;                      /* 0x2520 */
    short pad2522;
    unsigned int f2524;               /* 0x2524 */
} HeroView;
extern int g_game_l00_mode MACRO_ADDR;
extern unsigned char g_unlocked_item_flags[] __attribute__((sda));
extern void gfx_l00_draw_billboard_quad(void *, unsigned int, float, float);
extern float IntToFloat(int);
extern float FastSin(float);
extern int FloatToInt(float);
extern void gfx_set_clear_color_packet(int, int, int, int);
extern void VU1_addGSregister(unsigned int, unsigned long long);
extern int hero_slot_item_id(int);
extern unsigned int FastTweenColor(unsigned int, unsigned int, float);
extern float ApproachValue(float *, float, float);

void DrawHeroGlowQuads(void)
{
    int index, alpha;
    float value, divisor, size, step, peak;
    unsigned int color;

    if (g_game_l00_mode == 2 || g_game_l00_mode == 6) {
        for (index = 0; index < g_hero.draw_queue_count; index++)
            gfx_l00_draw_billboard_quad(((HeroView *)&g_hero)->queue[index], ((unsigned int *)g_hero.draw_queue_color)[index],
                              (g_hero.draw_queue_size)[index], (g_hero.draw_queue_fade)[index]);
        return;
    }
    if (g_hero.glow_quads_timer) {
        value = IntToFloat(g_hero.glow_quads_timer);
        divisor = IntToFloat(18);
        value = value * 3.1415927f;
        value = FastSin(value / divisor);
        alpha = FloatToInt((value * 0.5f + 0.5f) * 80.0f);
        gfx_set_clear_color_packet(0xAA, 0, 0, alpha);
        VU1_addGSregister(0x47, 0x5360B);
    }
    if (g_hero.vehicle_mode == 3) {
        unsigned int tint = g_hero.glow_color;
        float (*glow)[4] = g_hero.glow_pos;
        int remaining = 2;
        while (remaining >= 0) {
            gfx_l00_draw_billboard_quad(*glow, tint, 0.2f, 0.08f);
            glow++;
            remaining--;
        }
    } else if (g_hero.vehicle_mode == HERO_AS_RATCHET) {
        if ((hero_slot_item_id(3) == ITEM_THRUSTER_PACK || hero_slot_item_id(3) == ITEM_HELI_PACK) && !g_hero.pack_disabled) {
            if (g_hero.scale_sequence_step) {
                peak = 1.0f;
                if (peak < *(float *)((char *)&g_hero + 0x2020)) peak = *(float *)((char *)&g_hero + 0x2020);
                if (peak < *(float *)((char *)&g_hero + 0x2024)) peak = *(float *)((char *)&g_hero + 0x2024);
                if (peak < *(float *)((char *)&g_hero + 0x2028)) peak = *(float *)((char *)&g_hero + 0x2028);
                FastTweenColor(0xC0000028U, 0x28, peak);
            }
            gfx_l00_draw_billboard_quad((g_hero.glow_pos[3]), 0xC0000028U, 0.05700000002980232f, 0.08f);
        }
        for (index = 0; index < g_hero.draw_queue_count; index++)
            gfx_l00_draw_billboard_quad(((HeroView *)&g_hero)->queue[index], ((unsigned int *)g_hero.draw_queue_color)[index],
                              (g_hero.draw_queue_size)[index], (g_hero.draw_queue_fade)[index]);
    } else if (g_hero.vehicle_mode == HERO_AS_GIANT_CLANK) {
        gfx_l00_draw_billboard_quad((g_hero.glow_pos[3]), 0x300000C0U, 0.25f, 0.08f);
    } else if (g_hero.vehicle_mode == HERO_AS_CLANK) {
        size = g_hero.antenna_flash_timer ? 0.101500004529953f : 0.07f;
        if (g_unlocked_item_flags[3]) {
            g_hero.glow_pos[3][2] -= 0.01f;
            size *= 1.7f;
        } else {
            g_hero.glow_pos[3][2] -= 0.02f;
        }
        ApproachValue(&g_hero.antenna_glow_size, size, 0.003f);
        gfx_l00_draw_billboard_quad((g_hero.glow_pos[3]), g_hero.antenna_glow_color, g_hero.antenna_glow_size, 0.08f);
    }
}
