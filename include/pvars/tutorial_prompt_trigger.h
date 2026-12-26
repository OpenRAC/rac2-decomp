#ifndef PVARS_TUTORIAL_PROMPT_TRIGGER_H
#define PVARS_TUTORIAL_PROMPT_TRIGGER_H

#include "common.h"

/*
 * Class 3106.
 * Its update: tutorial_prompt_trigger_update.
 */
typedef struct TutorialPromptTriggerVars {
    /* 0x00 */ s32 cuboid_index_00;
    /* 0x04 */ s32 cuboid_index_04;
    /* 0x08 */ s32 cuboid_index_08;
    /* 0x0C */ s32 cuboid_index_0C;
    /* 0x10 */ s32 cuboid_index_10;
    /* 0x14 */ s32 watched_group;
    /* 0x18 */ s32 cuboid_index_18;
    /* 0x1C */ s32 cuboid_index_1C;
} TutorialPromptTriggerVars;

typedef char TutorialPromptTriggerVarsSizeCheck[(sizeof(TutorialPromptTriggerVars) == 0x20) ? 1 : -1];

#endif /* PVARS_TUTORIAL_PROMPT_TRIGGER_H */
