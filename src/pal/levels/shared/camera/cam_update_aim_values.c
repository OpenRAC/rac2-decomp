#include "include_asm.h"
#include "common.h"
#include "pvars/vehicle_handle.h"
#include "structs/moby.h"
#include "structs/hero.h"
extern s32 g_saved_float_hold_active __attribute__((sda));
extern f32 g_saved_float_hold_value __attribute__((sda));
extern f32 g_saved_hold_float __attribute__((nosda));
extern f32 g_aim_camera_distance_far __attribute__((sda));
extern f32 g_aim_camera_distance_near __attribute__((sda));
extern f32 g_aim_camera_height __attribute__((sda));
extern f32 g_aim_camera_offset_x __attribute__((sda));
extern s32 g_aim_camera_offset_y __attribute__((sda));
extern f32 g_aim_camera_offset_z __attribute__((sda));
extern u8 *g_camera_l08_state_ptr __attribute__((nosda));
extern void follow_camera_set_distance(s32, f32, f32);
extern void follow_camera_set_height(f32, f32);
extern void follow_camera_set_look_height(f32, s32, f32);
extern void follow_camera_set_auto_pitch(f32);
extern void follow_camera_set_lateral_spring(f32, f32);
extern void follow_camera_set_up_spring(f32, f32);
extern void follow_camera_no_pull_back(void);
extern void follow_camera_start_slide(void);
extern s32 IsPointInCuboid(void *, s32);
extern f32 IntToFloat(s32);
extern f32 math_ease_out_quad(f32);
extern s32 g_current_map_index;

/* Flags the level's object, feeds the camera its aim values and advances the
   counter the aim is scaled by. */
void cam_update_aim_values_pal(s32 *counter, Moby *moby) {
    VehicleHandleVars *owner;
    f32 blend, speed_a, speed_b, turn_speed;

    owner = moby->pvars;
    if (*(s16 *)((u8 *)g_camera_l08_state_ptr + 0x86) == 0) {
        *(s32 *)((u8 *)*(u8 **)((u8 *)g_camera_l08_state_ptr + 0x70) + 0x250) = 2;
    }

    follow_camera_set_look_height(g_aim_camera_offset_x, g_aim_camera_offset_y, g_aim_camera_offset_z);
    follow_camera_set_distance(0, g_aim_camera_distance_near, g_aim_camera_distance_far);

    if (owner->cuboid_index >= 0 &&
        IsPointInCuboid(&g_hero.motion, owner->cuboid_index) != 0) {
        follow_camera_set_auto_pitch(0.52359885f);
    }

    follow_camera_set_height(g_aim_camera_height, 0.003f);
    follow_camera_start_slide();

    blend = IntToFloat(*counter) / IntToFloat(0x4B);
    if (blend > 1.0f)
        blend = 1.0f;

    speed_a = blend * 0.985f + 0.015f;
    speed_b = blend * 0.8f + 0.2f;
    turn_speed = blend * 0.044999998062849045f + 0.015f;

    follow_camera_set_lateral_spring(speed_a, speed_b);
    follow_camera_set_up_spring(turn_speed, 0.2f);
    follow_camera_no_pull_back();

    if (*counter < 0x4B)
        *counter = *counter + 1;
}
