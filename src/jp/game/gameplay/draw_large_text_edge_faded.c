#include "common.h"
#include "structs/text/japanese_font.h"
#include "structs/draw.h"
#include "structs/vendor.h"
#include "game/render.h"
#include "game/text.h"
#include "game/math.h"
#include "vector_math.h"

extern u64 GetEffectTextureDescriptor_jp(int);

extern VendorState g_vendor_menu_state;
extern JapaneseGlyph g_font_glyphs_small[];

/* Prints up to `limit` characters of `text` from (x, y) at `scale`, in the large font, fading
   each glyph's left and right edges out with their distance from the screen centre (215 on
   the second screen layout, 256 elsewhere, three quarters as fast). Characters 0x80..0xa7
   draw their entry 0x40 later; control characters below 0x20 draw a grey 24-pixel sprite. */
void draw_large_text_edge_faded_jp(u64 color, u8 *text, int limit, float x, float y, float scale)
{
    u32 colors[4];
    u32 gray[4];
    JapaneseGlyph *glyphs;
    JapaneseGlyph *glyph;
    u64 texture;
    int count = 0;
    float size;
    float top;
    double distance;
    int left;
    int right;
    int shade;
    int tint;
    u8 *cursor;
    int is_control;
    u32 argb;

    texture = GetEffectTextureDescriptor_jp(1);
    size = scale * 16.0f;
    glyphs = g_font_glyphs_small;
    color &= 0xFFFFFF;
    if (limit == 0 || *text == 0)
        return;
    cursor = text;
    do {
        if (glyphs[*cursor].advance != 0) {
            top = IntToFloat(glyphs[*cursor].top) * scale;
            if (g_vendor_menu_state.mode == 2) {
                distance = 215.0f - x;
                if (distance < 0)
                    distance = -distance;
                left = 0x80 - (int)distance;
                distance = 215.0f - (x + size);
                if (distance < 0)
                    distance = -distance;
                right = 0x80 - (int)distance;
            } else {
                distance = 256.0f - x;
                if (distance < 0)
                    distance = -distance;
                left = 0x80 - (int)(distance * 0.75);
                distance = 256.0f - (x + size);
                if (distance < 0)
                    distance = -distance;
                right = 0x80 - (int)(distance * 0.75);
            }
            if (left < 0)
                left = 0;
            argb = color;
            left <<= 24;
            if (right < 0)
                right = 0;
            right <<= 24;
            is_control = *cursor < 0x20;
            colors[0] = left | argb;
            colors[1] = right | argb;
            colors[2] = left | argb;
            colors[3] = right | argb;
            if (is_control) {
                argb = colors[0];
                shade = (argb & 0xFF) + ((argb >> 8) & 0xFF) + ((argb >> 16) & 0xFF);
                shade /= 3;
                tint = (int)(argb & 0xFF000000);
                tint += shade << 16;
                tint += shade << 8;
                shade += tint;
                gray[0] = shade;
                gray[1] = shade;
                gray[2] = shade;
                gray[3] = shade;
                EmitTexturedRectangle(x, y + top, scale * 24.0f, scale * 16.0f, glyphs[*cursor].u,
                              glyphs[*cursor].v, 24, 16, gray, texture);
            } else if (IS_SOUND_MARK(*cursor)) {
                float end;

                glyph = (JapaneseGlyph *)(((cursor[-1] + GLYPH_MARK_PLACE) << 2) + (s32)glyphs);
                EmitTexturedRectangle(x + (glyph->advance - glyphs[cursor[-1]].advance) * scale, y + glyph->top * scale,
                              size, size, glyphs[*cursor].u, glyphs[*cursor].v, 16, 16, colors, texture);
                end = x + (glyph->advance - glyphs[cursor[-1]].advance + 4 + (*cursor == LETTER_HANDAKUTEN)) * scale;
                x = end;
                goto next;
            } else if ((u8)*cursor > 0x20) {
                EmitTexturedRectangle(x, y + top, size, size, glyphs[*cursor].u, glyphs[*cursor].v, 16, 16,
                              colors, texture);
            }
            x += IntToFloat(glyphs[*cursor].advance) * scale;
        }
    next:
        count++;
        if (count == limit)
            break;
        cursor++;
    } while (*cursor != 0);
}
