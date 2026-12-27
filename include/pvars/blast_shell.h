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
    /* 0x14 */ u8 pad_14[0x8];
    /* 0x1C */ s32 alpha;
} BlastShellVars;

#endif /* PVARS_BLAST_SHELL_H */
