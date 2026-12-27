#ifndef PVARS_MAKTAR_NEBULA_ARENA_H
#define PVARS_MAKTAR_NEBULA_ARENA_H

#include "common.h"
#include "structs/cam_override.h"

struct Moby;

/*
 * Class 2905.
 * Its update: UpdateArenaController.
 */
typedef struct MaktarNebulaArenaVars {
    /* 0x000 */ u8 pad_000[0x40];
    /* 0x040 */ s32 fighter_group;
    /* 0x044 */ s32 enemy_group;
    /* 0x048 */ u8 pad_048[0x8];
    /* 0x050 */ s32 attack_turns[4]; /* how many more enemies of each kind may attack now */
    /* 0x060 */ s32 alive_count;
    /* 0x064 */ f32 health_sum;
    /* 0x068 */ f32 round_health;
    /* 0x06C */ f32 score_now;
    /* 0x070 */ s32 console_cuboid;
    /* 0x074 */ s32 entry_cuboid;
    /* 0x078 */ s32 exit_cuboid;
    /* 0x07C */ s32 arena_volume;
    /* 0x080 */ s32 outside_volume;
    /* 0x084 */ s32 wave_index;
    /* 0x088 */ u32 center_cuboid;
    /* 0x08C */ s32 camera_cuboid;
    /* 0x090 */ s32 placed[6]; /* enemies of each kind that came into the arena */
    /* 0x0A8 */ struct Moby *squads[5]; /* the carriers that bring the enemies in */
    /* 0x0BC */ u32 best_time;
    /* 0x0C0 */ CamOverride *camera;
    /* 0x0C4 */ s32 crate_group_a;
    /* 0x0C8 */ s32 crate_group_b;
    /* 0x0CC */ s32 teleporter_group; /* the crates come in through these */
    /* 0x0D0 */ struct Moby *boss;
    /* 0x0D4 */ s32 challenge_frames;
    /* 0x0D8 */ s32 spawn_slot;
    /* 0x0DC */ u8 pad_0DC[0x8];
    /* 0x0E4 */ s32 action_delay;
    /* 0x0E8 */ f32 time_total;
    /* 0x0EC */ s32 unk_0EC;
    /* 0x0F0 */ u8 pad_0F0[0x10];
    /* 0x100 */ s32 timer_100;
    /* 0x104 */ u8 pad_104[0x4];
    /* 0x108 */ s32 first_visit_moby; /* switched on at the first visit */
    /* 0x10C */ s32 end_moby;
    /* 0x110 */ s32 score;
    /* 0x114 */ u8 pad_114[0x4];
    /* 0x118 */ s16 selected_challenge;
    /* 0x11A */ s16 timer_11A;
    /* 0x11C */ s16 unwrapped_index;
    /* 0x11E */ u16 reload_time;
    /* 0x120 */ s16 challenge;
    /* 0x122 */ s16 wave;
    /* 0x124 */ s16 bar_y;
    /* 0x126 */ s16 unk_126;
    /* 0x128 */ s16 unk_128;
    /* 0x12A */ u8 pad_12A[0xA6];
    /* 0x1D0 */ s16 said_lines[40]; /* set once the announcer has said the line */
    /* 0x220 */ s32 fight_music;
    /* 0x224 */ s32 outside_music;
    /* 0x228 */ s32 fight_music_value;
    /* 0x22C */ s32 outside_music_value;
    /* 0x230 */ s32 boss_music;
    /* 0x234 */ s32 boss_music_value;
    /* 0x238 */ u8 pad_238[0x8];
} MaktarNebulaArenaVars;

typedef char MaktarNebulaArenaVarsSizeCheck[(sizeof(MaktarNebulaArenaVars) == 0x240) ? 1 : -1];

#endif /* PVARS_MAKTAR_NEBULA_ARENA_H */
