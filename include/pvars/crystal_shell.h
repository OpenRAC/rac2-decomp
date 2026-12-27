#ifndef PVARS_CRYSTAL_SHELL_H
#define PVARS_CRYSTAL_SHELL_H

#include "structs/moby_blocks.h"

/*
 * Class 2410 (MOBY_CLASS_DESERT_CRYSTAL_SHELL).
 * Its update: crystal_shell_update_damage.
 */
typedef struct CrystalShellVars {
    /* 0x00 */ MobyBlocks blocks;
    /* 0x20 */ TargetInfo info;
    /* 0x50 */ ColorFade fade;
    /* 0x60 */ u8 pad_60[0x10];
} CrystalShellVars;

typedef char CrystalShellVarsSizeCheck[(sizeof(CrystalShellVars) == 0x70) ? 1 : -1];

#endif /* PVARS_CRYSTAL_SHELL_H */
