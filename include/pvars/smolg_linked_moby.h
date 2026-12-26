#ifndef PVARS_SMOLG_LINKED_MOBY_H
#define PVARS_SMOLG_LINKED_MOBY_H

#include "common.h"

/*
 * Class 4869.
 * Its update: linked_moby_group_update.
 */
typedef struct SmolgLinkedMobyVars {
    /* 0x00 */ f32 width;
    /* 0x04 */ f32 height;
    /* 0x08 */ s32 link_flags;
    /* 0x0C */ s32 duration;
    /* 0x10 */ s32 linked_moby;
    /* 0x14 */ s16 target_class;
    /* 0x16 */ s8 new_state;
    /* 0x17 */ s8 watched_state;
    /* 0x18 */ s32 links[10];
    /* 0x40 */ s32 timer;
    /* 0x44 */ f32 start_alpha;
    /* 0x48 */ f32 margin_x;
    /* 0x4C */ f32 margin_z;
    /* 0x50 */ f32 damage;
    /* 0x54 */ u8 pad_54[0xC];
} SmolgLinkedMobyVars;

typedef char SmolgLinkedMobyVarsSizeCheck[(sizeof(SmolgLinkedMobyVars) == 0x60) ? 1 : -1];

#endif /* PVARS_SMOLG_LINKED_MOBY_H */
