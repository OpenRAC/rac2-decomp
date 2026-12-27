#ifndef STRUCTS_CAM_OVERRIDE_H
#define STRUCTS_CAM_OVERRIDE_H

#include "common.h"
#include "structs/vector.h"

/*
 * One of the 32 camera overrides (g_cam_override_slots). Code that wants the follow camera to
 * behave in another way for a while takes one with cam_alloc_override_slot and gives it back with
 * cam_end_override. Each frame cam_update_overrides uses the active one with the highest priority.
 * A float below 0 leaves that setting alone.
 * The names up to lock_timer_default are the game's own: cam_override_moby_apply prints
 * "set dist", "set zOfs", "set disableUserCam" and so on.
 */
typedef struct CamOverride {
    /* 0x00 */ f32 dist; /* how far the camera stays from the hero */
    /* 0x04 */ f32 height;
    /* 0x08 */ f32 z_ofs; /* height of the point it looks at */
    /* 0x0C */ f32 elv; /* elevation angle */
    /* 0x10 */ f32 fov;
    /* 0x14 */ f32 slide_fac;
    /* 0x18 */ u8 strafe; /* the camera slides with the hero and does not pull back */
    /* 0x19 */ u8 slide;
    /* 0x1A */ s16 disable_user_cam; /* the stick does not turn the camera */
    /* 0x1C */ u8 priority;
    /* 0x1D */ u8 active;
    /* 0x1E */ u8 look_dir_lock; /* turn to dir */
    /* 0x1F */ u8 look_dir_release; /* turn to dir, but let the stick win for lock_timer_default ticks */
    /* 0x20 */ Vec4 dir;
    /* 0x30 */ s16 lock_timer;
    /* 0x32 */ s16 lock_timer_default;
    /* 0x34 */ s32 turn_speed; /* degrees */
    /* 0x38 */ s32 ticks_left; /* ends by itself at 0; -1: never */
    /* 0x3C */ s32 set_level_flag; /* calls level_set_flag_any each frame */
} CamOverride;

#endif /* STRUCTS_CAM_OVERRIDE_H */
