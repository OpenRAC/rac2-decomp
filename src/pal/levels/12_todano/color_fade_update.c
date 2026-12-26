#include "common.h"
#include "pal_units.h"
#include "game/gameplay.h"
#include "vector_math.h"

#include "enums/level.h"
#include "pvars/color_fade_sync.h"
#include "structs/moby.h"
extern f32 g_fade_speed __attribute__((sda));
extern s32 g_fade_color_a __attribute__((sda)), g_fade_color_b __attribute__((sda));
extern s32 g_current_map_index MACRO_ADDR;
extern void moby_sync_level_setting(void *);

/* Fades the colour of a decorative object back and forth between two colours with a sine wave, and sets its light level. */
void color_l12_fade_update_pal(Moby *moby)
{
    ColorFadeSyncVars *vars = moby->pvars;
    switch (moby->state) {
    case 0:
        vars->phase *= DEG(1);
        moby->state = 1;
        break;
    case 1: {
        s32 color, alpha;
        s32 r, g, b;
        u32 packed;
        vars->phase = FastAddRotations(vars->phase, g_fade_speed * PAL_SPEED(DEG_PER_SEC(1)));
        color = FastTweenColor(g_fade_color_a, g_fade_color_b, FastSin(vars->phase) * 0.5f + 0.5f);
        b = (color >> 16) & 255;
        g = (color >> 8) & 255;
        r = color & 255;
        alpha = 0x38;
        if (g_current_map_index == LEVEL_ARANOS_TUTORIAL || g_current_map_index == LEVEL_DAMOSEL) alpha = 0x20;
        packed = alpha << 24;
        packed |= b << 16;
        packed |= g << 8;
        packed |= r;
        vars->packed_color = packed;
        moby_sync_level_setting(moby);
        set_moby_color(moby, color & 255, (color >> 16) & 255, (u32)color >> 24);
        break;
    }
    }
}
