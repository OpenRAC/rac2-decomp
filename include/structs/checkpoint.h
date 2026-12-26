#ifndef STRUCTS_CHECKPOINT_H
#define STRUCTS_CHECKPOINT_H
#include "common.h"

/*
 * What a level remembers. Names are rac1-decomp's (include/structs/checkpoint.h, GPL-3.0), which has the
 * same two copies for each level; the offsets are read by RAC2's own code.
 */

/* A few bytes of a moby that must stay as they are after the hero dies. */
typedef struct MobyStateEntry {
    /* 0x0 */ s32 offset;
    /* 0x4 */ s32 value;
    /* 0x8 */ u16 size; /* in bytes */
    /* 0xA */ s16 in_moby; /* 1: offset is in the moby, else in its variables */
    /* 0xC */ s16 uid; /* of the moby */
    /* 0xE */ s16 oclass;
} MobyStateEntry;

typedef struct MobyStates {
    /* 0x000 */ s32 count;
    /* 0x004 */ MobyStateEntry entries[64];
    /* 0x404 */ u8 gone[0x800]; /* by Moby.uid: 0 no, 1 yes, else yes and it belongs to mission n - 2 */
} MobyStates;

/* Where and how the hero comes back after they die: g_level_checkpoint, a copy of g_level_state (level_capture_checkpoint_state). */
typedef struct CheckpointState {
    /* 0x000 */ s32 valid;
    /* 0x004 */ u8 pad_004[0xC];
    /* 0x010 */ f32 hero_position[4];
    /* 0x020 */ f32 hero_rot[4];
    /* 0x030 */ s32 hero_light[2]; /* Moby.light of the hero */
    /* 0x038 */ s32 reverb_depth;
    /* 0x03C */ u8 reverb[3]; /* type, delay, feedback */
    /* 0x03F */ u8 fog_color[3];
    /* 0x042 */ u8 pad_042[2];
    /* 0x044 */ f32 fog[4]; /* its distances and how strong it is there */
    /* 0x054 */ s32 vehicle_mode;
    /* 0x058 */ void *hero_moby;
    /* 0x05C */ s32 condition_anim;
    /* 0x060 */ MobyStates mobys;
    /* 0xC64 */ s32 music_track;
    /* 0xC68 */ s32 map_mode;
    /* 0xC6C */ u8 pad_C6C[4];
} CheckpointState;

#endif
