#ifndef STRUCTS_MOBY_ANIM_H
#define STRUCTS_MOBY_ANIM_H

#include "common.h"

struct MobyClass;

/* A second animation that plays on some joints of a moby, over its own one (allocate_moby_animation_slot). There are
   six of them, in g_moby_animation_slots_l03. A moby has them in a list that starts at Moby.anim_slots. */
typedef struct MobyAnimSlot {
    s16 joints;               /* 0x00 which joints: a row of the class's joint lists */
    s16 joint_count; /* 0x02 rows of `pose`, 48 bytes each */
    u8 used;                  /* 0x04 */
    u8 events;                /* 0x05 MOBY_ANIM_* of this frame */
    u8 has_pose[2]; /* 0x06 1 when that frame is built into pose_buffers, 0 when it is read from the class */
    f32 weight; /* 0x08 0 does not show, 1 hides the moby's own animation */
    void *joint_list; /* 0x0C */
    void *pose; /* 0x10 */
    struct MobyClass *pclass; /* 0x14 */
    void *class_header; /* 0x18 class whose sequences it plays while has_pose is set */
    struct MobyAnimSlot *next; /* 0x1C */
    u8 frame; /* 0x20 blends from this frame of seq */
    u8 next_frame; /* 0x21 to this frame of next_seq */
    u8 seq; /* 0x22 */
    u8 next_seq; /* 0x23 */
    f32 blend; /* 0x24 0 to 1 between the two */
    f32 speed; /* 0x28 */
    f32 blend_rate; /* 0x2C */
    s16 seq_changed; /* 0x30 */
    u8 blending; /* 0x32 */
    u8 blend_started; /* 0x33 */
    s32 releasing; /* 0x34 1 fades it out and frees it */
    char *pose_buffers[2]; /* 0x38 */
} MobyAnimSlot;
typedef char moby_anim_slot_size[(sizeof(MobyAnimSlot) == 0x40) ? 1 : -1];

#define MOBY_ANIM_NEXT_FRAME 1
#define MOBY_ANIM_LOOPED 2

#endif /* STRUCTS_MOBY_ANIM_H */
