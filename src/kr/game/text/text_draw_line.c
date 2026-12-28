#include "common.h"
#include "structs/gs_packet.h"
#include "structs/text/korean_font.h"
#include "vector_math.h"
#include "game/render.h"

/* Adapted from RAC1 draw.c func_001F6668_r (GPL-3.0), the FontPrint counterpart. A Korean letter has two bytes.
   Its pictures are 18 by 18 pixels, on two texture pages. */

extern int g_text_flag_enabled;
extern int g_screen_flag_enabled MACRO_ADDR;
extern int g_text_color_table[8] __attribute__((sda));
extern u64 GetEffectTextureDescriptor_kr(int);
extern void AppendSubpixelTexturedScreenQuad_kr(float, float, float, float, s32, s32, s32, s32, u64, u64);
extern void gfx_draw_clamped_quad_kr(float, float, float, float, s32, s32, s32, s32, u64, u64);

/* Draws a line of text one letter at a time. Special bytes change the color or add little icons. */
void text_draw_line_kr(s32 x, s32 y, u64 color, u8 *text, s32 character_limit, u64 texture,
                      KoreanGlyph *glyphs)
{
    s32 i;
    u8 *letter;
    u8 character;
    s32 gray_value;
    s32 gray_color;
    s32 level;
    u64 page;

    if (g_text_flag_enabled == 0) {
        g_text_color_table[0] = color;
    }
    VU1_addGSregister(GS_REG_TEST, GS_TEST_NO_ALPHA(0) | GS_FAIL_COLOUR | GS_DEPTH_ALWAYS);
    i = 0;
    for (; i != character_limit && text[i] != 0; i++) {
        letter = &text[i];
        /* Bytes 8..15 select a palette color, preserving the current alpha. */
        if ((u8)(*letter - 8) < 8) {
            if (g_screen_flag_enabled != 0) {
                color &= 0xFF000000;
                color |= g_text_color_table[*letter - 8] & 0xFFFFFF;
            }
        } else {
            if (*letter >= KOREAN_LETTER_FIRST_BYTE) {
                s32 index = (*letter - KOREAN_LETTER_FIRST_BYTE) * 0xF4 - 10;
                u8 second = letter[1];
                s8 low;
                s32 row, u;

                index += second;
                low = second;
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
                DrawTexturedQuad(x, y, KOREAN_LETTER_SIZE, KOREAN_LETTER_SIZE, u, row * KOREAN_LETTER_SIZE,
                                 KOREAN_LETTER_SIZE, KOREAN_LETTER_SIZE, color, page);
                x += KOREAN_LETTER_SIZE;
                i++;
            } else if (*letter < ONE_BYTE_LETTER_END) {
                character = *letter;
                if (glyphs[character].advance != 0) {
                    /* Control glyphs use 24-pixel grayscale sprites. */
                    if (*letter < 0x20) {
                        gray_value =
                            (s32)((color & 0xFF) + ((color >> 8) & 0xFF) + ((color >> 16) & 0xFF));
                        level = gray_value / 3;
                        gray_color = (s32)(color & 0xFF000000);
                        gray_color += level << 16;
                        gray_color += level << 8;
                        gray_value = level + gray_color;
                        DrawTexturedQuad(x, y + glyphs[*letter].top, 24, 16, glyphs[*letter].u,
                                           glyphs[*letter].v, 24, 16, gray_value, GetEffectTextureDescriptor_kr(3));
                    } else if (*letter > 0x20) {
                        s32 drop = 0;

                        /* Marks after a Korean letter are one pixel lower. */
                        if (*letter < 0x40 && (*letter == '.' || *letter == ',' || *letter == '?' || *letter == '!') &&
                            i >= 3)
                            drop = letter[-2] >= KOREAN_LETTER_FIRST_BYTE;
                        DrawTexturedQuad(x, y + glyphs[*letter].top + drop, 16, 16, glyphs[*letter].u,
                                           glyphs[*letter].v, 16, 16, color, GetEffectTextureDescriptor_kr(2));
                    }
                    x += glyphs[*letter].advance;
                }
            }
        }
    }
}

/* Draws text letter by letter at a chosen size. */
void FontPrintScaled_kr(float x, float y, u64 color, u8 *text, s32 character_limit, float scale, u64 texture,
                      KoreanGlyph *glyphs)
{
    s32 i;
    u8 *letter;
    s32 gray_value;
    s32 gray_color;
    s32 level;
    u64 page;
    float size, offset;

    if (scale == 1.0f) {
        text_draw_line_kr((s32)(x + 0.5f), (s32)(y + 0.5f), color, text, character_limit, texture, glyphs);
        return;
    }
    if (g_text_flag_enabled == 0) {
        g_text_color_table[0] = color;
    }
    size = scale * 16.0f;
    for (i = 0; i != character_limit && text[i] != 0; i++) {
        letter = &text[i];
        /* Bytes 8..15 select a palette color, preserving the current alpha. */
        if ((u8)(*letter - 8) < 8) {
            if (g_screen_flag_enabled != 0) {
                color &= 0xFF000000;
                color |= g_text_color_table[*letter - 8] & 0xFFFFFF;
            }
        } else {
            offset = IntToFloat(glyphs[*letter].top) * scale;
            if (*letter >= KOREAN_LETTER_FIRST_BYTE) {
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
                AppendSubpixelTexturedScreenQuad_kr(x, y, offset, offset, u, row * KOREAN_LETTER_SIZE, KOREAN_LETTER_SIZE,
                                 KOREAN_LETTER_SIZE, color, page);
                x += offset;
                i++;
            } else if (*letter < ONE_BYTE_LETTER_END) {
                if (glyphs[*letter].advance != 0) {
                    /* Control glyphs use 24-pixel grayscale sprites. */
                    if (*letter < 0x20) {
                        gray_value =
                            (s32)((color & 0xFF) + ((color >> 8) & 0xFF) + ((color >> 16) & 0xFF));
                        level = gray_value / 3;
                        gray_color = (s32)(color & 0xFF000000);
                        gray_color += level << 16;
                        gray_color += level << 8;
                        gray_value = level + gray_color;
                        page = GetEffectTextureDescriptor_kr(3);
                        gfx_draw_clamped_quad_kr(x, y + offset, scale * 24.0f, scale * 16.0f, glyphs[*letter].u,
                                         glyphs[*letter].v, 24, 16, gray_value, page);
                    } else if (*letter > 0x20) {
                        /* Marks after a Korean letter are one pixel lower. */
                        if (*letter < 0x40 &&
                            (*letter == '.' || *letter == ',' || *letter == '?' || *letter == '!') && i >= 3 &&
                            letter[-2] >= KOREAN_LETTER_FIRST_BYTE)
                            offset += scale;
                        page = GetEffectTextureDescriptor_kr(2);
                        gfx_draw_clamped_quad_kr(x, y + offset, size, size, glyphs[*letter].u, glyphs[*letter].v, 16, 16,
                                         color, page);
                    }
                    x += IntToFloat(glyphs[*letter].advance) * scale;
                }
            }
        }
    }
}
