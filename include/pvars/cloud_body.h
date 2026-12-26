#ifndef PVARS_CLOUD_BODY_H
#define PVARS_CLOUD_BODY_H

#include "common.h"

/*
 * Class 4552.
 * Its update: cloud_body_update.
 */
typedef struct CloudBodyVars {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ u8 pad_04[0xC];
} CloudBodyVars;

typedef char CloudBodyVarsSizeCheck[(sizeof(CloudBodyVars) == 0x10) ? 1 : -1];

#endif /* PVARS_CLOUD_BODY_H */
