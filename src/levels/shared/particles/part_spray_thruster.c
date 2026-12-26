#include "common.h"
#include "structs/moby.h"
#include "structs/particles/keyframes.h"
#include "vector_math.h"
#include "pvars/space_ship.h"

#define PER_SECOND (1.0f / 60.0f)

/* The parts of the ship's own data that this file reads. */
typedef struct {
    u8 unk_000[0x1B0];
    /* 0x1B0 */ f32 velocity[4]; /* each frame (assumed) */
} ShipVars;

extern float g_ship_thruster_spray_first_offset[4] __attribute__((sda));
extern float g_ship_thruster_spray_second_offset[4] __attribute__((sda));
extern float g_ship_thruster_first_spray_tether_pull __attribute__((sda));
extern int g_ship_thruster_first_spray_count __attribute__((sda));
extern float g_ship_thruster_first_spray_speed_jitter __attribute__((sda));
extern float g_ship_thruster_first_spray_speed __attribute__((sda));
extern float g_ship_thruster_first_spray_position_jitter __attribute__((sda));
extern float g_ship_thruster_second_spray_speed_jitter __attribute__((sda));
extern float g_ship_thruster_second_spray_speed __attribute__((sda));
extern float g_ship_thruster_second_spray_position_jitter __attribute__((sda));
extern int g_ship_thruster_second_spray_count_scale __attribute__((sda));
extern ParticleKeyframes g_ship_thruster_first_spray_settings __attribute__((sda));
extern ParticleKeyframes g_ship_thruster_second_spray_settings_a __attribute__((sda));
extern ParticleKeyframes g_ship_thruster_second_spray_settings_b __attribute__((sda));
extern f32 g_camera_l22_position[];

/* Sprays particles from a thruster of a ship, out of two places beside a joint. The faster the ship goes, the more
   there are; flip is for the thruster on the other side. */
void part_spray_thruster(Moby *moby, int joint, int flip)
{
    /* KEPT: x, y and z together are the moby's rotation, used as one matrix. */
    float joint_position[4], x[4], y[4], z[4], origin[4], direction[4], velocity[4], position[4], first_offset[4],
          second_offset[4], pull[4];
    SpaceShipVars *vars = moby->pvars;
    float strength;
    int i;

    moby_transform_joint_to_world(moby, joint, joint_position);
    qcopy(x, moby->rot_rows[0]);
    qcopy(y, moby->rot_rows[1]);
    qcopy(z, moby->rot_rows[2]);
    qcopy(origin, joint_position);
    qcopy(direction, moby->rot_rows[2]);
    /* BUG: FastVecLength takes one vector, so this is the whole speed. The speed along x was probably meant. */
    strength = ((float (*)(void *, void *))FastVecLength)(vars->move.velocity, x);
    {
        float jitter = math_random_float_range(0.0f, 0.1f);

        strength *= 60.0f;
        strength += jitter;
    }
    if (strength > 1.0f) {
        strength = 1.0f;
    } else if (strength < 0.0f) {
        strength = 0.0f;
    }
    qcopy(first_offset, g_ship_thruster_spray_first_offset);
    qcopy(second_offset, g_ship_thruster_spray_second_offset);
    if (flip) {
        first_offset[1] = -first_offset[1];
        second_offset[1] = -second_offset[1];
    }

    transform_vector(position, first_offset, x);
    FastVecAdd(position, position, joint_position);
    FastVecSub(pull, g_camera_l22_position, position);
    pull[2] = 0.0f;
    vec_scale_to_length(pull, pull, g_ship_thruster_first_spray_tether_pull);
    FastVecAdd(position, position, pull);
    for (i = 0; i < g_ship_thruster_first_spray_count; i++) {
        float jitter = math_random_float_range(0.0f, strength * g_ship_thruster_first_spray_speed_jitter);

        vec_scale_to_length(velocity, direction, -((g_ship_thruster_first_spray_speed + jitter) * PER_SECOND));
        vec_add_random_offset(position, g_ship_thruster_first_spray_position_jitter);
        enemy_spawn_record(position, velocity, &g_ship_thruster_first_spray_settings,
                           (void *)math_random_int_below(2), 1);
    }

    transform_vector(position, second_offset, x);
    FastVecAdd(position, position, joint_position);
    for (i = 0; (float)i < strength * (float)g_ship_thruster_second_spray_count_scale + 2.0f; i++) {
        float jitter = math_random_float_range(0.0f, strength * g_ship_thruster_second_spray_speed_jitter);

        vec_scale_to_length(velocity, direction, -((g_ship_thruster_second_spray_speed + jitter) * PER_SECOND));
        vec_add_random_offset(position, g_ship_thruster_second_spray_position_jitter);
        enemy_spawn_record(position, velocity, &g_ship_thruster_second_spray_settings_a,
                           (void *)math_random_int_below(2), 1);
        jitter = math_random_float_range(0.0f, strength * g_ship_thruster_second_spray_speed_jitter);
        vec_scale_to_length(velocity, direction, -((g_ship_thruster_second_spray_speed + jitter) * PER_SECOND));
        vec_add_random_offset(position, g_ship_thruster_second_spray_position_jitter);
        enemy_spawn_record(position, velocity, &g_ship_thruster_second_spray_settings_b,
                           (void *)math_random_int_below(2), 1);
    }
}
