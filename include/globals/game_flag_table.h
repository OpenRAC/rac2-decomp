#ifndef GLOBALS_GAME_FLAG_TABLE_H
#define GLOBALS_GAME_FLAG_TABLE_H
#include "common.h"

/* The record of g_game_flag_table: flag byte array. */
typedef struct GameFlagTable {
    /* 0x000 */ u8 pad_000[0x3];
    /* 0x003 */ u8 active;
    /* 0x004 */ u8 pad_004[0x2];
    /* 0x006 */ u8 first;
    /* 0x007 */ u8 second;
    /* 0x008 */ u8 pad_008[0x5E];
    /* 0x066 */ u8 completions[4];
    /* 0x06A */ u8 pad_06A[0x1];
    /* 0x06B */ u8 completions_06B[4];
    /* 0x06F */ u8 pad_06F[0x6];
    /* 0x075 */ u8 intro;
    /* 0x076 */ u8 timers;
    /* 0x077 */ u8 pad_077[0x5];
    /* 0x07C */ u8 hint;
    /* 0x07D */ u8 pad_07D[0x7];
    /* 0x084 */ u8 first_084;
    /* 0x085 */ u8 pad_085[0x1];
    /* 0x086 */ u8 second_086;
    /* 0x087 */ u8 pad_087[0x2];
    /* 0x089 */ u8 third;
    /* 0x08A */ u8 pad_08A[0x12];
    /* 0x09C */ u8 bits;
    /* 0x09D */ u8 pad_09D[0x5];
    /* 0x0A2 */ u8 seen;
} GameFlagTable;

#endif
