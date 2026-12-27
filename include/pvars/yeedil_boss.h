#ifndef PVARS_YEEDIL_BOSS_H
#define PVARS_YEEDIL_BOSS_H

#include "structs/moby_blocks.h"

struct Moby;

/* Moby.state */
enum YeedilBossState {
    YEEDIL_BOSS_STANDS = 1,
    YEEDIL_BOSS_HOLDS_ORB = 2,
    YEEDIL_BOSS_JUMPS = 3,
    YEEDIL_BOSS_CHASES = 4,
    YEEDIL_BOSS_LOBS_OBJECT = 5,
    YEEDIL_BOSS_MOVES = 6, /* then goes on to next_state */
    YEEDIL_BOSS_FIRES_SHOTS = 7,
    YEEDIL_BOSS_LOBS_SHOTS = 8,
    YEEDIL_BOSS_FIRES_GROUP_SHOT = 9,
    YEEDIL_BOSS_FIRES_AT_PLAYER = 10,
    YEEDIL_BOSS_FIRES_DAMAGE_SHOTS = 11,
    YEEDIL_BOSS_SENDS_MINIONS = 12,
    YEEDIL_BOSS_STEPS_ASIDE = 13, /* while the minions fight */
    YEEDIL_BOSS_WATCHES_MINIONS = 14,
    YEEDIL_BOSS_FALLS = 15,
    YEEDIL_BOSS_ATTACKS_CLOSE = 16,
    YEEDIL_BOSS_DIES = 17,
    YEEDIL_BOSS_STARTS_ENDING = 18,
    YEEDIL_BOSS_PLAYS_ENDING = 19,
    YEEDIL_BOSS_ENDS_ENDING = 20,
    YEEDIL_BOSS_OPENS_MENU = 21,
    YEEDIL_BOSS_WAITS_FOR_MENU = 22,
    YEEDIL_BOSS_WANDERS = 24,
    YEEDIL_BOSS_GESTURES = 25
};

/*
 * Class 4576.
 * Its update: yeedil_boss_update.
 */
typedef struct YeedilBossVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ MoveController move;
    /* 0x140 */ HitReaction reaction;
    /* 0x1F0 */ AimTarget aim;
    /* 0x210 */ void *wall_path;
    /* 0x214 */ u8 pad_214[0x4];
    /* 0x218 */ s32 wave_group;
    /* 0x21C */ s32 group_21C;
    /* 0x220 */ s32 aim_target;
    /* 0x224 */ s32 groups[3];
    /* 0x230 */ s32 path_index;
    /* 0x234 */ s32 area_path;
    /* 0x238 */ s32 child_index;
    /* 0x23C */ s32 group_23C;
    /* 0x240 */ s32 group_index;
    /* 0x244 */ s32 group_244;
    /* 0x248 */ s32 cuboid;
    /* 0x24C */ u8 pad_24C[0x4];
    /* 0x250 */ JointTurn joint0_turn;
    /* 0x2D0 */ u8 pad_2D0[0x1500];
    /* 0x17D0 */ f32 aim_offset_x;
    /* 0x17D4 */ f32 offset_y;
    /* 0x17D8 */ s32 unk_17D8;
    /* 0x17DC */ u8 pad_17DC[0x4];
    /* 0x17E0 */ f32 home[4];
    /* 0x17F0 */ f32 camera_turn_speed;
    /* 0x17F4 */ s32 previous_mode;
    /* 0x17F8 */ s32 choice;
    /* 0x17FC */ struct Moby *prey;
    /* 0x1800 */ f32 tilt;
    /* 0x1804 */ f32 grab_turn;
    /* 0x1808 */ s32 last_frame;
    /* 0x180C */ s32 state_delay;
    /* 0x1810 */ s32 timer_1810;
    /* 0x1814 */ u8 pad_1814[0x14];
    /* 0x1828 */ f32 next_health;
    /* 0x182C */ s32 stage;
    /* 0x1830 */ s32 hit_count;
    /* 0x1834 */ s32 next_state;
    /* 0x1838 */ f32 attack_angle;
    /* 0x183C */ s32 target_class;
    /* 0x1840 */ s32 blink_delay;
    /* 0x1844 */ u8 pad_1844[0x4];
    /* 0x1848 */ s32 timer_1848;
    /* 0x184C */ s32 attack_mask;
    /* 0x1850 */ Moby *linked_moby;
    /* 0x1854 */ s32 sound;
    /* 0x1858 */ s32 group_index_1858;
    /* 0x185C */ u8 pad_185C[0x214];
} YeedilBossVars;

typedef char YeedilBossVarsSizeCheck[(sizeof(YeedilBossVars) == 0x1A70) ? 1 : -1];

#endif /* PVARS_YEEDIL_BOSS_H */
