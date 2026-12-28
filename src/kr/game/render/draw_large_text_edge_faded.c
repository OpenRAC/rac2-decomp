#include "common.h"
#include "structs/vector.h"
#include "structs/text/korean_font.h"
#include "game/render.h"
#include "vector_math.h"
#include "structs/vendor.h"

extern VendorState g_vendor_menu_state;
extern KoreanGlyph g_font_glyphs_medium_kr[];
extern u64 GetEffectTextureDescriptor_kr(int);

/* Prints up to `limit` characters of `text` at (x, y), fading each letter out near the screen edges. */
void draw_large_text_edge_faded_kr(u64 color, u8 *text, int limit, float x, float y, float scale)
{
    u32 colors[4];
    u32 gray[4];
    KoreanGlyph *glyphs;
    u64 texture, page;
    int i;
    u8 code;
    float size, offset;
    double distance;
    int left, right;
    s32 gray_value, gray_color, level;
    u8 *letter;
    u32 first;

    texture = GetEffectTextureDescriptor_kr(1);
    size = scale * 16.0f;
    glyphs = g_font_glyphs_medium_kr;
    color &= 0xFFFFFF;
    for (i = 0; i != limit && text[i] != 0; i++) {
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
        do {
            if (left < 0)
                left = 0;
            letter = &text[i];
            if (right < 0)
                right = 0;
            code = *letter;
        } while (0);
        gray_value = color;
        right <<= 24;
        left <<= 24;
        colors[0] = left | gray_value;
        colors[1] = right | gray_value;
        colors[2] = left | gray_value;
        colors[3] = right | gray_value;
        if (code >= KOREAN_LETTER_FIRST_BYTE) {
            s32 index = (*letter - KOREAN_LETTER_FIRST_BYTE) * 0xF4 - 10;
            s8 low;
            s32 row, u;

            index += letter[1];
            low = letter[1];
            /* The codes that have another meaning are not in the pictures. */
            if ((u8)low == 1)
                index += 0x22;
            if ((u8)low >= 0x26)
                index--;
            if ((u8)low >= 0x5D)
                index--;
            page = texture;
            row = index / KOREAN_LETTERS_PER_ROW;
            u = index % KOREAN_LETTERS_PER_ROW * KOREAN_LETTER_SIZE;
            if (row >= KOREAN_LETTERS_PER_ROW) {
                row -= KOREAN_LETTERS_PER_ROW;
                page = GetEffectTextureDescriptor_kr(2);
            }
            offset = 18.0f;
            offset *= scale;
            EmitTexturedRectangle(x, y, offset, offset, u, row * KOREAN_LETTER_SIZE, KOREAN_LETTER_SIZE,
                             KOREAN_LETTER_SIZE, colors, page);
            x += offset;
            i++;
        } else if (code < ONE_BYTE_LETTER_END) {
            if (glyphs[*letter].advance != 0) {
                offset = IntToFloat(glyphs[*letter].top) * scale;
                /* Control glyphs use 24-pixel grayscale sprites. */
                if (*letter < 0x20) {
                    first = colors[0];
                    gray_value = (first & 0xFF) + ((first >> 8) & 0xFF) + ((first >> 16) & 0xFF);
                    level = gray_value / 3;
                    gray_color = (s32)(first & 0xFF000000);
                    gray_color += level << 16;
                    gray_color += level << 8;
                    gray_value = level + gray_color;
                    gray[0] = gray_value;
                    gray[1] = gray_value;
                    gray[2] = gray_value;
                    gray[3] = gray_value;
                    page = GetEffectTextureDescriptor_kr(3);
                    EmitTexturedRectangle(x, y + offset, scale * 24.0f, scale * 16.0f, glyphs[*letter].u,
                                     glyphs[*letter].v, 24, 16, gray, page);
                } else if (*letter > 0x20) {
                    /* Marks after a Korean letter are one pixel lower. */
                    if (*letter < 0x40 &&
                        (*letter == '.' || *letter == ',' || *letter == '?' || *letter == '!') && i >= 3 &&
                        letter[-2] >= KOREAN_LETTER_FIRST_BYTE)
                        offset += scale;
                    page = GetEffectTextureDescriptor_kr(2);
                    EmitTexturedRectangle(x, y + offset, size, size, glyphs[*letter].u, glyphs[*letter].v, 16, 16,
                                     colors, page);
                }
                x += IntToFloat(glyphs[*letter].advance) * scale;
            }
        }
    }
}
