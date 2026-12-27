#ifndef PVARS_FIELD_OVERRIDE_H
#define PVARS_FIELD_OVERRIDE_H

#include "structs/vector.h"
#include "common.h"
#include "structs/cam_override.h"

/*
 * Class 2329.
 * Its update: cam_override_moby_update. While the hero is in the cuboid and the watched group is there, its
 * settings go into a camera override. -1 (0 for the four bytes): leave that setting alone.
 */
typedef struct FieldOverrideVars {
    /* 0x00 */ s32 cuboid_index;
    /* 0x04 */ f32 dist;
    /* 0x08 */ f32 height;
    /* 0x0C */ f32 z_ofs;
    /* 0x10 */ f32 elv;
    /* 0x14 */ f32 fov;
    /* 0x18 */ f32 slide_fac;
    /* 0x1C */ s16 strafe;
    /* 0x1E */ s16 disable_user_cam;
    /* 0x20 */ u8 priority;
    /* 0x21 */ u8 active;
    /* 0x22 */ u8 look_dir_lock;
    /* 0x23 */ u8 look_dir_release;
    /* 0x24 */ s16 lock_timer;
    /* 0x26 */ s16 lock_timer_default;
    /* 0x28 */ s32 is_active;
    /* 0x2C */ CamOverride *camera;
    /* 0x30 */ Vec4 dir;
    /* 0x40 */ s32 watched_group;
    /* 0x44 */ u8 pad_44[0xC];
} FieldOverrideVars;

typedef char FieldOverrideVarsSizeCheck[(sizeof(FieldOverrideVars) == 0x50) ? 1 : -1];

#endif /* PVARS_FIELD_OVERRIDE_H */
