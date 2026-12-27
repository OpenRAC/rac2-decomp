#include "common.h"
#include "structs/gs.h"
#include "structs/gs_packet.h"
#include "structs/moby.h"
#include "game/render.h"


/* The private data of the object, as far as this file uses it. */
typedef struct JobaHudDrawUs2Vars {
    /* 0x00 */ u8 pad_00[0x1F4];
    /* 0x1F4 */ s16 unk_1F4;
} JobaHudDrawUs2Vars;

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

/* hud_draw_fade_bar_us2, the USA v2.00 copy of hud_draw_fade_bar: the same C as
   gfx_draw_screen_wipe_us2, with the height at +0x1F4 of the object's state. */

/* Draws the transition overlay. The height at +0x1F4 of the object's state drops by g_screen_wipe_height_step;
   IntToFloat turns it into a ratio, which is divided by the screen height (g_screen_adjust_offsets[0xA9]) and
   squared, and scales the alpha byte of two colours. The first colour fills the screen
   g_screen_wipe_band_count times under one blend mode; g_screen_wipe_fill_color fills the band down to the height; a
   0x20 by 0x20 sprite (tex_get_effect_descriptor_us2(0x10)) in the second colour is drawn over its lower edge,
   g_screen_wipe_margin wider on each side and at most g_screen_wipe_max_band_height tall. Built with -g
   (config/cflags.txt): retail has two nops in front of the division, which the assembler puts after
   a line label, so the division is a statement of its own. */
/* Draws a full-screen fade and a sweeping bar that follow a countdown timer. (USA v2.00) */
void hud_draw_fade_bar_us2(Moby *moby) {
    JobaHudDrawUs2Vars *state = moby->pvars;
    s32 color;
    float fadeAmount;
    float screenHeight;
    long long texId;
    s32 i;
    s32 barY;
    s32 barHeight;
    s32 margin;
    DisplayBuffers *screen;

    state->unk_1F4 -= g_screen_wipe_height_step;
    if (state->unk_1F4 < 0)
        state->unk_1F4 = 0;
    color = g_screen_wipe_band_color_start;
    fadeAmount = IntToFloat((u16)state->unk_1F4);
    screenHeight = (float)g_screen_adjust_offsets.display_height;
    fadeAmount = fadeAmount / screenHeight;
    fadeAmount = fadeAmount * fadeAmount;
    {
        float scale = (float)(s32)((u32)color >> 24);

        color &= 0xFFFFFF;
        color |= (s32)(fadeAmount * scale) << 24;
    }
    VU1_addGSregister(GS_REG_ALPHA, 0x8000000049LL);
    for (i = 0; i < g_screen_wipe_band_count; i++)
        AppendScreenRectPacket(0, 0, g_screen_adjust_offsets.display_width, g_screen_adjust_offsets.display_height, color, 0);
    VU1_addGSregister(GS_REG_ALPHA, GS_BLEND_MIX | GS_BLEND_FIXED(128));
    screen = &g_screen_adjust_offsets;
    AppendScreenRectPacket(0, 0, screen->display_width, state->unk_1F4, g_screen_wipe_fill_color, 0);
    texId = tex_get_effect_descriptor_us2(0x10);
    color = g_screen_wipe_band_color_end;
    {
        float scale = (float)(s32)((u32)color >> 24);

        color &= 0xFFFFFF;
        color |= (s32)(fadeAmount * scale) << 24;
    }
    VU1_addGSregister(GS_REG_ALPHA, GS_BLEND_ADD | GS_BLEND_FIXED(128));
    barY = state->unk_1F4;
    barHeight = screen->display_height - barY;
    if (g_screen_wipe_max_band_height < barHeight)
        barHeight = g_screen_wipe_max_band_height;
    margin = g_screen_wipe_margin;
    DrawTexturedQuad(-margin, barY - (barHeight >> 1), screen->display_width + margin * 2, barHeight, 0, 0, 0x20, 0x20, color, texId);
}
