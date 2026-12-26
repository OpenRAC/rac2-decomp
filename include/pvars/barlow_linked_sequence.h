#ifndef PVARS_BARLOW_LINKED_SEQUENCE_H
#define PVARS_BARLOW_LINKED_SEQUENCE_H

#include "common.h"

/*
 * Class 2544.
 * Its update: linked_sequence_controller_update.
 */
typedef struct BarlowLinkedSequenceVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ s32 camera;
    /* 0x14 */ s32 cuboid;
    /* 0x18 */ s32 kind;
    /* 0x1C */ u8 pad_1C[0x4];
    /* 0x20 */ s32 first_part;
    /* 0x24 */ s32 second_part;
    /* 0x28 */ u8 pad_28[0x48];
    /* 0x70 */ s32 cuboid_index;
    /* 0x74 */ s32 first_actor;
    /* 0x78 */ s32 second_actor;
    /* 0x7C */ u8 pad_7C[0x4];
} BarlowLinkedSequenceVars;

typedef char BarlowLinkedSequenceVarsSizeCheck[(sizeof(BarlowLinkedSequenceVars) == 0x80) ? 1 : -1];

#endif /* PVARS_BARLOW_LINKED_SEQUENCE_H */
