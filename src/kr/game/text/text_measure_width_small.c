#include "common.h"
#include "structs/text/korean_font.h"

/* Adds up the widths of the letters in a piece of text drawn at a scale. */
s32 text_measure_width_small_2_kr(u8 *text, s32 length, KoreanGlyph *glyphs, f32 scale)
{
    f32 width = 0.0f;
    s32 i = 0;

    if (length != 0 && *text != 0) {
        do {
            if (*text >= KOREAN_LETTER_FIRST_BYTE) {
                text++;
                i++;
                width += scale * (f32)KOREAN_LETTER_SIZE;
            } else if (*text < ONE_BYTE_LETTER_END) {
                s32 advance = glyphs[*text].advance;
                if (advance != 0)
                    width += (f32)advance * scale;
            }
            i++;
            if (i == length) {
                text++;
                break;
            }
            text++;
        } while (*text != 0);
    }
    return (s32)width;
}
