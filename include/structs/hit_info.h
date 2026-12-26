#ifndef STRUCTS_HIT_INFO_H
#define STRUCTS_HIT_INFO_H

#include "structs/moby.h"
#include "structs/vector.h"

/*
 * A hit as its sender describes it, for CollLine, QueueMobyImpact and other collision queries. It is the Impact of
 * structs/impact.h from its push on. rac1-decomp's names (include/structs/hit_message.h, GPL-3.0).
 */
typedef struct HitInfo {
    Vec4 push; /* 0x00: which way it pushes; w is HIT_PUSH_MARK */
    Moby *source; /* 0x10: the moby that sends it */
    s32 flags; /* 0x14 */
    u8 kind; /* 0x18 */
    u8 strength; /* 0x19 */
    u16 source_class; /* 0x1A: Moby.oclass of the weapon */
    f32 damage; /* 0x1C */
    s32 has_push; /* 0x20: 1: push is set */
    f32 second_damage; /* 0x24: the same as damage here (assumed) */
    s32 pad_28;
    s32 pad_2C;
} HitInfo;

/* HitInfo.push.w when the sender chose the push. */
#define HIT_PUSH_MARK 5627.925f

#endif /* STRUCTS_HIT_INFO_H */
