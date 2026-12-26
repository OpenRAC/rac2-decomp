#ifndef PVARS_BARLOW_LINKED_FADE_H
#define PVARS_BARLOW_LINKED_FADE_H

#include "common.h"

/*
 * Class 3425.
 * Its update: barlow_linked_fade_out_update.
 */
typedef struct BarlowLinkedFadeVars {
    /* 0x00 */ u32 unk_00;
    /* 0x04 */ u8 pad_04[0xC];
    /* 0x10 */ u32 unk_10;
    /* 0x14 */ u8 pad_14[0xC];
} BarlowLinkedFadeVars;

typedef char BarlowLinkedFadeVarsSizeCheck[(sizeof(BarlowLinkedFadeVars) == 0x20) ? 1 : -1];

#endif /* PVARS_BARLOW_LINKED_FADE_H */
