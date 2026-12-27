#include "common.h"
#include "structs/gs.h"
#include "structs/gs_packet.h"
#include "structs/moby.h"
#include "game/render.h"

/* The private data of the object, as far as this file uses it. */
typedef struct MaktarGfxDraw2Us2Vars {
    /* 0x00 */ u8 pad_00[0x124];
    /* 0x124 */ s16 unk_124;
} MaktarGfxDraw2Us2Vars;

extern u16 g_screen_wipe_height_step __attribute__((sda));
extern s32 g_screen_wipe_band_color_start __attribute__((sda));
extern s32 g_screen_wipe_band_count __attribute__((sda));
extern s32 g_screen_wipe_fill_color __attribute__((sda));
extern s32 g_screen_wipe_max_band_height __attribute__((sda));
extern s32 g_screen_wipe_band_color_end __attribute__((sda));
extern s32 g_screen_wipe_margin __attribute__((sda));
extern DisplayBuffers g_screen_adjust_offsets;
extern float IntToFloat(short);
extern long long tex_get_effect_descriptor_us2(int);

/* gfx_draw_screen_wipe_us2, the USA v2.00 copy of gfx_draw_screen_wipe: the same C, where the height is
   clamped at 0 after it drops and the first colour is read after that clamp. */

/* Draws the transition overlay. The height at +0x124 of the object's state drops by g_screen_wipe_height_step;
   IntToFloat turns it into a ratio, which is divided by the screen height (g_screen_adjust_offsets[0xA9]) and
   squared, and scales the alpha byte of two colours. The first colour fills the screen
   g_screen_wipe_band_count times under one blend mode; g_screen_wipe_fill_color fills the band down to the height; a
   0x20 by 0x20 sprite (tex_get_effect_descriptor_us2(0x10)) in the second colour is drawn over its lower edge,
   g_screen_wipe_margin wider on each side and at most g_screen_wipe_max_band_height tall. Built with -g
   (config/cflags.txt): retail has two nops in front of the division, which the assembler puts after
   a line label, so the division is a statement of its own. */
void gfx_draw_screen_wipe_us2(Moby *actor) {
    MaktarGfxDraw2Us2Vars *state = actor->pvars;
    s32 color;
    float ratio;
    float height;
    long long spriteId;
    s32 i;
    s32 wipeHeight;
    s32 bandHeight;
    s32 margin;
    DisplayBuffers *screen;

    color = g_screen_wipe_band_color_start;
    state->unk_124 -= g_screen_wipe_height_step;
    if (state->unk_124 < 0)
        state->unk_124 = 0;
    color = g_screen_wipe_band_color_start;
    ratio = IntToFloat((u16)state->unk_124);
    height = (float)g_screen_adjust_offsets.display_height;
    ratio = ratio / height;
    ratio = ratio * ratio;
    {
        float scale = (float)(s32)((u32)color >> 24);

        color &= 0xFFFFFF;
        color |= (s32)(ratio * scale) << 24;
    }
    VU1_addGSregister(GS_REG_ALPHA, 0x8000000049LL);
    for (i = 0; i < g_screen_wipe_band_count; i++)
        AppendScreenRectPacket(0, 0, g_screen_adjust_offsets.display_width, g_screen_adjust_offsets.display_height, color, 0);
    VU1_addGSregister(GS_REG_ALPHA, GS_BLEND_MIX | GS_BLEND_FIXED(128));
    screen = &g_screen_adjust_offsets;
    AppendScreenRectPacket(0, 0, screen->display_width, state->unk_124, g_screen_wipe_fill_color, 0);
    spriteId = tex_get_effect_descriptor_us2(0x10);
    color = g_screen_wipe_band_color_end;
    {
        float scale = (float)(s32)((u32)color >> 24);

        color &= 0xFFFFFF;
        color |= (s32)(ratio * scale) << 24;
    }
    VU1_addGSregister(GS_REG_ALPHA, GS_BLEND_ADD | GS_BLEND_FIXED(128));
    wipeHeight = (s16)state->unk_124;
    bandHeight = screen->display_height - wipeHeight;
    if (g_screen_wipe_max_band_height < bandHeight)
        bandHeight = g_screen_wipe_max_band_height;
    margin = g_screen_wipe_margin;
    DrawTexturedQuad(-margin, wipeHeight - (bandHeight >> 1), screen->display_width + margin * 2, bandHeight, 0, 0, 0x20, 0x20, color, spriteId);
}
