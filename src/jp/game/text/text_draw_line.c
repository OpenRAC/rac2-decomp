#include "common.h"
#include "structs/gs_packet.h"
#include "structs/text/japanese_font.h"
#include "vector_math.h"
#include "game/render.h"

/* Adapted from RAC1 draw.c func_001F6668_r (GPL-3.0), the FontPrint counterpart. A Japanese sound mark is drawn on the
   letter before it. */

extern int g_text_flag_enabled;
extern int g_screen_flag_enabled __attribute__((sda));
extern int g_text_color_table[8] __attribute__((sda));

/* Draws a line of text one letter at a time. Special bytes change the color or add little icons. */
void text_draw_line_jp(s32 x, s32 y, u64 color, u8 *text, s32 character_limit, u64 texture,
                      JapaneseGlyph *glyphs) {
    s32 character_count;
    u8 *cursor;
    u8 character;
    JapaneseGlyph *place;
    s32 gray_value;
    s32 gray_color;

    if (g_text_flag_enabled == 0) {
        g_text_color_table[0] = color;
    }
    VU1_addGSregister(GS_REG_TEST, GS_TEST_NO_ALPHA(0) | GS_FAIL_COLOUR | GS_DEPTH_ALWAYS);
    character_count = 0;
    if (character_limit == 0 || *text == 0) {
        return;
    }
    cursor = text;
    do {
        /* Bytes 8..15 select a palette color, preserving the current alpha. */
        if ((u8)(*cursor - 8) < 8) {
            if (g_screen_flag_enabled != 0) {
                color &= 0xFF000000;
                color |= g_text_color_table[*cursor - 8] & 0xFFFFFF;
            }
        } else {
            character = *cursor;
            if (glyphs[character].advance != 0) {
                /* Control glyphs use 24-pixel grayscale sprites. */
                if (*cursor < 0x20) {
                    gray_value =
                        (s32)((color & 0xFF) + ((color >> 8) & 0xFF) + ((color >> 16) & 0xFF)) / 3;
                    gray_color = (s32)(color & 0xFF000000);
                    gray_color += gray_value << 16;
                    gray_color += gray_value << 8;
                    gray_value += gray_color;
                    DrawTexturedQuad(x, y + glyphs[*cursor].top, 24, 16, glyphs[*cursor].u,
                                       glyphs[*cursor].v, 24, 16, gray_value, texture);
                    x += glyphs[*cursor].advance;
                } else if (IS_SOUND_MARK(*cursor)) {
                    s32 end;

                    place = (JapaneseGlyph *)(((cursor[-1] + GLYPH_MARK_PLACE) << 2) + (s32)glyphs);
                    DrawTexturedQuad(x - glyphs[cursor[-1]].advance + place->advance, y + place->top, 16, 16,
                                     glyphs[*cursor].u, glyphs[*cursor].v, 16, 16, color, texture);
                    end = x + (place->advance - glyphs[cursor[-1]].advance + 4 + (*cursor == LETTER_HANDAKUTEN));
                    x = end;
                } else {
                    if (*cursor > 0x20) {
                        DrawTexturedQuad(x, y + glyphs[*cursor].top, 16, 16, glyphs[*cursor].u, glyphs[*cursor].v,
                                         16, 16, color, texture);
                    }
                    x += glyphs[*cursor].advance;
                }
            }
        }
        character_count++;
        cursor++;
        if (character_count == character_limit) {
            break;
        }
    } while (*cursor != 0);
}
