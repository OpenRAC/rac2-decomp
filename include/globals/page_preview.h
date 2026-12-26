#ifndef GLOBALS_PAGE_PREVIEW_H
#define GLOBALS_PAGE_PREVIEW_H
#include "common.h"

/* The record of g_page_preview: timer and item fields. */
typedef struct PagePreview {
    /* 0x000 */ u8 pad_000[0x34];
    /* 0x034 */ s32 item;
    /* 0x038 */ s32 unk_038;
    /* 0x03C */ s32 timer;
} PagePreview;

#endif
