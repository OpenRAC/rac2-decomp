#ifndef PVARS_ENDAKO_BOSS_H
#define PVARS_ENDAKO_BOSS_H

#include "structs/moby_blocks.h"
#include "structs/cam_override.h"

struct Moby;

/* Moby.state */
enum EndakoBossState {
    ENDAKO_BOSS_WAITS = 1,
    ENDAKO_BOSS_FLIES_ALONG_PATH = 2,
    ENDAKO_BOSS_ENDS_PATH = 3,
    ENDAKO_BOSS_WAITS_FOR_PLAYER = 4,
    ENDAKO_BOSS_STARTS_FIGHT = 5,
    ENDAKO_BOSS_STANDS = 6,
    ENDAKO_BOSS_PREPARES_SHOT = 7,
    ENDAKO_BOSS_SHOOTS = 8,
    ENDAKO_BOSS_PREPARES_THROW = 10,
    ENDAKO_BOSS_THROWS = 11,
    ENDAKO_BOSS_FIRES_BEAM = 12,
    ENDAKO_BOSS_IS_HIT = 13,
    ENDAKO_BOSS_FALLS = 14,
    ENDAKO_BOSS_DIES = 15
};

/*
 * Class 3210.
 * Its update: endako_boss_update.
 */
typedef struct EndakoBossVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ AimTarget aim;
    /* 0x070 */ ColorFade fade;
    /* 0x080 */ s32 group;
    /* 0x084 */ u8 pad_084[0x4];
    /* 0x088 */ s32 entry_path;
    /* 0x08C */ u8 pad_08C[0x8];
    /* 0x094 */ s32 cuboid_index;
    /* 0x098 */ u8 pad_098[0xC];
    /* 0x0A4 */ s32 linked_moby;
    /* 0x0A8 */ s32 linked_moby_2;
    /* 0x0AC */ s32 wake_list;
    /* 0x0B0 */ s32 request_key_B0;
    /* 0x0B4 */ s32 request_key_B4;
    /* 0x0B8 */ s32 request;
    /* 0x0BC */ u8 pad_0BC[0x10];
    /* 0x0CC */ f32 lean;
    /* 0x0D0 */ u8 pad_0D0[0x1];
    /* 0x0D1 */ u8 unk_0D1;
    /* 0x0D2 */ u8 pad_0D2[0x3E];
    /* 0x110 */ JointTurn joint0_turn;
    /* 0x190 */ JointTurn joint1_turn;
    /* 0x210 */ JointTurn child_turn;
    /* 0x290 */ f32 base_position[4];
    /* 0x2A0 */ f32 base_rotation[4];
    /* 0x2B0 */ u8 pad_2B0[0x8];
    /* 0x2B8 */ f32 fall_start_z;
    /* 0x2BC */ u8 pad_2BC[0x4];
    /* 0x2C0 */ f32 bob_phase;
    /* 0x2C4 */ struct Moby *eased_child;
    /* 0x2C8 */ CamOverride *camera_override;
    /* 0x2CC */ void *path;
    /* 0x2D0 */ f32 blend;
    /* 0x2D4 */ s32 area;
    /* 0x2D8 */ s32 path_target;
    /* 0x2DC */ s32 path_point;
    /* 0x2E0 */ s32 timer_2E0;
    /* 0x2E4 */ u32 timer_2E4;
    /* 0x2E8 */ f32 gauge_min;
    /* 0x2EC */ f32 gauge_max;
    /* 0x2F0 */ f32 gauge;
    /* 0x2F4 */ f32 gauge_step;
    /* 0x2F8 */ f32 left_speed;
    /* 0x2FC */ f32 right_speed;
    /* 0x300 */ f32 bob_height;
    /* 0x304 */ f32 hover_height;
    /* 0x308 */ u8 attack_choices;
    /* 0x309 */ u8 attack_skips;
    /* 0x30A */ u8 attack_skips_2;
    /* 0x30B */ u8 attack_skips_3;
    /* 0x30C */ u8 pad_30C[0x8];
    /* 0x314 */ s32 table[1];
    /* 0x318 */ u8 pad_318[0x8];
    /* 0x320 */ s32 start_point;
    /* 0x324 */ u8 pad_324[0xC];
    /* 0x330 */ s32 side;
    /* 0x334 */ f32 threshold;
    /* 0x338 */ f32 rotor_angle;
    /* 0x33C */ s32 timer_33C;
    /* 0x340 */ struct Moby *targets[8];
    /* 0x360 */ u8 pad_360[0x5C];
    /* 0x3BC */ s32 shot_count;
    /* 0x3C0 */ s16 has_fallen;
    /* 0x3C2 */ s16 lane;
    /* 0x3C4 */ f32 base_turn_velocity;
    /* 0x3C8 */ f32 base_tilt_velocity;
    /* 0x3CC */ s32 sound;
    /* 0x3D0 */ u8 pad_3D0[0x38];
    /* 0x408 */ s32 voice_delay;
    /* 0x40C */ s32 slot_index;
    /* 0x410 */ u16 voice_3_done;
    /* 0x412 */ u8 pad_412[0x1];
    /* 0x413 */ u8 voice_3_done_2;
    /* 0x414 */ u8 pad_414[0x6];
    /* 0x41A */ u8 voice_10_done;
    /* 0x41B */ u8 pad_41B[0x2];
    /* 0x41D */ u8 voice_13_done;
    /* 0x41E */ u8 pad_41E[0x2];
} EndakoBossVars;

typedef char EndakoBossVarsSizeCheck[(sizeof(EndakoBossVars) == 0x420) ? 1 : -1];

#endif /* PVARS_ENDAKO_BOSS_H */
