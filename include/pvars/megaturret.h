#ifndef PVARS_MEGATURRET_H
#define PVARS_MEGATURRET_H

#include "common.h"
#include "structs/moby.h"

struct Moby;

/* Moby.state */
enum MegaturretState {
    MEGATURRET_IS_THROWN = 1,
    MEGATURRET_OPENS = 2,
    MEGATURRET_LOOKS_FOR_TARGET = 3,
    MEGATURRET_SHOOTS = 4,
    MEGATURRET_CLOSES = 5,
    MEGATURRET_WAITS = 6, /* closed: too many are open */
    MEGATURRET_SINKS = 7,
    MEGATURRET_EXPLODES = 8,
    MEGATURRET_IS_GONE = 9
};

/*
 * Class 4967 (MOBY_CLASS_MEGATURRET).
 * Its update: megaturret_update.
 */
typedef struct MegaturretVars {
    /* 0x00 */ f32 velocity[4];
    /* 0x10 */ f32 initial[4];
    /* 0x20 */ f32 barrel_offset[4];
    /* 0x30 */ f32 next[4];
    /* 0x40 */ s32 life_timer; /* it explodes at 0; each shot sets it again */
    /* 0x44 */ s32 burst_frames;
    /* 0x48 */ s32 target_slot;
    /* 0x4C */ s16 trigger;
    /* 0x4E */ s8 list_slot;
    /* 0x4F */ s8 flight_effect;
    /* 0x50 */ s32 recoil_frames;
    /* 0x54 */ s32 unk_54;
    /* 0x58 */ u8 pad_58[0x4];
    /* 0x5C */ f32 recoil;
    /* 0x60 */ s32 shot_delay;
    /* 0x64 */ struct Moby *target;
    /* 0x68 */ s32 damage;
    /* 0x6C */ s32 ride_slot; /* its place in g_megaturret_ride_mobys */
    /* 0x70 */ struct Moby *attached; /* what it stands on */
    /* 0x74 */ f32 last_x;
    /* 0x78 */ f32 last_y;
    /* 0x7C */ f32 last_z;
} MegaturretVars;

#endif /* PVARS_MEGATURRET_H */
