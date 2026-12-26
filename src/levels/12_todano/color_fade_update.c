#include "common.h"
#include "pvars/color_fade_sync.h"
#include "structs/moby.h"
extern f32 g_fade_speed __attribute__((sda));
extern s32 g_fade_color_a __attribute__((sda)), g_fade_color_b __attribute__((sda));
extern s32 g_current_map_index MACRO_ADDR;
extern f32 FastAddRotations(f32, f32);
extern f32 FastSin(f32);
extern s32 FastTweenColor(s32, s32, f32);
extern void moby_sync_level_setting(void *);
extern void set_moby_color(void *, s32, s32, s32);
/* Moby class 1060 update. Fades the moby's color back and forth between two colors. */
void color_l12_fade_update(Moby *moby)
{
    ColorFadeSyncVars *pvars = moby->pvars;
    switch (moby->state) {
    case 0:
        pvars->unk_00 *= 0.017453294f;
        moby->state = 1;
        break;
    case 1: {
        s32 color, alpha;
        s32 r, g, b;
        u32 packed_color;
        pvars->unk_00 = FastAddRotations(pvars->unk_00, g_fade_speed * 0.000290888245f);
        color = FastTweenColor(g_fade_color_a, g_fade_color_b, FastSin(pvars->unk_00) * 0.5f + 0.5f);
        b = (color >> 16) & 255;
        g = (color >> 8) & 255;
        r = color & 255;
        alpha = 0x38;
        if (g_current_map_index == 0 || g_current_map_index == 0x12) alpha = 0x20;
        packed_color = alpha << 24;
        packed_color |= b << 16;
        packed_color |= g << 8;
        packed_color |= r;
        pvars->packed_color = packed_color;
        moby_sync_level_setting(moby);
        set_moby_color(moby, color & 255, (color >> 16) & 255, (u32)color >> 24);
        break;
    }
    }
}
