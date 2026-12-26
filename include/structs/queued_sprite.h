#ifndef STRUCTS_QUEUED_SPRITE_H
#define STRUCTS_QUEUED_SPRITE_H

#include "common.h"

/* From rac1-decomp (include/structs/queued_sprite.h, GPL-3.0): only what the code here uses. */

/* A picture to draw in front of everything: the sight of a weapon, at a place in the level or in the middle of the
   screen (queue_sprite). */
typedef struct QueuedSprite {
    f32 pos[4]; /* 0x00 in the level */
    f32 size; /* 0x10 */
    s32 color; /* 0x14 */
    s32 texture; /* 0x18 for GetEffectTex */
    f32 angle; /* 0x1C */
    struct Moby *moby; /* 0x20 it is not drawn when this one is gone */
    s16 is_at_pos; /* 0x24 else it is in the middle of the screen */
    s16 count; /* 0x26 */
    f32 angle_step; /* 0x28 */
    s32 shape; /* 0x2C enum QueuedSpriteShape */
} QueuedSprite;

/* All callers of queue_sprite get SPRITE_ONE. */
enum QueuedSpriteShape {
    SPRITE_FAN = 0, /* `count` of them, each turned a bit more */
    SPRITE_FOUR_QUARTERS = 1, /* the picture is one quarter; the others are its mirror pictures */
    SPRITE_ONE = 2
};

#endif /* STRUCTS_QUEUED_SPRITE_H */
