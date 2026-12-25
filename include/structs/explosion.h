#ifndef STRUCTS_EXPLOSION_H
#define STRUCTS_EXPLOSION_H

#include "structs/moby.h"

/*
 * The own data of the mobys that make an explosion. SpawnExplosion, flare_spawn, part_create_flash
 * and part_spawn_limited_blast fill it in; the part_spawn_*explosion* functions read it.
 */
typedef struct {
    /* 0x00 */ s16 life; /* 60 frames */
    /* 0x02 */ s16 timer; /* the same at the start */
    /* 0x04 */ s16 flash_frames; /* 0: it is out of view (assumed) */
    /* 0x06 */ u8 unk_06[2];
    /* 0x08 */ f32 double_scale;
    /* 0x0C */ f32 quadruple_scale;
    /* 0x10 */ f32 flash_step; /* 1 / flash_frames (assumed) */
    /* 0x14 */ f32 scale;
    /* 0x18 */ s32 has_flash; /* set to 0 when the camera does not look at it (assumed) */
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ s32 puff_count; /* each with a large faint one behind it */
    /* 0x24 */ s32 puff_count_2;
    /* 0x28 */ s32 puff_count_3;
    /* 0x2C */ s32 glow_count; /* slow puffs that turn towards the camera's side */
    /* 0x30 */ s32 trail_count;
    /* 0x34 */ s32 has_shockwave;
    /* 0x38 */ s32 unk_38; /* part_spawn_explosion_burst_with_drift: whether to make its sound (assumed) */
    /* 0x3C */ s32 unk_3C; /* the owner, the slot of part_spawn_limited_blast, or: not 0, no shockwave */
    /* 0x40 */ u8 unk_40[4];
    /* 0x44 */ f32 unk_44;
    /* 0x48 */ s32 texture;
} ExplosionVars;

/* The colours that the explosions pass are 0xBBGGRR. */

#define PER_SECOND 0.016666668f /* 1 / 60: from units a second to units a frame */
#define EXPLOSION_GRAVITY 0.00405555591f /* 14.6 units a second, each second */

/* Angles in radians. */
#define DEGREES_15 0.26179942f
#define DEGREES_80 1.3962636f
#define DEGREES_90 1.5707965f

#endif /* STRUCTS_EXPLOSION_H */
