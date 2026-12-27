#ifndef PVARS_HELP_PROMPT_H
#define PVARS_HELP_PROMPT_H

#include "common.h"

/*
 * Class 3120.
 * Its update: help_prompt_update.
 */
typedef struct HelpPromptVars {
    /* 0x00 */ s32 zone[4];
    /* 0x10 */ s32 row;
    /* 0x14 */ s32 hint_zone;
    /* 0x18 */ s32 count;
    /* 0x1C */ u8 pad_1C[0x4];
    /* 0x20 */ s32 target;
    /* 0x24 */ u8 *moby;
    /* 0x28 */ s32 active;
} HelpPromptVars;

#endif /* PVARS_HELP_PROMPT_H */
