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

extern void gfx_draw_clamped_quad_jp(float, float, float, float, s32, s32, s32, s32, u64, u64);

/* Draws text letter by letter at a chosen size, with smooth scaling. */
void FontPrintScaled_jp(float x, float y, u64 color, u8 *text, s32 character_limit, float scale,
                   u64 texture, JapaneseGlyph *glyphs) {
    s32 character_count;
    u8 *cursor;
    JapaneseGlyph *place;
    float height, offset;

    if (g_text_flag_enabled == 0) {
        g_text_color_table[0] = color;
    }
    character_count = 0;
    height = scale * 16.0f;
    if (character_limit == 0 || *text == 0) {
        return;
    }
    cursor = text;
    do {
        if ((u8)(*cursor - 8) < 8) {
            if (g_screen_flag_enabled != 0) {
                color &= 0xFF000000;
                color |= g_text_color_table[*cursor - 8] & 0xFFFFFF;
            }
        } else {
            offset = IntToFloat(glyphs[*cursor].top) * scale;
            if (glyphs[*cursor].advance != 0) {
                if (*cursor < 0x20) {
                    s32 gray_value = (s32)((color & 0xFF) + ((color >> 8) & 0xFF) + ((color >> 16) & 0xFF)) / 3;
                    s32 gray_color;
                    gray_color = (s32)(color & 0xFF000000);
                    gray_color += gray_value << 16;
                    gray_color += gray_value << 8;
                    gray_value += gray_color;
                    gfx_draw_clamped_quad_jp(x, y + offset, scale * 24.0f, scale * 16.0f, glyphs[*cursor].u, glyphs[*cursor].v,
                                     24, 16, gray_value, texture);
                } else if (IS_SOUND_MARK(*cursor)) {
                    float end;

                    place = (JapaneseGlyph *)(((cursor[-1] + GLYPH_MARK_PLACE) << 2) + (s32)glyphs);
                    gfx_draw_clamped_quad_jp(x + (place->advance - glyphs[cursor[-1]].advance) * scale, y + place->top * scale,
                                     height, height, glyphs[*cursor].u, glyphs[*cursor].v, 16, 16, color, texture);
                    end = x + (place->advance - glyphs[cursor[-1]].advance + 4 + (*cursor == LETTER_HANDAKUTEN)) * scale;
                    x = end;
                    goto next;
                } else if (*cursor > 0x20) {
                        gfx_draw_clamped_quad_jp(x, y + offset, height, height, glyphs[*cursor].u, glyphs[*cursor].v,
                                         16, 16, color, texture);
                }
                    x += IntToFloat(glyphs[*cursor].advance) * scale;
            }
        }
    next:
        character_count++;
        cursor++;
        if (character_count == character_limit) {
            break;
        }
    } while (*cursor != 0);
}
