#include "common.h"
#include "pal_units.h"
#include "game/math.h"
#include "structs/particles/keyframes.h"

#include "pvars/space_ship.h"
#include "structs/moby.h"
extern float g_ship_thruster_spray_first_offset[4] __attribute__((sda));
extern float g_ship_thruster_spray_second_offset[4] __attribute__((sda));
extern float g_ship_thruster_first_spray_tether_pull __attribute__((sda));
extern int g_ship_thruster_first_spray_count __attribute__((sda));
extern float g_ship_thruster_first_spray_speed_jitter __attribute__((sda)), g_ship_thruster_first_spray_speed __attribute__((sda)), g_ship_thruster_first_spray_position_jitter __attribute__((sda));
extern float g_ship_thruster_second_spray_speed_jitter __attribute__((sda)), g_ship_thruster_second_spray_speed __attribute__((sda)), g_ship_thruster_second_spray_position_jitter __attribute__((sda));
extern int g_ship_thruster_second_spray_count_scale __attribute__((sda));
extern ParticleKeyframes g_ship_thruster_first_spray_settings __attribute__((sda)), g_ship_thruster_second_spray_settings_a __attribute__((sda)), g_ship_thruster_second_spray_settings_b __attribute__((sda));
extern u8 g_camera_position_l22[];
extern float FastVecLength(void *, void *), math_random_float_range(float, float);
extern int math_random_int_below(int);
extern void vec_scale_to_length(void *, void *, float), vec_add_random_offset(void *, float);
extern void FastVecAdd(void *, void *, void *), FastVecSub(void *, void *, void *), transform_vector(void *, void *, void *);

/* Sprays thruster particles (PAL copy of part_spray_thruster). Emit sprays from two transformed offsets, optionally mirrored about Y. */
void part_spray_thruster_pal(Moby *moby, int index, int flip) {
    float joint_position[4], x[4], basis_y[4], basis_z[4], origin[4], dir[4], vel[4], position[4], first_offset[4], second_offset[4], pull[4];
    SpaceShipVars *vars = moby->pvars;
    float strength;
    int i;

    moby_transform_joint_to_world(moby, index, joint_position);
    qcopy(x, moby->rot_rows);
    qcopy(basis_y, moby->rot_rows[1]);
    qcopy(basis_z, moby->rot_rows[2]);
    qcopy(origin, joint_position);
    qcopy(dir, moby->rot_rows[2]);
    strength = FastVecLength(vars->move.velocity, x);
    {
        float jitter = math_random_float_range(0.0f, 0.1f);
        strength *= PAL_TO_USA_SPEED(60.0f);
        strength += jitter;
    }
    if (strength > 1.0f)
        strength = 1.0f;
    else if (strength < 0.0f)
        strength = 0.0f;
    qcopy(first_offset, g_ship_thruster_spray_first_offset);
    qcopy(second_offset, g_ship_thruster_spray_second_offset);
    if (flip) {
        first_offset[1] = -first_offset[1];
        second_offset[1] = -second_offset[1];
    }
    transform_vector(position, first_offset, x);
    FastVecAdd(position, position, joint_position);
    FastVecSub(pull, g_camera_position_l22, position);
    pull[2] = 0.0f;
    vec_scale_to_length(pull, pull, g_ship_thruster_first_spray_tether_pull);
    FastVecAdd(position, position, pull);
    for (i = 0; i < g_ship_thruster_first_spray_count; i++) {
        float jitter = math_random_float_range(0.0f, strength * g_ship_thruster_first_spray_speed_jitter);
        vec_scale_to_length(vel, dir, -((g_ship_thruster_first_spray_speed + jitter) * (1.0f / PAL_TO_USA_SPEED(60.0f))));
        vec_add_random_offset(position, g_ship_thruster_first_spray_position_jitter);
        enemy_spawn_record(position, vel, &g_ship_thruster_first_spray_settings, (void *)math_random_int_below(2), 1);
    }
    transform_vector(position, second_offset, x);
    FastVecAdd(position, position, joint_position);
    for (i = 0; (float)i < strength * (float)g_ship_thruster_second_spray_count_scale + 2.0f; i++) {
        float jitter = math_random_float_range(0.0f, strength * g_ship_thruster_second_spray_speed_jitter);
        vec_scale_to_length(vel, dir, -((g_ship_thruster_second_spray_speed + jitter) * (1.0f / PAL_TO_USA_SPEED(60.0f))));
        vec_add_random_offset(position, g_ship_thruster_second_spray_position_jitter);
        enemy_spawn_record(position, vel, &g_ship_thruster_second_spray_settings_a, (void *)math_random_int_below(2), 1);
        jitter = math_random_float_range(0.0f, strength * g_ship_thruster_second_spray_speed_jitter);
        vec_scale_to_length(vel, dir, -((g_ship_thruster_second_spray_speed + jitter) * (1.0f / PAL_TO_USA_SPEED(60.0f))));
        vec_add_random_offset(position, g_ship_thruster_second_spray_position_jitter);
        enemy_spawn_record(position, vel, &g_ship_thruster_second_spray_settings_b, (void *)math_random_int_below(2), 1);
    }
}
