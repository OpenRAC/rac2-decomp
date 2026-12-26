#ifndef GLOBALS_PREVIEW_CHOICES_H
#define GLOBALS_PREVIEW_CHOICES_H
#include "common.h"

/* One entry of g_preview_choices: selection mask/required bits. */
typedef struct PreviewChoices {
    /* 0x000 */ s32 unk_000;
    /* 0x004 */ s32 display_choice;
    /* 0x008 */ s32 selection_mask;
    /* 0x00C */ s32 required_bits;
    /* 0x010 */ s32 icon;
} PreviewChoices;

#endif
