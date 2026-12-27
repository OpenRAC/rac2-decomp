#ifndef PVARS_HERO_SHIP_H
#define PVARS_HERO_SHIP_H

#include "common.h"

struct Moby;

/* The ship that the player flies. See structs/ship_flight.h. */
typedef struct HeroShipVars {
    /* 0x000 */ f32 aim_side; /* where the crosshair is, across the ship */
    /* 0x004 */ f32 aim_up;
    /* 0x008 */ s16 laser_delay;
    /* 0x00A */ s16 missile_delay;
    /* 0x00C */ f32 lean; /* -1 to 1, follows the pitch */
    /* 0x010 */ f32 lean_speed;
    /* 0x014 */ struct Moby *next_target; /* the missiles lock on to it */
    /* 0x018 */ struct Moby *target; /* locked */
    /* 0x01C */ s32 lock_frames;
    /* 0x020 */ f32 aim_point[4]; /* the crosshair */
    /* 0x030 */ u8 pad_030[0x4];
    /* 0x034 */ s32 boost_frames; /* up to 8 while the boost is on */
    /* 0x038 */ f32 speed; /* per frame */
    /* 0x03C */ f32 acceleration;
    /* 0x040 */ struct Moby *pieces[5]; /* what hangs on the ship, 0: not there */
    /* 0x054 */ u8 pad_054[0x3C];
    /* 0x090 */ f32 hit_point[4]; /* where it touched something, for the sparks */
    /* 0x0A0 */ u8 pad_0A0[0x8];
    /* 0x0A8 */ s16 mine_delay;
    /* 0x0AA */ u8 pad_0AA[0x2];
    /* 0x0AC */ struct Moby *piece_5;
    /* 0x0B0 */ u8 pad_0B0[0x140];
    /* 0x1F0 */ struct Moby *pieces_6[7];
    /* 0x20C */ s32 torpedo_delay;
    /* 0x210 */ s32 nuke_delay;
    /* 0x214 */ s32 rumble; /* -1: none */
    /* 0x218 */ s32 rumble_delay;
    /* 0x21C */ s32 respawn_cuboids[9]; /* -1: none */
    /* 0x240 */ f32 aim_distance;
    /* 0x244 */ f32 aim_side_scale;
    /* 0x248 */ f32 aim_up_scale;
    /* 0x24C */ f32 lean_down_scale;
    /* 0x250 */ f32 side_offset; /* how far a turn moves the ship from the middle */
    /* 0x254 */ f32 up_offset;
    /* 0x258 */ f32 bank_scale;
    /* 0x25C */ f32 aim_spring_length;
    /* 0x260 */ u8 pad_260[0xC];
    /* 0x26C */ s32 lock_sound_played;
    /* 0x270 */ s32 lock_voice; /* -1: none */
    /* 0x274 */ struct Moby *pieces_13[2];
    /* 0x27C */ f32 reticle_angle;
} HeroShipVars;

#endif /* PVARS_HERO_SHIP_H */
