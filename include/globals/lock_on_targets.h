#ifndef GLOBALS_LOCK_ON_TARGETS_H
#define GLOBALS_LOCK_ON_TARGETS_H
#include "common.h"
#include "structs/vector.h"

/* One entry of g_lock_on_targets: L08Target array. */
typedef struct LockOnTargets {
    /* 0x000 */ VecQuad pos;
    /* 0x010 */ void *owner;
    /* 0x014 */ f32 dist;
    /* 0x018 */ s32 unk_018;
    /* 0x01C */ s32 unk1_C;
    /* 0x020 */ s32 valid;
    /* 0x024 */ u8 pad_024[0xC];
} LockOnTargets;

#endif
