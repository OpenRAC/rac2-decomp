#include "common.h"
#include "game/text.h"
#include "game/render.h"
#include "globals/subtitle_state.h"
#include "globals/subtitle_entry.h"

extern SubtitleState g_subtitle_state;
extern SubtitleEntry *g_subtitle_entries[] __attribute__((sda));

/* The settings block save_load_game_data_reset_menu copies. Retail reads its halfword at +4 and byte at +5 at
 * an offset from the block (lui and a tied %lo load, never moved into a delay slot). */
extern unsigned char g_is_pal_video[] __attribute__((sda));
#define SUBTITLE_SETTING (*(unsigned short *)&g_is_pal_video[4])
#define SUBTITLE_BOX_SETTING (g_is_pal_video[5])

extern void hud_draw_box_frame(int alpha, int color, float top, float bottom, float left, float right);
extern void subtitle_empty_b(void);

/* Draws the subtitle box and its text, growing, showing and shrinking it by state. */
void DrawSubtitleBox(void)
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
        int halfW, halfH, posY, posX, offset;

        if (SUBTITLE_BOX_SETTING) {
            halfH = 8;
            halfW = 8;
            g_subtitle_state.box_half_width = halfW;
            g_subtitle_state.box_half_height = halfH;
            posY = g_subtitle_state.unk_014;
            posX = g_subtitle_state.unk_010;
            offset = g_subtitle_state.offset;
            gfx_draw_rounded_box(posY - halfH + offset, posY + halfH + offset, posX - halfW, posX + halfW, 96, 0x60442D00);
            hud_draw_box_frame(96, 0x55F0C070,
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
        int progress, halfW, halfH, posY, posX, offset;

        if (SUBTITLE_BOX_SETTING) {
            /* The box grows from 32 to its full half extents over 8 frames. */
            progress = g_subtitle_state.timer;
            if (progress > 8)
                progress = 8;
            if (progress < 0)
                progress = 0;
            halfW = 32 + (g_subtitle_state.half_width - 32) * progress / 8;
            halfH = 32 + (g_subtitle_state.half_height - 32) * progress / 8;
            g_subtitle_state.box_half_width = halfW;
            g_subtitle_state.box_half_height = halfH;
            posY = g_subtitle_state.unk_014;
            posX = g_subtitle_state.unk_010;
            offset = g_subtitle_state.offset;
            gfx_draw_rounded_box(posY - halfH + offset, posY + halfH + offset, posX - halfW, posX + halfW, 96, 0x60442D00);
            hud_draw_box_frame(96, 0x55F0C070,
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
        int progress, halfW, halfH, posY, posX, offset;
        int color;
        unsigned char *text;

        if (SUBTITLE_BOX_SETTING) {
            halfH = g_subtitle_state.half_height;
            halfW = g_subtitle_state.half_width;
            g_subtitle_state.box_half_width = halfW;
            g_subtitle_state.box_half_height = halfH;
            posY = g_subtitle_state.unk_014;
            posX = g_subtitle_state.unk_010;
            offset = g_subtitle_state.offset;
            gfx_draw_rounded_box(posY - halfH + offset, posY + halfH + offset, posX - halfW, posX + halfW, 96, 0x60442D00);
            color = 0x80FFA888;
            hud_draw_box_frame(96, 0x55F0C070,
                          g_subtitle_state.unk_014 - g_subtitle_state.box_half_height + g_subtitle_state.offset,
                          g_subtitle_state.unk_014 + g_subtitle_state.box_half_height + g_subtitle_state.offset,
                          g_subtitle_state.unk_010 - g_subtitle_state.box_half_width,
                          g_subtitle_state.unk_010 + g_subtitle_state.box_half_width);
            /* The text fades in (state 4) and out (state 6) over 4 frames. */
            progress = g_subtitle_state.timer;
            if (progress > 4)
                progress = 4;
            if (progress < 0)
                progress = 0;
            if (g_subtitle_state.state == 4)
                color = (progress << 29) | 0xFFA888;
            else if (g_subtitle_state.state == 6)
                color = ((4 - progress) << 29) | 0xFFA888;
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
        int progress, halfW, halfH, posY, posX, offset, alpha;

        if (SUBTITLE_BOX_SETTING) {
            /* The box shrinks back to 8 and fades out over 8 frames. */
            progress = g_subtitle_state.timer;
            if (progress > 8)
                progress = 8;
            if (progress < 0)
                progress = 0;
            halfH = g_subtitle_state.box_half_height;
            halfW = g_subtitle_state.box_half_width;
            halfW -= (halfW - 8) * progress / 8;
            halfH -= (halfH - 8) * progress / 8;
            alpha = (8 - progress) * 12;
            posY = g_subtitle_state.unk_014;
            posX = g_subtitle_state.unk_010;
            offset = g_subtitle_state.offset;
            gfx_draw_rounded_box(posY - halfH + offset, posY + halfH + offset, posX - halfW, posX + halfW, alpha, 0x60442D00);
            hud_draw_box_frame(alpha, 0x55F0C070,
                          g_subtitle_state.unk_014 - halfH + g_subtitle_state.offset,
                          g_subtitle_state.unk_014 + halfH + g_subtitle_state.offset,
                          g_subtitle_state.unk_010 - halfW, g_subtitle_state.unk_010 + halfW);
        } else {
            subtitle_empty_b();
        }
        break;
    }
    }
}
