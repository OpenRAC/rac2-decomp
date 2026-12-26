#include "include_asm.h"

#include "common.h"
#include "pvars/space_ship.h"
#include "structs/moby.h"
extern float g_ship_thruster_spray_first_offset[4] __attribute__((sda));
extern float g_ship_thruster_spray_second_offset[4] __attribute__((sda));
extern float g_ship_thruster_first_spray_tether_pull __attribute__((sda));
extern int g_ship_thruster_first_spray_count __attribute__((sda));
extern float g_ship_thruster_first_spray_speed_jitter __attribute__((sda)), g_ship_thruster_first_spray_speed __attribute__((sda)), g_ship_thruster_first_spray_position_jitter __attribute__((sda));
extern float g_ship_thruster_second_spray_speed_jitter __attribute__((sda)), g_ship_thruster_second_spray_speed __attribute__((sda)), g_ship_thruster_second_spray_position_jitter __attribute__((sda));
extern int g_ship_thruster_second_spray_count_scale __attribute__((sda));
typedef struct {
    void * colours;
    void * sizes;
    void * frames;
    int kind;
    int count;
    float acceleration;
} ParticleSettings;
extern ParticleSettings g_ship_thruster_first_spray_settings __attribute__((sda)), g_ship_thruster_second_spray_settings_a __attribute__((sda)), g_ship_thruster_second_spray_settings_b __attribute__((sda));
extern u8 g_camera_l22_position[];
extern float FastVecLength(void *, void *), math_random_float_range(float, float);
extern int math_random_int_below(int);
extern void vec_scale_to_length(void *, void *, float), vec_add_random_offset(void *, float);
extern void FastVecAdd(void *, void *, void *), FastVecSub(void *, void *, void *), transform_vector(void *, void *, void *);
extern void * enemy_spawn_record(void *, void *, void *, void *, int);

/* Sprays thruster particles (PAL copy of part_spray_thruster). Emit sprays from two transformed offsets, optionally mirrored about Y. */
void part_spray_thruster_pal(Moby *obj, int index, int flip) {
    float joint_pos[4], basis_x[4], basis_y[4], basis_z[4], origin[4], dir[4], vel[4], pos[4], offset_a[4], offset_b[4], to_origin[4];
    SpaceShipVars *vars = obj->pvars;
    float intensity;
    int i;

    moby_transform_joint_to_world(obj, index, joint_pos);
    qcopy(basis_x, obj->rot_rows);
    qcopy(basis_y, obj->rot_rows[1]);
    qcopy(basis_z, obj->rot_rows[2]);
    qcopy(origin, joint_pos);
    qcopy(dir, obj->rot_rows[2]);
    intensity = FastVecLength(vars->move.velocity, basis_x);
    {
        float jitter = math_random_float_range(0.0f, 0.1f);
        intensity *= 49.999996f;
        intensity += jitter;
    }
    if (intensity > 1.0f)
        intensity = 1.0f;
    else if (intensity < 0.0f)
        intensity = 0.0f;
    qcopy(offset_a, g_ship_thruster_spray_first_offset);
    qcopy(offset_b, g_ship_thruster_spray_second_offset);
    if (flip) {
        offset_a[1] = -offset_a[1];
        offset_b[1] = -offset_b[1];
    }
    transform_vector(pos, offset_a, basis_x);
    FastVecAdd(pos, pos, joint_pos);
    FastVecSub(to_origin, g_camera_l22_position, pos);
    to_origin[2] = 0.0f;
    vec_scale_to_length(to_origin, to_origin, g_ship_thruster_first_spray_tether_pull);
    FastVecAdd(pos, pos, to_origin);
    for (i = 0; i < g_ship_thruster_first_spray_count; i++) {
        float jitter = math_random_float_range(0.0f, intensity * g_ship_thruster_first_spray_speed_jitter);
        vec_scale_to_length(vel, dir, -((g_ship_thruster_first_spray_speed + jitter) * (1.0f / 49.999996f)));
        vec_add_random_offset(pos, g_ship_thruster_first_spray_position_jitter);
        enemy_spawn_record(pos, vel, &g_ship_thruster_first_spray_settings, (void *)math_random_int_below(2), 1);
    }
    transform_vector(pos, offset_b, basis_x);
    FastVecAdd(pos, pos, joint_pos);
    for (i = 0; (float)i < intensity * (float)g_ship_thruster_second_spray_count_scale + 2.0f; i++) {
        float jitter = math_random_float_range(0.0f, intensity * g_ship_thruster_second_spray_speed_jitter);
        vec_scale_to_length(vel, dir, -((g_ship_thruster_second_spray_speed + jitter) * (1.0f / 49.999996f)));
        vec_add_random_offset(pos, g_ship_thruster_second_spray_position_jitter);
        enemy_spawn_record(pos, vel, &g_ship_thruster_second_spray_settings_a, (void *)math_random_int_below(2), 1);
        jitter = math_random_float_range(0.0f, intensity * g_ship_thruster_second_spray_speed_jitter);
        vec_scale_to_length(vel, dir, -((g_ship_thruster_second_spray_speed + jitter) * (1.0f / 49.999996f)));
        vec_add_random_offset(pos, g_ship_thruster_second_spray_position_jitter);
        enemy_spawn_record(pos, vel, &g_ship_thruster_second_spray_settings_b, (void *)math_random_int_below(2), 1);
    }
}
