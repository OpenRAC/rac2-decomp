#ifndef PVARS_OOZLA_ITEM_VENDOR_H
#define PVARS_OOZLA_ITEM_VENDOR_H

#include "structs/moby_blocks.h"

#include "common.h"

struct Moby;

/*
 * Class 2766. The one who sells the item of Oozla.
 * Its update: UpdateItemVendorMoby.
 */
typedef struct OozlaItemVendorVars {
    /* 0x000 */ JointTurn head_turn;
    /* 0x080 */ JointTurn neck_turn;
    /* 0x100 */ f32 look_target[4];
    /* 0x110 */ u8 pad_110[0x4];
    /* 0x114 */ s32 hero_look_timer; /* it looks at the player as long as this runs */
    /* 0x118 */ s32 look_timer; /* until it looks somewhere else */
    /* 0x11C */ u8 pad_11C[0x2];
    /* 0x11E */ u16 anim_timer; /* until it moves while it stands and waits */
    /* 0x120 */ s32 cuboid; /* the player is greeted here */
    /* 0x124 */ u8 pad_124[0x4];
    /* 0x128 */ struct Moby *child; /* class 3454, held in its hand */
    /* 0x12C */ s32 camera; /* shown after the sale, -1 for none */
} OozlaItemVendorVars;

#endif /* PVARS_OOZLA_ITEM_VENDOR_H */
