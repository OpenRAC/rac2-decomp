#ifndef PVARS_SNIVELAK_H
#define PVARS_SNIVELAK_H

#include "structs/moby_blocks.h"

struct Moby;

/* Moby.behavior */
enum SnivelakBehavior {
    SNIVELAK_IS_NOT_STARTED = 0,
    SNIVELAK_FIGHTS = 1,
    SNIVELAK_HAS_TARGET = 2,
    SNIVELAK_WAS_HIT = 3,
    SNIVELAK_IN_AIR = 4,
    SNIVELAK_IS_DEFEATED = 5
};

/* Moby.state */
enum SnivelakState {
    SNIVELAK_WAITS = 1,
    SNIVELAK_WALKS = 2,
    SNIVELAK_SHOOTS = 3, /* small shots from its body */
    SNIVELAK_TURNS = 4,
    SNIVELAK_HOVERS = 5, /* and drops shots on the hero below it */
    SNIVELAK_LOOKS_UP = 6, /* after the hero used a bounce pad */
    SNIVELAK_CHANGES_PLACE = 7,
    SNIVELAK_FIRES_ARMS = 8,
    SNIVELAK_IS_HURT = 9,
    SNIVELAK_GOES_TO_TARGET = 10,
    SNIVELAK_AIMS_LASER = 11,
    SNIVELAK_SMASHES_TARGET = 12,
    SNIVELAK_TAKES_OFF = 13,
    SNIVELAK_THROWS_ROCK = 14,
    SNIVELAK_FIRES_LOBBED_SHOTS = 15,
    SNIVELAK_DROPS = 16, /* back to the ground */
    SNIVELAK_EXPLODES = 17,
    SNIVELAK_FALLS = 18, /* and the last scene starts */
    SNIVELAK_IS_GONE = 19
};

/*
 * Class 3961.
 * Its update: snivelak_update.
 */
typedef struct SnivelakVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ ColorFade fade;
    /* 0x060 */ MoveController move;
    /* 0x150 */ AimTarget aim;
    /* 0x170 */ s32 path;
    /* 0x174 */ s32 body_index;
    /* 0x178 */ s32 entry_area;
    /* 0x17C */ s32 unk_17C;
    /* 0x180 */ s32 unk_180;
    /* 0x184 */ s32 unk_184;
    /* 0x188 */ u8 pad_188[0x8];
    /* 0x190 */ s32 linked_moby;
    /* 0x194 */ s32 exit_area;
    /* 0x198 */ s32 checkpoint_index;
    /* 0x19C */ s32 beam_index;
    /* 0x1A0 */ u8 pad_1A0[0x4];
    /* 0x1A4 */ s32 request_key;
    /* 0x1A8 */ u8 pad_1A8[0x4];
    /* 0x1AC */ s32 request;
    /* 0x1B0 */ s32 effect_id;
    /* 0x1B4 */ s32 effect_arg;
    /* 0x1B8 */ s32 slot;
    /* 0x1BC */ s32 was_hit;
    /* 0x1C0 */ u8 reserved1c0[48];
    /* 0x1F0 */ struct Moby *body;
    /* 0x1F4 */ s32 next_target;
    /* 0x1F8 */ s32 neighbor_1F8;
    /* 0x1FC */ f32 along;
    /* 0x200 */ f32 point[4];
    /* 0x210 */ f32 last_player[4];
    /* 0x220 */ s32 previous_220;
    /* 0x224 */ s32 previous_224;
    /* 0x228 */ s32 neighbor_228;
    /* 0x22C */ s32 previous_22C;
    /* 0x230 */ f32 path_speed;
    /* 0x234 */ f32 turn_velocity;
    /* 0x238 */ struct Moby *first_light;
    /* 0x23C */ struct Moby *second_light;
    /* 0x240 */ s32 gun_side;
    /* 0x244 */ s32 fired;
    /* 0x248 */ f32 next_health;
    /* 0x24C */ Moby *target;
    /* 0x250 */ f32 aim_time;
    /* 0x254 */ f32 aim_blend;
    /* 0x258 */ s32 reserved258;
    /* 0x25C */ s32 aim_timeout;
    /* 0x260 */ s32 frames;
    /* 0x264 */ f32 initial_height;
    /* 0x268 */ f32 rise_speed;
    /* 0x26C */ s32 has_started;
    /* 0x270 */ s32 last_state;
    /* 0x274 */ s32 last_behavior;
    /* 0x278 */ u8 pad_278[0x98];
    /* 0x310 */ u8 speech_played[16];
    /* 0x320 */ u8 taunted;
    /* 0x321 */ u8 reserved321[47];
    /* 0x350 */ s32 voice_delay;
    /* 0x354 */ s32 last_voice_line;
    /* 0x358 */ u8 pad_358[0x4];
    /* 0x35C */ s32 fire_timer;
    /* 0x360 */ Moby *projectile;
    /* 0x364 */ s16 left_used;
    /* 0x366 */ s16 right_used;
    /* 0x368 */ s32 sound;
    /* 0x36C */ s32 body_sound;
    /* 0x370 */ u8 pad_370[0x20];
    /* 0x390 */ JointTurn body_turn;
} SnivelakVars;

typedef char SnivelakVarsSizeCheck[(sizeof(SnivelakVars) == 0x410) ? 1 : -1];

#endif /* PVARS_SNIVELAK_H */
