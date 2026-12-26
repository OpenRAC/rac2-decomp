#ifndef PVARS_PORTAL_H
#define PVARS_PORTAL_H

#include "common.h"

/*
 * Class 3062.
 * Its update: portal_update.
 */
typedef struct PortalVars {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ s32 linked_moby;
    /* 0x08 */ u8 pad_08[0x8];
    /* 0x10 */ s32 second_record;
    /* 0x14 */ s32 first_record;
    /* 0x18 */ u8 pad_18[0x6];
    /* 0x1E */ s16 is_done;
    /* 0x20 */ f32 start_position[4];
    /* 0x30 */ f32 start_rotation[4];
} PortalVars;

typedef char PortalVarsSizeCheck[(sizeof(PortalVars) == 0x40) ? 1 : -1];

#endif /* PVARS_PORTAL_H */
