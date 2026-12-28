#ifndef STRUCTS_TEXT_JAPANESE_FONT_H
#define STRUCTS_TEXT_JAPANESE_FONT_H

#include "common.h"

/*
 * The letters of the Japanese release. Every letter is one byte: the kana have the codes of half-width katakana. A sound
 * mark (dakuten or handakuten) is a letter of its own that is drawn on the letter before it.
 */

/* One letter: where its picture is, how far down it is drawn, and how far the next letter is. */
typedef struct {
    /* 0x00 */ u8 u;
    /* 0x01 */ u8 v;
    /* 0x02 */ s8 top;
    /* 0x03 */ s8 advance;
} JapaneseGlyph;

/* The sound marks. */
#define LETTER_DAKUTEN 0xBD
#define LETTER_HANDAKUTEN 0xBE
#define IS_SOUND_MARK(letter) ((u8)((letter) - LETTER_DAKUTEN) < 2)

/* The entry this many places after a letter says where a sound mark is drawn on it. */
#define GLYPH_MARK_PLACE 0x80

#endif /* STRUCTS_TEXT_JAPANESE_FONT_H */
