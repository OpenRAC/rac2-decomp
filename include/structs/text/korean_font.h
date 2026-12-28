#ifndef STRUCTS_TEXT_KOREAN_FONT_H
#define STRUCTS_TEXT_KOREAN_FONT_H

#include "common.h"

/*
 * Text of the Korean release. A letter has one byte (0x01 to 0xBF), or two when the first is 0xFC or more.
 * The one-byte letters are in a table for each font. The two-byte ones are Korean letters, 18 pixels
 * wide and high, in rows of 28 on their own pictures.
 */
typedef struct KoreanGlyph {
    /* 0x00 */ s16 u;
    /* 0x02 */ s16 v;
    /* 0x04 */ s16 top;
    /* 0x06 */ s16 advance;
} KoreanGlyph;

#define KOREAN_LETTER_FIRST_BYTE 0xFC
#define ONE_BYTE_LETTER_END 0xC0
#define KOREAN_LETTER_SIZE 18
#define KOREAN_LETTERS_PER_ROW 28

#endif /* STRUCTS_TEXT_KOREAN_FONT_H */
