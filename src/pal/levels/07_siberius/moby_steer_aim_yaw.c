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
    u8 *owner;
    SiberiusShipVars *vars;
    u8 *record;
    Camera *world_info;
    Moby *target_obj;
    f32 *dir_xy;
    f32 aim_angle;
    f32 target_yaw;
    f32 dir_angle;
    f32 max_turn_speed;
    f32 turn_accel;
    f32 pi;

    world_info = g_camera_l07.current;
    if (world_info->id != 0) {
        return;
    }
    target_obj = (Moby *)g_turret_target_moby_l07;
    if (target_obj == 0) {
        return;
    }
    pi = PI;
    owner = world_info->state_buf;
    vars = moby->pvars;
    dir_xy = (f32 *)(owner + 0x160);
    target_yaw = FastAddRotations(target_obj->rot[2], pi);
    record = owner + 0x1C0;
    dir_angle = fast_arc_tan(dir_xy[0], dir_xy[1]);
    aim_angle = fast_subtract_rotations(target_yaw, dir_angle);
    turn_accel = g_aim_yaw_turn_accel * PAL_ACCEL(DEG_PER_SEC_SQ(1));
    max_turn_speed = g_aim_yaw_max_turn_speed * PAL_SPEED(DEG_PER_SEC(1));
    if (g_aim_yaw_init_flag == 0) {
        aim_angle = FastAddRotations(aim_angle, pi);
    }
    math_approach_target_with_direction_mode(&aim_angle, &vars->aim_turn, 0.0f, turn_accel, turn_accel, max_turn_speed, 0);
    *(f32 *)(record + 0x1C) = 1.0f;
    *(f32 *)(record + 0x14) = -vars->aim_turn;
}
