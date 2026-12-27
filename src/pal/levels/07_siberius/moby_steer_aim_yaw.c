#include "common.h"
#include "structs/camera.h"
#include "pal_units.h"
#include "game/math.h"
#include "game/camera.h"
#include "vector_math.h"

#include "pvars/siberius_ship.h"
#include "structs/moby.h"
#include "structs/hero.h"

extern f32 g_bomb_scale __attribute__((sda));
extern f32 math_approach_target_with_direction_mode(void *a0, void *a1, f32 a2, f32 a3, f32 a4, f32 a5, s32 a6);
extern f32 g_aim_yaw_turn_accel __attribute__((sda));
extern f32 g_aim_yaw_max_turn_speed __attribute__((sda));
extern CameraSystem g_camera_l07 __attribute__((nosda));
extern u8 *g_turret_target_moby_l07 MACRO_ADDR;
extern u8 g_aim_yaw_init_flag;
extern f32 g_bomb_scale __attribute__((sda));

/* Steers the object's two angles: the yaw toward the argument, the pitch from the shared
   record, and the two scaled fields of the state record. */
void moby_steer_aim_yaw_pal(Moby *moby)
{
    u8 *world_state;
    SiberiusShipVars *vars;
    u8 *cam_state;
    Camera *world;
    Moby *target_moby;
    f32 *cam_pos;
    f32 yaw_error;
    f32 target_yaw;
    f32 current_yaw;
    f32 max_turn_speed;
    f32 turn_accel;
    f32 pi;

    world = g_camera_l07.current;
    if (world->id != 0) {
        return;
    }
    target_moby = g_turret_target_moby_l07;
    if (target_moby == 0) {
        return;
    }
    pi = PI;
    world_state = world->state_buf;
    vars = moby->pvars;
    cam_pos = (f32 *)(world_state + 0x160);
    target_yaw = FastAddRotations(target_moby->rot[2], pi);
    cam_state = world_state + 0x1C0;
    current_yaw = fast_arc_tan(cam_pos[0], cam_pos[1]);
    yaw_error = fast_subtract_rotations(target_yaw, current_yaw);
    turn_accel = g_aim_yaw_turn_accel * PAL_ACCEL(DEG_PER_SEC_SQ(1));
    max_turn_speed = g_aim_yaw_max_turn_speed * PAL_SPEED(DEG_PER_SEC(1));
    if (g_aim_yaw_init_flag == 0) {
        yaw_error = FastAddRotations(yaw_error, pi);
    }
    math_approach_target_with_direction_mode(&yaw_error, &vars->aim_turn, 0.0f, turn_accel, turn_accel, max_turn_speed, 0);
    *(f32 *)(cam_state + 0x1C) = 1.0f;
    *(f32 *)(cam_state + 0x14) = -vars->aim_turn;
}
