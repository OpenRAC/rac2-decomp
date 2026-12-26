#ifndef PVARS_SNIVELAK_H
#define PVARS_SNIVELAK_H

#include "structs/moby_blocks.h"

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
    /* 0x178 */ u8 pad_178[0x18];
    /* 0x190 */ s32 linked_moby;
    /* 0x194 */ u8 pad_194[0x4];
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
    /* 0x1C0 */ u8 pad_1C0[0x30];
    /* 0x1F0 */ void *body;
    /* 0x1F4 */ s32 next_target;
    /* 0x1F8 */ s32 neighbor_1F8;
    /* 0x1FC */ f32 along;
    /* 0x200 */ f32 point[4];
    /* 0x210 */ u8 pad_210[0x10];
    /* 0x220 */ s32 previous_220;
    /* 0x224 */ s32 previous_224;
    /* 0x228 */ s32 neighbor_228;
    /* 0x22C */ s32 previous_22C;
    /* 0x230 */ f32 path_speed;
    /* 0x234 */ f32 turn_velocity;
    /* 0x238 */ void *first_light;
    /* 0x23C */ void *second_light;
    /* 0x240 */ s32 gun_side;
    /* 0x244 */ u8 pad_244[0x4];
    /* 0x248 */ f32 next_health;
    /* 0x24C */ Moby *target;
    /* 0x250 */ u8 pad_250[0x10];
    /* 0x260 */ s32 frames;
    /* 0x264 */ f32 initial_height;
    /* 0x268 */ s32 rise_speed;
    /* 0x26C */ s32 has_started;
    /* 0x270 */ s32 last_state;
    /* 0x274 */ s32 last_behavior;
    /* 0x278 */ u8 pad_278[0x98];
    /* 0x310 */ u8 speech_played[16];
    /* 0x320 */ u8 pad_320[0x30];
    /* 0x350 */ s32 voice_delay;
    /* 0x354 */ s32 last_voice_line;
    /* 0x358 */ u8 pad_358[0x10];
    /* 0x368 */ s32 sound;
    /* 0x36C */ u8 pad_36C[0x24];
    /* 0x390 */ JointTurn body_turn;
} SnivelakVars;

typedef char SnivelakVarsSizeCheck[(sizeof(SnivelakVars) == 0x410) ? 1 : -1];

#endif /* PVARS_SNIVELAK_H */
