#ifndef PVARS_SANDFLY_H
#define PVARS_SANDFLY_H

#include "structs/moby_blocks.h"

/* Moby.state */
enum SandflyState {
    SANDFLY_STARTS = 0,
    SANDFLY_WAITS = 1,
    SANDFLY_DIGS = 2, /* behavior 0: up, 1: down */
    SANDFLY_WAITS_TO_RISE = 3,
    SANDFLY_LEAPS = 4,
    SANDFLY_TAKES_OFF = 5,
    SANDFLY_WANDERS = 6,
    SANDFLY_HUNTS = 7,
    SANDFLY_ATTACKS = 8,
    SANDFLY_IS_HIT = 9,
    SANDFLY_DIES = 10
};

/*
 * Class 4095 (MOBY_CLASS_MUTANT_SANDFLY).
 * Its update: sandfly_update.
 */
typedef struct SandflyVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ HitReaction reaction;
    /* 0x100 */ u8 pad_100[0x20];
    /* 0x120 */ f32 home[4];
    /* 0x130 */ u8 pad_130[0x14];
    /* 0x144 */ s32 attack_kind;
    /* 0x148 */ u8 pad_148[0x8];
    /* 0x150 */ f32 goal[4];
    /* 0x160 */ f32 offset_x;
    /* 0x164 */ f32 offset_y;
    /* 0x168 */ s32 fly_height;
    /* 0x16C */ f32 angle;
    /* 0x170 */ f32 movement[4];
    /* 0x180 */ s32 moby_index_180;
    /* 0x184 */ s32 moby_index_184;
    /* 0x188 */ u8 update_distance;
    /* 0x189 */ u8 unk_189;
    /* 0x18A */ u8 has_landed;
    /* 0x18B */ u8 attack_step;
    /* 0x18C */ u8 unk_18C;
    /* 0x18D */ u8 plane_list_index;
    /* 0x18E */ u8 pad_18E[0x2];
    /* 0x190 */ s32 face_box_index_190;
    /* 0x194 */ s32 zone;
    /* 0x198 */ s32 edge_box_index_198;
    /* 0x19C */ s32 face_box_index_19C;
    /* 0x1A0 */ s32 fly_zone;
    /* 0x1A4 */ s32 edge_box_index_1A4;
    /* 0x1A8 */ s32 path;
    /* 0x1AC */ s32 moby_index_1AC;
    /* 0x1B0 */ f32 lowest_z;
    /* 0x1B4 */ f32 ground_z;
    /* 0x1B8 */ s16 timer;
    /* 0x1BA */ s16 life;
    /* 0x1BC */ s16 attack_delay;
    /* 0x1BE */ s16 stuck_frames;
    /* 0x1C0 */ f32 speed;
    /* 0x1C4 */ f32 turn_velocity;
    /* 0x1C8 */ f32 pitch_velocity;
    /* 0x1CC */ void *group_count;
    /* 0x1D0 */ f32 ground_offset;
    /* 0x1D4 */ f32 height;
    /* 0x1D8 */ u8 pad_1D8[0x88];
} SandflyVars;

typedef char SandflyVarsSizeCheck[(sizeof(SandflyVars) == 0x260) ? 1 : -1];

#endif /* PVARS_SANDFLY_H */
