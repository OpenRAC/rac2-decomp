#include "common.h"
#include "globals/scene_playback_state.h"
#include "units.h"
#include "structs/draw.h"
#include "structs/gs_packet.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "globals/screen_width.h"

extern void FontSetWindow(void *window, int y_min, int y_max, int x_min, int x_max, int x_anchor, int y_start,
    int line_height, int flags);
extern int text_draw_centered_small_kr(int, int y, u64 style, void *text, int length);
extern void text_draw_small_kr(int, int y, u64 style, void *text, int length);
extern void text_draw_window_small_kr(void *layout, u64 style, void *text, int length);

   /* resident callback count */

 /* callback table        */

  /* argument table        */

extern unsigned char g_display_mode_flag __attribute__((sda));

/* Subtitle layout and window path adapted from OpenRAC/rac1-decomp src/game/draw.c's
 * draw_subtitles (GPL-3.0). D_001A7340 is RAC1's g_screen_extent: retail reads its
 * second word as an offset from this base, a two-word load that reorg leaves out of
 * the delay slot. Retail reads the language byte twice, so it is declared volatile. */
typedef struct { short start, end, text[6]; } SubtitleRecord;
extern ScenePlaybackState g_scene_playback_state;
extern volatile unsigned char g_language[] __attribute__((sda));
extern unsigned char g_toggle_option_b[] __attribute__((sda));
extern ScreenWidth g_screen_width __attribute__((sda));
extern unsigned char g_str_pulsing_window_text[];
extern unsigned int strlen(unsigned char *);
extern void gfx_draw_rounded_box(int, int, int, int, int, int);

/* Shows the subtitle that matches the current time, as plain text or in a dark box. */
void DrawSubtitles_kr(void)
{
    SubtitleRecord *p;
    int idx;
    if (!(unsigned char *)g_scene_playback_state.buffer) return;
    idx = 0;
    if ((unsigned int)(g_language[0] - 2) < 4) idx = g_language[0] - 1;
    for (p = (SubtitleRecord *)(unsigned char *)g_scene_playback_state.buffer; p->start >= 0; ++p) {
        if (g_scene_playback_state.frame < p->start) continue;
        if (p->end < g_scene_playback_state.frame) continue;
        if (!g_toggle_option_b[0] && ((unsigned char *)g_scene_playback_state.buffer)[p->text[idx]] != '*') continue;
        if (((unsigned char *)g_scene_playback_state.buffer)[p->text[idx]] == '*') {
            int y = 0x40;
            int alpha = 0xB0000000;
            unsigned char *str;
            if (((unsigned char *)g_scene_playback_state.buffer)[p->text[idx] + 1] != '*') y = g_screen_width.height - 0xC8;
            else if (g_display_mode_flag) y = 0x18;
            if (p->end - g_scene_playback_state.frame < 0x12)
                alpha = (int)(p->end - (long)(g_scene_playback_state.frame - 1)) << 27;
            else if (g_scene_playback_state.frame - p->start < 0x12)
                alpha = (int)(g_scene_playback_state.frame - (long)(p->start - 1)) << 27;
            str = (unsigned char *)g_scene_playback_state.buffer + p->text[idx];
            if (str[1] != '*')
                text_draw_centered_small_kr(0x100, 0xD0, alpha | 0xE0E0E0, str, -1);
            else
                text_draw_small_kr(0x20, y, alpha | 0xE0E0E0, str, -1);
        } else {
            unsigned short win[16];
            short w, h;
            int hw, hh;
            int extent = g_screen_width.height;
            FontSetWindow(win, 0xC8, 0x1A4, 0x28, 0x1D8, 0x100,
                          g_display_mode_flag ? extent - 0x36 : extent - 0x64, 0x14, 7);
            text_draw_window_small_kr(win, 0x80B0B0B0UL, &((unsigned char *)g_scene_playback_state.buffer)[p->text[idx]], -1);
            win[5] -= 4;
            w = win[6];
            h = win[7];
            hh = (h >> 1) + 5;
            hw = (w >> 1) + 10;
            if ((short)win[5] + hh > g_screen_width.height - 0x14)
                win[5] = g_screen_width.height - ((h >> 1) + 0x19);
            gfx_draw_rounded_box((short)win[5] - hh, (short)win[5] + hh, 0x100 - hw, 0x100 + hw, 0x60, 0x40404);
            win[9] &= ~4;
            if (strlen(&((unsigned char *)g_scene_playback_state.buffer)[p->text[idx]]) < 0x96)
                text_draw_window_small_kr(win, 0x80B0B0B0UL, &((unsigned char *)g_scene_playback_state.buffer)[p->text[idx]], -1);
            else
                text_draw_window_small_kr(win, 0x80B0B0B0UL, g_str_pulsing_window_text, -1);
            return;
        }
    }
}

/* Adapted from OpenRAC/rac1-decomp src/game/draw.c's emit_textured_rectangle (GPL-3.0).
 * RAC2 writes a 16-word GS packet with a per-vertex colour, a closing (5, 0) pair and
 * z in the top of each XYZ word; the CLAMP word is built up in retail's OR order. */

/* Adapted from OpenRAC/rac1-decomp src/game/draw.c's append_rotated_sprite_quad,
 * itself adapted from Lombyte src/rendering/append_rotated_sprite_quad.c
 * (GPL-3.0). RAC2 ends the packet with a zero word. */
