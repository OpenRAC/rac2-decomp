#include "common.h"
#include "structs/text/japanese_font.h"

/* Measures how wide text is when it is drawn at a chosen size. */
s32 text_measure_width_small_2_jp(u8 *text, s32 length, JapaneseGlyph *glyphs, float scale)
{
    float width = 0.0f;
    s32 i = 0;
    u8 *p;

    if (length != 0 && text[0] != 0) {
        p = text;
        do {
            s32 advance = glyphs[*p].advance;

            if (advance != 0) {
                if (IS_SOUND_MARK(*p)) {
                    float end = width + (glyphs[p[-1] + GLYPH_MARK_PLACE].advance - glyphs[p[-1]].advance + 4 +
                                         (*p == LETTER_HANDAKUTEN)) * scale;

                    width = end;
                } else {
                    width += advance * scale;
                }
            }
            i++;
            p++;
            if (i == length)
                break;
        } while (*p != 0);
    }
    return width;
}
