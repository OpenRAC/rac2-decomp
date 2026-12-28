#include "common.h"
#include "structs/text/korean_font.h"

/* Adds up the widths of the letters in a piece of text, using a letter table. */
s32 measure_text_width_kr(u8 *text, s32 length, KoreanGlyph *glyphs)
{
    s32 width = 0, i = 0;
    u8 *p;

    if (length != 0 && text[0] != 0) {
        p = text;
        do {
            if (*p >= KOREAN_LETTER_FIRST_BYTE) {
                p++;
                i++;
                width += KOREAN_LETTER_SIZE;
            } else if (*p < ONE_BYTE_LETTER_END) {
                s32 advance = glyphs[*p].advance;
                if (advance != 0)
                    width += advance;
            }
            i++;
            p++;
            if (i == length)
                break;
        } while (*p != 0);
    }
    return width;
}
