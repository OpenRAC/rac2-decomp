#ifndef PVARS_SWINGSHOT_NODE_H
#define PVARS_SWINGSHOT_NODE_H

#include "common.h"

/*
 * Classes 758 (MOBY_CLASS_SWINGSHOT_NODE), 803 (MOBY_CLASS_SWINGSHOT_NODE_2).
 * Its update: swingshot_node_update.
 */
typedef struct SwingshotNodeVars {
    /* 0x00 */ u8 pad_00[0x30];
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ u8 pad_34[0x8];
    /* 0x3C */ s32 unk_3C;
} SwingshotNodeVars;

typedef char SwingshotNodeVarsSizeCheck[(sizeof(SwingshotNodeVars) == 0x40) ? 1 : -1];

#endif /* PVARS_SWINGSHOT_NODE_H */
