#ifndef PVARS_CAMERA_TRIGGER_H
#define PVARS_CAMERA_TRIGGER_H

#include "common.h"
#include "structs/cam_override.h"

/*
 * Class 2800, a cuboid that changes the camera while the hero is in it.
 * Its update: camera_trigger_update. With a path it uses the scene camera from the first
 * path point, otherwise it fills in a camera override. -1: leave that setting alone.
 */
typedef struct CameraTriggerVars {
    /* 0x00 */ s32 groups[4]; /* works only while mobys of all these groups are there, -1: none */
    /* 0x10 */ s32 cuboid;
    /* 0x14 */ CamOverride *camera;
    /* 0x18 */ f32 dist;
    /* 0x1C */ f32 elv; /* degrees */
    /* 0x20 */ f32 height;
    /* 0x24 */ f32 z_ofs;
    /* 0x28 */ f32 slide_fac;
    /* 0x2C */ f32 fov; /* degrees */
    /* 0x30 */ u8 disable_user_cam;
    /* 0x31 */ u8 look_dir_lock;
    /* 0x32 */ u8 look_dir_release;
    /* 0x33 */ u8 priority;
    /* 0x34 */ s32 look_at_cuboid; /* -1: none */
    /* 0x38 */ s32 path; /* -1: none */
    /* 0x3C */ s32 scene_state; /* 1: the scene camera is set, 2: the ship docks */
    /* 0x40 */ s32 turn_speed;
    /* 0x44 */ u8 seen_free_look; /* what changes once look_at_cuboid was on screen: no more turning, */
    /* 0x45 */ u8 seen_slide_fac; /* use slide_fac only from then on, */
    /* 0x46 */ u8 strafe;
    /* 0x47 */ u8 seen;
    /* 0x48 */ u8 seen_strafe; /* and strafe */
    /* 0x49 */ u8 use_cuboid_axis; /* look along the cuboid, not at its middle */
} CameraTriggerVars;

#endif /* PVARS_CAMERA_TRIGGER_H */
