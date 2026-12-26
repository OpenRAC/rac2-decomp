#include "common.h"
#include "game/audio.h"
#include "game/math.h"
#include "game/gameplay.h"
#include "game/moby.h"
#include "vector_math.h"

#include "pvars/flying_enemy.h"
#include "structs/moby.h"
#include "structs/hero.h"
extern s32 g_trigger_event_list_head __attribute__((sda));
extern u8 g_unused_level_byte __attribute__((sda));
extern s32 g_trigger_event_flag __attribute__((sda));
extern s32 g_unused_l22_level_word __attribute__((sda));
extern int FastDecTimer();
extern u8 *g_space_ship_owner_moby[] __attribute__((sda));
extern f32 g_space_ship_param_y __attribute__((sda));

/* func_L22_0040C888 is in L22_0040C888-g8.c. */

/* func_L22_0040D638 lives in L22_00358778-state-g8.c. */

/* Updates a ship enemy: ticks its timers, counts its age, attaches the manipulator and spins its rotation. */
void l22_manipulator_spin_update_pal(s32 moby_arg) {
    Moby *moby = moby_arg;
    FlyingEnemyVars *vars = (u32)moby->pvars;

    fast_dec_word_timer((int)&vars->attack_delay);
    FastDecTimer((s32)vars + 0x25C);
    if (moby->state_time <= 0xFFFE)
        moby->state_time = moby->state_time + 1;
    if (vars->unk_211 == 0)
        AttachManipulator(moby, 7, (s32)vars + 0x210);
    build_axis_rotation_quaternion((s32)vars + 0x220, 2, vars->rotor_angle);
    vars->rotor_angle = fast_subtract_rotations(vars->rotor_angle, 0.49916422f);
}


extern s32 func_2F36F0(s32);
extern f32 func_2F4AD0(f32, f32);

/* Fires two trail effects from the ship's joints 2 and 3 toward a target point. */
void ship_fire_trail_effects_pal(u8 *ship, f32 *target_pos, f32 scale_arg) {
    f32 joint_pos[4] __attribute__((aligned(16)));
    f32 dir[4] __attribute__((aligned(16)));
    f32 scale = scale_arg;

    if (g_space_ship_owner_moby[0] != 0 && *(f32 *)(*(u8 **)(g_space_ship_owner_moby[0] + 0x68) + 0x20) <= 0.0f) {
        return;
    }
    moby_transform_joint_to_world(ship, 2, joint_pos);
    if (scale == 0.0f) {
        scale = g_space_ship_param_y;
    }
    FastVecSub(dir, target_pos, joint_pos);
    vec_scale_to_length(dir, dir, 0.8000001f);
    part_spawn_trail_effect_pal(joint_pos, dir, &scale);
    moby_transform_joint_to_world(ship, 3, joint_pos);
    FastVecSub(dir, target_pos, joint_pos);
    vec_scale_to_length(dir, dir, 0.8000001f);
    part_spawn_trail_effect_pal(joint_pos, dir, &scale);
}


extern int moby_copy_vector_to_child();

/* Steers a moby toward a target point, optionally keeping the step inside the arena. */
void moby_steer_toward_point_pal(s32 moby, s32 target, s32 push_out, f32 speed_arg) {
    u8 step[0x10];
    u8 next_pos[0x10];
    f32 speed = speed_arg;

    FastVecSub(step, (void *)target, (void *)(moby + 0x10));
    speed = speed * 0.020000001f;
    vec_scale_to_length(step, step, speed);
    if (push_out != 0) {
        FastVecAdd(next_pos, (void *)(moby + 0x10), step);
        arena_push_point_out(next_pos, 7.2f);
        FastVecSub(step, next_pos, (void *)(moby + 0x10));
        vec_scale_to_length(step, step, speed);
    }
    moby_check_target_point_from_offset(moby, target);
    moby_copy_vector_to_child(moby, step);
}

