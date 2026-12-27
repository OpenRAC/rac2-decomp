#include "common.h"
#include "structs/vector.h"
#include "game/render.h"
#include "vector_math.h"
#include "structs/vendor.h"

extern VendorState g_vendor_menu_state;

/* One font glyph: its texture cell, its top offset and its advance. */
typedef struct { u8 u, v; signed char top, adv; } Glyph;

extern Glyph g_font_glyphs_medium[];

/* Prints up to `limit` characters of `text` at (x, y) in the large font, fading each glyph out near the screen edges (USA v2.00). */
void draw_large_text_edge_faded_us2(u64 color, u8 *text, int limit, float x, float y, float scale)
{
    u32 colors[4];
    u32 gray[4];
    Glyph *glyphs;
    VendorState *shop = &g_vendor_menu_state;
    Glyph *g;
    u64 texture;
    int count = 0;
    float size;
    float top;
    float dx;
    float dy;
    double distance;
    int left;
    int right;
    int shade;
    int tint;
    u8 *cursor;
    u32 argb;
    int accent;

    texture = GetEffectTextureDescriptor(2);
    size = scale * 16.0f;
    glyphs = g_font_glyphs_medium;
    color &= 0xFFFFFF;
    if (limit == 0 || *text == 0)
        return;
    cursor = text;
    do {
        if (glyphs[*cursor].adv != 0) {
            top = IntToFloat(glyphs[*cursor].top) * scale;
            if (shop->mode == 2) {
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
            left <<= 24;
            if (right < 0)
                right = 0;
            right <<= 24;
            accent = (u8)(*cursor + 0x80) < 0x28;
            colors[0] = left | color;
            colors[1] = right | color;
            colors[2] = left | color;
            colors[3] = right | color;
            if (accent) {
                g = (Glyph *)((((u8)*cursor + 0x40) << 2) + (int)glyphs);
                dx = IntToFloat(g->adv) * scale;
                dy = IntToFloat(g->top) * scale;
                EmitTexturedRectangle(x + dx, y + dy, size, size, g->u, g->v, 16, 16, colors, texture);
            }
            if (*cursor < 0x20) {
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
            } else if (*cursor > 0x20) {
                EmitTexturedRectangle(x, y + top, size, size, glyphs[*cursor].u, glyphs[*cursor].v, 16, 16,
                              colors, texture);
            }
            x += IntToFloat(glyphs[*cursor].adv) * scale;
        }
        count++;
        if (count == limit)
            break;
        cursor++;
    } while (*cursor != 0);
}
