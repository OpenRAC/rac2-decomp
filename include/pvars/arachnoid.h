#ifndef PVARS_ARACHNOID_H
#define PVARS_ARACHNOID_H

#include "structs/moby_blocks.h"
#include "structs/vector.h"
#include "structs/wobble_curve.h"

/* ArachnoidVars.beam_state: each of its two beams */
enum ArachnoidBeamState {
    ARACHNOID_BEAM_OFF = 0,
    ARACHNOID_BEAM_READY = 1, /* it goes from one tip to the other */
    ARACHNOID_BEAM_CHARGES = 2,
    ARACHNOID_BEAM_SHOOTS = 3, /* its end goes to beam_target */
    ARACHNOID_BEAM_HOLDS = 4, /* on the moby that it hit */
    ARACHNOID_BEAM_FOLLOWS = 5 /* its start goes to beam_target; then it shoots again from there, or ends */
};

/*
 * Class 2874 (MOBY_CLASS_ARACHNOID).
 * Its update: arachnoid_update.
 */
typedef struct ArachnoidVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ BreakableParts parts;
    /* 0x064 */ u8 pad_064[0xC];
    /* 0x070 */ s16 hit_info;
    /* 0x072 */ u8 pad_072[0xE];
    /* 0x080 */ AimTarget aim;
    /* 0x0A0 */ WobbleCurve beams[2];
    /* 0x1E0 */ f32 velocity[4];
    /* 0x1F0 */ Vec4A beam_target[2];
    /* 0x210 */ Vec4A beam_origin[2];
    /* 0x230 */ f32 beam_hit_position[2][4]; /* of beam_hit, one frame ago */
    /* 0x250 */ f32 orbit_angle;
    /* 0x254 */ f32 speed;
    /* 0x258 */ s32 has_aim;
    /* 0x25C */ s32 aim_target;
    /* 0x260 */ f32 beam_charge[2]; /* 0 to 1 */
    /* 0x268 */ struct Moby *beam_hit[2];
    /* 0x270 */ f32 roll;
    /* 0x274 */ s16 beam_frames[2]; /* in beam_state */
    /* 0x278 */ u16 beam_state[2]; /* enum ArachnoidBeamState */
    /* 0x27C */ s16 beam_repeats[2]; /* how often it went on from its target */
    /* 0x280 */ s32 normal_red;
    /* 0x284 */ s32 normal_green;
    /* 0x288 */ s32 normal_blue;
    /* 0x28C */ s32 has_normal_color;
    /* 0x290 */ s32 sound_index;
    /* 0x294 */ s16 sub_state;
    /* 0x296 */ s16 was_hit;
    /* 0x298 */ s16 move_frames;
    /* 0x29A */ u8 pad_29A[0x6];
    /* 0x2A0 */ JointTurn head_turn;
} ArachnoidVars;

typedef char ArachnoidVarsSizeCheck[(sizeof(ArachnoidVars) == 0x320) ? 1 : -1];

#endif /* PVARS_ARACHNOID_H */
