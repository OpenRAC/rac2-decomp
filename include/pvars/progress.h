#ifndef PVARS_PROGRESS_H
#define PVARS_PROGRESS_H

#include "common.h"

/*
 * Class 3114.
 * Its update: tabora_progress_update.
 */
typedef struct ProgressVars {
    /* 0x00 */ s32 cuboid;
    /* 0x04 */ s32 second_index;
    /* 0x08 */ s32 first_index;
    /* 0x0C */ s32 area;
    /* 0x10 */ f32 start_position[4];
    /* 0x20 */ s32 replacement_index;
    /* 0x24 */ s32 bolt_index;
    /* 0x28 */ u8 pad_28[0x4];
    /* 0x2C */ s32 linked_moby;
    /* 0x30 */ s32 extra_index;
    /* 0x34 */ u8 pad_34[0xC];
} ProgressVars;

typedef char ProgressVarsSizeCheck[(sizeof(ProgressVars) == 0x40) ? 1 : -1];

#endif /* PVARS_PROGRESS_H */
