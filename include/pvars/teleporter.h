#ifndef PVARS_TELEPORTER_H
#define PVARS_TELEPORTER_H

#include "common.h"

/* Moby.state */
enum TeleporterState {
    TELEPORTER_WAITS = 1,
    TELEPORTER_OPENS = 2, /* and asks where to */
    TELEPORTER_STARTS = 3,
    TELEPORTER_CLOSES = 4,
    TELEPORTER_FADES_OUT = 5, /* the hero */
    TELEPORTER_FADES_IN = 6 /* the hero arrives */
};

/*
 * Class 3168 (MOBY_CLASS_TELEPORTER_2).
 * Its update: teleporter_update_l02.
 */
typedef struct TeleporterVars {
    /* 0x00 */ s32 primary;
    /* 0x04 */ s32 secondary;
    /* 0x08 */ s32 key;
    /* 0x0C */ s32 secondary_key;
    /* 0x10 */ s32 selector;
    /* 0x14 */ f32 door_moby;
    /* 0x18 */ u8 pad_18[0x8];
    /* 0x20 */ f32 distance;
    /* 0x24 */ f32 open_amount;
    /* 0x28 */ f32 rate_a;
    /* 0x2C */ f32 rate_b;
    /* 0x30 */ s32 reserved30;
    /* 0x34 */ f32 beam_height;
    /* 0x38 */ s32 chunk;
    /* 0x3C */ f32 opacity;
    /* 0x40 */ s32 variant;
    /* 0x44 */ u8 pad_44[0xC];
} TeleporterVars;

typedef char TeleporterVarsSizeCheck[(sizeof(TeleporterVars) == 0x50) ? 1 : -1];

#endif /* PVARS_TELEPORTER_H */
