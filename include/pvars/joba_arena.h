#ifndef PVARS_JOBA_ARENA_H
#define PVARS_JOBA_ARENA_H

#include "structs/moby_blocks.h"
#include "structs/cam_override.h"

struct Moby;

/*
 * Class 3466.
 * Its update: arena_controller_update.
 */
typedef struct JobaArenaVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ u8 hit_info[16];
    /* 0x060 */ u8 unk_060;
    /* 0x061 */ u8 pad_061[0x8];
    /* 0x069 */ u8 unk_069;
    /* 0x06A */ u8 pad_06A[0x6];
    /* 0x070 */ s16 unk_070;
    /* 0x072 */ s16 unk_072;
    /* 0x074 */ u8 pad_074[0xC];
    /* 0x080 */ f32 unk_080;
    /* 0x084 */ f32 unk_084;
    /* 0x088 */ u8 pad_088[0x4];
    /* 0x08C */ f32 unk_08C;
    /* 0x090 */ f32 beam_sizes[4];
    /* 0x0A0 */ f32 beam_levels[4];
    /* 0x0B0 */ f32 row_x[4];
    /* 0x0C0 */ s32 crowd_list;
    /* 0x0C4 */ s32 enemy_group;
    /* 0x0C8 */ u8 pad_0C8[0x8];
    /* 0x0D0 */ s32 ribbon_phase;
    /* 0x0D4 */ f32 ribbon_level;
    /* 0x0D8 */ f32 weights[10];
    /* 0x100 */ s32 placed[8]; /* enemies of each kind that came into the arena */
    /* 0x120 */ s32 enemy_counts[5];
    /* 0x134 */ s32 kill_counts[3];
    /* 0x140 */ s32 enemies_left;
    /* 0x144 */ f32 round_energy;
    /* 0x148 */ f32 round_health;
    /* 0x14C */ f32 score_now;
    /* 0x150 */ u8 pad_150[0x8];
    /* 0x158 */ s32 entry_cuboid;
    /* 0x15C */ s32 exit_cuboid;
    /* 0x160 */ s32 arena_volume;
    /* 0x164 */ s32 current_door;
    /* 0x168 */ s32 center_cuboid;
    /* 0x16C */ u8 pad_16C[0x4];
    /* 0x170 */ CamOverride *camera_guide;
    /* 0x174 */ s32 enemy_group_a;
    /* 0x178 */ s32 enemy_group_b;
    /* 0x17C */ u8 pad_17C[0x4];
    /* 0x180 */ struct Moby *boss;
    /* 0x184 */ void *watched_enemy;
    /* 0x188 */ s32 challenge_frames;
    /* 0x18C */ s32 spawn_slot;
    /* 0x190 */ s32 action_delay;
    /* 0x194 */ f32 turn_total;
    /* 0x198 */ s32 counter;
    /* 0x19C */ f32 turn_phase;
    /* 0x1A0 */ u8 pad_1A0[0x10];
    /* 0x1B0 */ s32 timer_1B0;
    /* 0x1B4 */ u8 pad_1B4[0x4];
    /* 0x1B8 */ s32 center_moby;
    /* 0x1BC */ f32 previous;
    /* 0x1C0 */ u8 pad_1C0[0x4];
    /* 0x1C4 */ s32 arena_volume_id;
    /* 0x1C8 */ s32 area_path;
    /* 0x1CC */ s32 source_path;
    /* 0x1D0 */ s32 linked_moby;
    /* 0x1D4 */ f32 unk_1D4;
    /* 0x1D8 */ u8 pad_1D8[0x8];
    /* 0x1E0 */ s32 score;
    /* 0x1E4 */ s32 outside_volume;
    /* 0x1E8 */ s16 selected_challenge;
    /* 0x1EA */ s16 timer_1EA;
    /* 0x1EC */ s16 round;
    /* 0x1EE */ s16 timer_1EE;
    /* 0x1F0 */ s16 challenge;
    /* 0x1F2 */ s16 wave;
    /* 0x1F4 */ s16 bar_y;
    /* 0x1F6 */ s16 unk_1F6;
    /* 0x1F8 */ s16 unk_1F8;
    /* 0x1FA */ s16 crowd_mood;
    /* 0x1FC */ u16 spawn_timer;
    /* 0x1FE */ u8 pad_1FE[0x2];
    /* 0x200 */ u16 frames;
    /* 0x202 */ u8 pad_202[0x4E];
    /* 0x250 */ f32 unk_250;
    /* 0x254 */ u8 pad_254[0x2];
    /* 0x256 */ s16 unk_256;
    /* 0x258 */ u8 pad_258[0x28];
    /* 0x280 */ u32 unk_280;
    /* 0x284 */ u32 unk_284;
    /* 0x288 */ u32 unk_288;
    /* 0x28C */ u8 pad_28C[0x14];
    /* 0x2A0 */ s16 used_ids[8];
    /* 0x2B0 */ s16 unk_2B0;
    /* 0x2B2 */ s16 unk_2B2;
    /* 0x2B4 */ u8 pad_2B4[0xA];
    /* 0x2BE */ s16 unk_2BE;
    /* 0x2C0 */ s16 unk_2C0;
    /* 0x2C2 */ u8 pad_2C2[0xE];
    /* 0x2D0 */ s16 unk_2D0;
    /* 0x2D2 */ u8 pad_2D2[0x22];
    /* 0x2F4 */ void *request_key;
    /* 0x2F8 */ u8 pad_2F8[0x4];
    /* 0x2FC */ void *request;
    /* 0x300 */ u8 pad_300[0x10];
} JobaArenaVars;

typedef char JobaArenaVarsSizeCheck[(sizeof(JobaArenaVars) == 0x310) ? 1 : -1];

#endif /* PVARS_JOBA_ARENA_H */
