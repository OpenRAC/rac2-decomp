#ifndef PVARS_LINKED3840_H
#define PVARS_LINKED3840_H

#include "common.h"

/*
 * Class 3840.
 * Its update: UpdateLinkedMobyFade.
 */
typedef struct Linked3840Vars {
    /* 0x00 */ s32 group_flag;
    /* 0x04 */ f32 fade;
    /* 0x08 */ s16 width;
    /* 0x0A */ s16 height;
    /* 0x0C */ s16 turn;
    /* 0x0E */ s16 light;
    /* 0x10 */ s32 sound;
    /* 0x14 */ u8 pad_14[0xC];
} Linked3840Vars;

typedef char Linked3840VarsSizeCheck[(sizeof(Linked3840Vars) == 0x20) ? 1 : -1];

#endif /* PVARS_LINKED3840_H */
