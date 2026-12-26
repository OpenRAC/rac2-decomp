#ifndef GLOBALS_PAGE_SAVE_QUESTION_H
#define GLOBALS_PAGE_SAVE_QUESTION_H
#include "common.h"

/* The record of g_page_save_question: SaveScreen compared to screen. */
typedef struct PageSaveQuestion {
    /* 0x000 */ s8 unk_000[300];
    /* 0x12C */ s32 unk_12C;
    /* 0x130 */ s8 unk_130[64];
    /* 0x170 */ s32 unk_170;
} PageSaveQuestion;

#endif
