#include "common.h"
#include "game/text.h"
#include "game/render.h"
#include "globals/subtitle_state.h"
#include "globals/subtitle_entry.h"

extern SubtitleState g_subtitle_state;
extern SubtitleEntry *g_subtitle_entries[] __attribute__((sda));
extern unsigned char g_is_pal_video[] __attribute__((sda));
#define SUBTITLE_SETTING (*(unsigned short *)&g_is_pal_video[4])
#define SUBTITLE_BOX_SETTING (g_is_pal_video[5])
extern void hud_draw_box_frame_us2(int alpha, int color, float top, float bottom, float left, float right);
extern void subtitle_empty_b(void);

/* Draws the subtitle box and its text, growing, showing and shrinking it by state (v2.00 layout). */
void DrawSubtitleBox_us2(void)
{
    unsigned short layout[16];

    g_subtitle_state.offset_timer--;
    if (g_subtitle_state.offset_timer < 0)
        g_subtitle_state.offset_timer = 0;
    if (g_subtitle_state.offset_timer == 0)
        g_subtitle_state.offset = 0;
    if (!g_subtitle_state.state || !g_subtitle_state.enabled || !SUBTITLE_SETTING)
        return;

    switch (g_subtitle_state.state) {
    case 1: {
        int w, h, y, x, offset;

        if (SUBTITLE_BOX_SETTING) {
            h = 8;
            w = 8;
            g_subtitle_state.box_half_width = w;
            g_subtitle_state.box_half_height = h;
            y = g_subtitle_state.unk_014;
            x = g_subtitle_state.unk_010;
            offset = g_subtitle_state.offset;
            gfx_draw_rounded_box(y - h + offset, y + h + offset, x - w, x + w, 96, 0x60442D00);
            hud_draw_box_frame_us2(96, 0x55F0C070,
                          g_subtitle_state.unk_014 - g_subtitle_state.box_half_height + g_subtitle_state.offset,
                          g_subtitle_state.unk_014 + g_subtitle_state.box_half_height + g_subtitle_state.offset,
                          g_subtitle_state.unk_010 - g_subtitle_state.box_half_width,
                          g_subtitle_state.unk_010 + g_subtitle_state.box_half_width);
        } else {
            subtitle_empty_b();
        }
        break;
    }
    case 2:
        subtitle_empty_b();
        break;
    case 3: {
        int t, w, h, y, x, offset;

        if (SUBTITLE_BOX_SETTING) {
            /* The box grows from 32 to its full half extents over 8 frames. */
            t = g_subtitle_state.timer;
            if (t > 8)
                t = 8;
            if (t < 0)
                t = 0;
            w = 32 + (g_subtitle_state.half_width - 32) * t / 8;
            h = 32 + (g_subtitle_state.half_height - 32) * t / 8;
            g_subtitle_state.box_half_width = w;
            g_subtitle_state.box_half_height = h;
            y = g_subtitle_state.unk_014;
            x = g_subtitle_state.unk_010;
            offset = g_subtitle_state.offset;
            gfx_draw_rounded_box(y - h + offset, y + h + offset, x - w, x + w, 96, 0x60442D00);
            hud_draw_box_frame_us2(96, 0x55F0C070,
                          g_subtitle_state.unk_014 - g_subtitle_state.box_half_height + g_subtitle_state.offset,
                          g_subtitle_state.unk_014 + g_subtitle_state.box_half_height + g_subtitle_state.offset,
                          g_subtitle_state.unk_010 - g_subtitle_state.box_half_width,
                          g_subtitle_state.unk_010 + g_subtitle_state.box_half_width);
        } else {
            subtitle_empty_b();
        }
        break;
    }
    case 4:
    case 5:
    case 6: {
        int t, w, h, y, x, offset;
        int color;
        unsigned char *text;

        if (SUBTITLE_BOX_SETTING) {
            h = g_subtitle_state.half_height;
            w = g_subtitle_state.half_width;
            g_subtitle_state.box_half_width = w;
            g_subtitle_state.box_half_height = h;
            y = g_subtitle_state.unk_014;
            x = g_subtitle_state.unk_010;
            offset = g_subtitle_state.offset;
            gfx_draw_rounded_box(y - h + offset, y + h + offset, x - w, x + w, 96, 0x60442D00);
            color = 0x80FFA888;
            hud_draw_box_frame_us2(96, 0x55F0C070,
                          g_subtitle_state.unk_014 - g_subtitle_state.box_half_height + g_subtitle_state.offset,
                          g_subtitle_state.unk_014 + g_subtitle_state.box_half_height + g_subtitle_state.offset,
                          g_subtitle_state.unk_010 - g_subtitle_state.box_half_width,
                          g_subtitle_state.unk_010 + g_subtitle_state.box_half_width);
            /* The text fades in (state 4) and out (state 6) over 4 frames. */
            t = g_subtitle_state.timer;
            if (t > 4)
                t = 4;
            if (t < 0)
                t = 0;
            if (g_subtitle_state.state == 4)
                color = (t << 29) | 0xFFA888;
            else if (g_subtitle_state.state == 6)
                color = ((4 - t) << 29) | 0xFFA888;
            text = g_subtitle_entries[0][g_subtitle_state.entry].text;
            FontSetWindow(layout, g_subtitle_state.offset + 240, g_subtitle_state.offset + 480, 44, 468, 256,
                          g_subtitle_state.unk_014 + g_subtitle_state.offset, 16, 3);
            text_draw_window_medium(layout, color, text, -1);
        } else {
            subtitle_empty_b();
        }
        break;
    }
    case 7: {
        int t, w, h, y, x, offset, alpha;

        if (SUBTITLE_BOX_SETTING) {
            /* The box shrinks back to 8 and fades out over 8 frames. */
            t = g_subtitle_state.timer;
            if (t > 8)
                t = 8;
            if (t < 0)
                t = 0;
            h = g_subtitle_state.box_half_height;
            w = g_subtitle_state.box_half_width;
            w -= (w - 8) * t / 8;
            h -= (h - 8) * t / 8;
            alpha = (8 - t) * 12;
            y = g_subtitle_state.unk_014;
            x = g_subtitle_state.unk_010;
            offset = g_subtitle_state.offset;
            gfx_draw_rounded_box(y - h + offset, y + h + offset, x - w, x + w, alpha, 0x60442D00);
            hud_draw_box_frame_us2(alpha, 0x55F0C070,
                          g_subtitle_state.unk_014 - h + g_subtitle_state.offset,
                          g_subtitle_state.unk_014 + h + g_subtitle_state.offset,
                          g_subtitle_state.unk_010 - w, g_subtitle_state.unk_010 + w);
        } else {
            subtitle_empty_b();
        }
        break;
    }
    }
}
