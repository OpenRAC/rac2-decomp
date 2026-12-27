#include "common.h"
#include "structs/camera.h"
#include "units.h"
#include "pvars/vehicle_handle.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "vector_math.h"
#include "game/math.h"

extern f32 g_aim_camera_distance_far __attribute__((sda));
extern f32 g_aim_camera_distance_near __attribute__((sda));
extern f32 g_aim_camera_height __attribute__((sda));
extern f32 g_aim_camera_offset_x __attribute__((sda));
extern s32 g_aim_camera_offset_y __attribute__((sda));
extern f32 g_aim_camera_offset_z __attribute__((sda));
extern CameraSystem g_camera_l08 __attribute__((nosda));
extern void follow_camera_set_distance(s32, f32, f32);
extern void follow_camera_set_height(f32, f32);
extern void follow_camera_set_look_height(f32, s32, f32);
extern void follow_camera_set_auto_pitch(f32);
extern void follow_camera_set_lateral_spring(f32, f32);
extern void follow_camera_set_up_spring(f32, f32);
extern void follow_camera_no_pull_back(void);
extern void follow_camera_start_slide(void);

/* Flags the level's object, feeds the camera its aim values and advances the
   counter the aim is scaled by. */
void cam_update_aim_values_pal(s32 *counter, Moby *moby) {
    VehicleHandleVars *owner;
    f32 fade, scale_a, scale_b, scale_c;

    owner = moby->pvars;
    if (g_camera_l08.current->id == 0) {
        *(s32 *)((u8 *)g_camera_l08.current->state_buf + 0x250) = 2;
    }

    follow_camera_set_look_height(g_aim_camera_offset_x, g_aim_camera_offset_y, g_aim_camera_offset_z);
    follow_camera_set_distance(0, g_aim_camera_distance_near, g_aim_camera_distance_far);

    if (owner->cuboid_index >= 0 &&
        IsPointInCuboid(g_hero.motion.pos, owner->cuboid_index) != 0) {
        follow_camera_set_auto_pitch(DEG(30));
    }

    follow_camera_set_height(g_aim_camera_height, 0.003f);
    follow_camera_start_slide();

    fade = IntToFloat(*counter) / IntToFloat(0x4B);
    if (fade > 1.0f)
        fade = 1.0f;

    scale_a = fade * 0.985f + 0.015f;
    scale_b = fade * 0.8f + 0.2f;
    scale_c = fade * 0.044999998f + 0.015f;

    follow_camera_set_lateral_spring(scale_a, scale_b);
    follow_camera_set_up_spring(scale_c, 0.2f);
    follow_camera_no_pull_back();

    if (*counter < 0x4B)
        *counter = *counter + 1;
}
