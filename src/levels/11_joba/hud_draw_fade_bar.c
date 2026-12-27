#include "common.h"
#include "structs/gs.h"
#include "structs/gs_packet.h"
#include "structs/moby.h"
#include "game/render.h"


/* The private data of the object, as far as this file uses it. */
typedef struct JobaHudDrawVars {
    /* 0x00 */ u8 pad_00[0x1F4];
    /* 0x1F4 */ u16 bar_y;
} JobaHudDrawVars;

extern u16 g_fade_bar_height_step __attribute__((sda));
extern s32 g_fade_bar_color_a __attribute__((sda));
extern s32 g_fade_bar_count __attribute__((sda));
extern s32 g_fade_bar_packet_arg __attribute__((sda));
extern s32 g_fade_bar_max_height __attribute__((sda));
extern s32 g_fade_bar_color_b __attribute__((sda));
extern s32 g_fade_bar_margin __attribute__((sda));
extern DisplayBuffers g_screen_adjust_offsets;
extern float IntToFloat(short);

/* Same body as gfx_draw_screen_wipe, with this function's own callees. */
/* Draws a full-screen fade and a sweeping bar that follow a countdown timer. */
void hud_draw_fade_bar(Moby *moby) {
    JobaHudDrawVars *state = moby->pvars;
    s32 color;
    float fadeAmount;
    float screenHeight;
    long long texId;
    s32 i;
    s32 barY;
    s32 barHeight;
    s32 margin;
    DisplayBuffers *screen;

    color = g_fade_bar_color_a;
    state->bar_y -= g_fade_bar_height_step;
    fadeAmount = IntToFloat(state->bar_y);
    screenHeight = (float)g_screen_adjust_offsets.display_height;
    fadeAmount = fadeAmount / screenHeight;
    fadeAmount = fadeAmount * fadeAmount;
    {
        float scale = (float)(s32)((u32)color >> 24);

        color &= 0xFFFFFF;
        color |= (s32)(fadeAmount * scale) << 24;
    }
    VU1_addGSregister(GS_REG_ALPHA, 0x8000000049LL);
    for (i = 0; i < g_fade_bar_count; i++)
        AppendScreenRectPacket(0, 0, g_screen_adjust_offsets.display_width, g_screen_adjust_offsets.display_height, color, 0);
    VU1_addGSregister(GS_REG_ALPHA, GS_BLEND_MIX | GS_BLEND_FIXED(128));
    screen = &g_screen_adjust_offsets;
    AppendScreenRectPacket(0, 0, screen->display_width, (s16)state->bar_y, g_fade_bar_packet_arg, 0);
    texId = GetEffectTextureDescriptor(0x10);
    color = g_fade_bar_color_b;
    {
        float scale = (float)(s32)((u32)color >> 24);

        color &= 0xFFFFFF;
        color |= (s32)(fadeAmount * scale) << 24;
    }
    VU1_addGSregister(GS_REG_ALPHA, GS_BLEND_ADD | GS_BLEND_FIXED(128));
    barY = (s16)state->bar_y;
    barHeight = screen->display_height - barY;
    if (g_fade_bar_max_height < barHeight)
        barHeight = g_fade_bar_max_height;
    margin = g_fade_bar_margin;
    DrawTexturedQuad(-margin, barY - (barHeight >> 1), screen->display_width + margin * 2, barHeight, 0, 0, 0x20, 0x20, color, texId);
}
