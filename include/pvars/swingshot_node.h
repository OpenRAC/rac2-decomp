#ifndef PVARS_SWINGSHOT_NODE_H
#define PVARS_SWINGSHOT_NODE_H

#include "common.h"

/* Moby.state */
enum SwingshotNodeState {
    SWINGSHOT_NODE_IS_READY = 1,
    SWINGSHOT_NODE_IS_HIDDEN = 2 /* until its mission or moby is done */
};

/*
 * Classes 758 (MOBY_CLASS_SWINGSHOT_NODE), 803 (MOBY_CLASS_SWINGSHOT_NODE_2).
 * Its update: swingshot_node_update. The first 0x38 bytes are rac1-decomp's SwingTargetVars.
 */
typedef struct SwingshotNodeVars {
    /* 0x00 */ s32 toggled; /* not 0 turns a target that pulls off, and one to swing from on */
    /* 0x04 */ f32 length; /* of the rope; for a pull, where it ends */
    /* 0x08 */ s32 hangs_after;
    /* 0x0C */ f32 max_speed;
    /* 0x10 */ f32 first_max_speed; /* instead of max_speed, for swing_max_speed */
    /* 0x14 */ f32 swing_max_speed; /* one of the two above, set when the hero starts to swing */
    /* 0x18 */ u8 pad_18[0x4];
    /* 0x1C */ s32 clip_volume; /* no target while the hero is in it; < 0 for none */
    /* 0x20 */ f32 max_range; /* here and in the three rope_ fields 0 takes the normal value */
    /* 0x24 */ f32 rope_spring;
    /* 0x28 */ f32 rope_damping;
    /* 0x2C */ f32 rope_max_speed;
    /* 0x30 */ s32 needed_mission;
    /* 0x34 */ s32 fixed_direction; /* the hero swings only along the target's own direction */
    /* 0x38 */ f32 turn_velocity;
    /* 0x3C */ s32 linked_moby;
} SwingshotNodeVars;

typedef char SwingshotNodeVarsSizeCheck[(sizeof(SwingshotNodeVars) == 0x40) ? 1 : -1];

#endif /* PVARS_SWINGSHOT_NODE_H */
