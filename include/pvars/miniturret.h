#ifndef PVARS_MINITURRET_H
#define PVARS_MINITURRET_H

#include "structs/vector.h"
#include "common.h"
#include "structs/moby.h"

struct Moby;

/* Moby.state */
enum MiniturretState {
    MINITURRET_IS_THROWN = 1,
    MINITURRET_OPENS = 2,
    MINITURRET_AIMS = 3,
    MINITURRET_SHOOTS = 4,
    MINITURRET_CLOSES = 5,
    MINITURRET_WAITS = 6, /* closed, until there is a target */
    MINITURRET_SINKS = 7,
    MINITURRET_EXPLODES = 8,
    MINITURRET_IS_GONE = 9 /* when its last shots are gone */
};

/*
 * Class 4966 (MOBY_CLASS_MINITURRET).
 * Its update: miniturret_glove_update, miniturret_update.
 */
typedef struct MiniturretVars {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ u8 pad_0C[0x4];
    /* 0x10 */ f32 normal[4];
    /* 0x20 */ Vec4 velocity;
    /* 0x30 */ f32 ground_normal[4];
    /* 0x40 */ s32 timer_40;
    /* 0x44 */ s32 unk_44;
    /* 0x48 */ s32 slot;
    /* 0x4C */ s16 trigger;
    /* 0x4E */ u8 list_slot;
    /* 0x4F */ u8 effect_slot;
    /* 0x50 */ s32 recoil_frames;
    /* 0x54 */ s32 unk_54;
    /* 0x58 */ u8 pad_58[0x4];
    /* 0x5C */ f32 timer_5C;
    /* 0x60 */ s32 shot_delay;
    /* 0x64 */ s32 shots;
    /* 0x68 */ struct Moby *target;
    /* 0x6C */ s32 counter;
    /* 0x70 */ struct Moby *attached;
    /* 0x74 */ f32 last_x;
    /* 0x78 */ f32 last_y;
    /* 0x7C */ f32 last_z;
} MiniturretVars;

#endif /* PVARS_MINITURRET_H */
