#ifndef PVARS_CLOUD_BODY_H
#define PVARS_CLOUD_BODY_H

#include "common.h"

struct Moby;

/*
 * Class 4552.
 * Its update: cloud_body_update.
 */
typedef struct CloudBodyVars {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ struct Moby *shadow;
    /* 0x08 */ u8 pad_08[0x8];
} CloudBodyVars;

typedef char CloudBodyVarsSizeCheck[(sizeof(CloudBodyVars) == 0x10) ? 1 : -1];

#endif /* PVARS_CLOUD_BODY_H */
