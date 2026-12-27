#ifndef PVARS_BLAST_SHELL_H
#define PVARS_BLAST_SHELL_H

#include "common.h"

struct Moby;

/*
 * The shell of a blast.
 * Its function: blast_draw_shell_mesh.
 */
typedef struct BlastShellVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ f32 scale;
    /* 0x14 */ s32 timer;
    /* 0x18 */ f32 growth; /* of the scale, each frame */
    /* 0x1C */ s32 alpha;
    /* 0x20 */ u8 pad_20[0x4];
    /* 0x24 */ s32 flash; /* alpha of the white screen */
    /* 0x28 */ s32 entity_slot; /* from AcquireEntitySlot */
} BlastShellVars;

#endif /* PVARS_BLAST_SHELL_H */
