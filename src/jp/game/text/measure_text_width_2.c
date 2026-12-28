#include "common.h"
#include "structs/text/japanese_font.h"

/* Adds up the widths of the letters in a piece of text. A sound mark (dakuten or handakuten) stands on the
   letter before it, so it adds only the part that sticks out. */
s32 measure_text_width_jp(u8 *text, s32 length, JapaneseGlyph *glyphs)
{
    s32 width = 0;
    s32 i = 0;
    u8 *p;

    if (length != 0 && text[0] != 0) {
        p = text;
        do {
            s32 advance = glyphs[*p].advance;

            if (advance != 0) {
                if (IS_SOUND_MARK(*p)) {
                    s32 end = width + (glyphs[p[-1] + GLYPH_MARK_PLACE].advance - glyphs[p[-1]].advance + 4 +
                                       (*p == LETTER_HANDAKUTEN));

                    width = end;
                } else {
                    width += advance;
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
