#include "common.h"
#include "structs/moby.h"
#include "game/text.h"
#include "globals/hud_float_params.h"

typedef struct {
    char pad0[0x30];
    float f30;
    float f34;
    float f38;
    float f3C;
    unsigned char b40;
    unsigned char b41;
    unsigned char b42;
} LevelRestoreLightingState;

extern int g_underwater_l00 __attribute__((section(".sdata")));
extern float g_fog_near_l00 __attribute__((section(".sdata")));
extern float g_fog_far_l00 __attribute__((section(".sdata")));
extern float g_fog_near_intensity_l00 __attribute__((section(".sdata")));
extern float g_fog_far_intensity_l00 __attribute__((section(".sdata")));
extern unsigned char g_fog_color_red_l00 __attribute__((section(".sdata")));
extern unsigned char g_fog_color_green_l00 __attribute__((section(".sdata")));
extern unsigned char g_fog_color_blue_l00 __attribute__((section(".sdata")));
extern float g_tfrag_draw_distance __attribute__((section(".sdata")));
extern float g_shrub_draw_distance __attribute__((section(".sdata")));
extern int g_moby_draw_distance_l00 __attribute__((section(".sdata")));
extern int g_particle_draw_distance_l00 __attribute__((section(".sdata")));
extern int g_tie_draw_distance_l00 __attribute__((section(".sdata")));
extern HudFloatParams g_view_params_l00;

/* Restores the lighting and fog settings saved by visibomb_start_view; when full is set it also resets the view range. */
void level_restore_lighting(Moby *object, int full)
{
    LevelRestoreLightingState *st = object->pvars;

    g_underwater_l00 = 0;
    g_fog_near_l00 = st->f30;
    g_fog_far_l00 = st->f34;
    g_fog_near_intensity_l00 = st->f38;
    g_fog_far_intensity_l00 = st->f3C;
    g_fog_color_red_l00 = st->b40;
    g_fog_color_green_l00 = st->b41;
    g_fog_color_blue_l00 = st->b42;
    if (full) {
        g_tfrag_draw_distance = 983040.0f;
        g_shrub_draw_distance = 500.0f;
        g_tie_draw_distance_l00 = 0x3C0;
        g_moby_draw_distance_l00 = 0x3C0;
        g_particle_draw_distance_l00 = 0x1F4000;
    }
    SetBackgroundColor(g_view_params_l00.background_r, g_view_params_l00.background_g, g_view_params_l00.background_b);
}
