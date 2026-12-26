#ifndef PVARS_LINKED3840_H
#define PVARS_LINKED3840_H

#include "common.h"

/*
 * Class 3840.
 * Its update: UpdateLinkedMobyFade.
 */
typedef struct Linked3840Vars {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ s16 unk_08;
    /* 0x0A */ s16 unk_0A;
    /* 0x0C */ s16 unk_0C;
    /* 0x0E */ s16 unk_0E;
    /* 0x10 */ s32 sound;
    /* 0x14 */ u8 pad_14[0xC];
} Linked3840Vars;

typedef char Linked3840VarsSizeCheck[(sizeof(Linked3840Vars) == 0x20) ? 1 : -1];

#endif /* PVARS_LINKED3840_H */
