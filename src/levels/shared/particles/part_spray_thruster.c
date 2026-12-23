#include "common.h"

extern float g_ship_thruster_spray_first_offset[4] __attribute__((sda));
extern float g_ship_thruster_spray_second_offset[4] __attribute__((sda));
extern float g_ship_thruster_first_spray_tether_pull __attribute__((sda));
extern int g_ship_thruster_first_spray_count __attribute__((sda));
extern float g_ship_thruster_first_spray_speed_jitter __attribute__((sda)), g_ship_thruster_first_spray_speed __attribute__((sda)), g_ship_thruster_first_spray_position_jitter __attribute__((sda));
extern float g_ship_thruster_second_spray_speed_jitter __attribute__((sda)), g_ship_thruster_second_spray_speed __attribute__((sda)), g_ship_thruster_second_spray_position_jitter __attribute__((sda));
extern int g_ship_thruster_second_spray_count_scale __attribute__((sda));
/* Particle settings are six words; the emitter reads through +0x14. */
typedef struct {
    void * colours;
    void * sizes;
    void * frames;
    int kind;
    int count;
    float acceleration;
} ParticleSettings;
extern ParticleSettings g_ship_thruster_first_spray_settings __attribute__((sda)), g_ship_thruster_second_spray_settings_a __attribute__((sda)), g_ship_thruster_second_spray_settings_b __attribute__((sda));
extern u8 g_tether_origin[];
extern void moby_transform_joint_to_world(void *, int, void *);
extern float FastVecLength(void *, void *), math_random_float_range(float, float);
extern int math_random_int_below(int);
extern void vec_scale_to_length(void *, void *, float), vec_add_random_offset(void *, float);
extern void FastVecAdd(void *, void *, void *), FastVecSub(void *, void *, void *), transform_vector(void *, void *, void *);
extern void * enemy_spawn_record(void *, void *, void *, void *, int);

/* Emit sprays from two transformed offsets, optionally mirrored about Y. */
void part_spray_thruster(u8 * obj, int index, int flip) {
    float socket_pos[4], x[4], y[4], z[4], origin[4], dir[4], vel[4], pos[4], offset_a[4], offset_b[4], tmp[4];
    u8 * ctl = *(u8 **)(obj + 0x68);
    float strength;
    int i;

    moby_transform_joint_to_world(obj, index, socket_pos);
    qcopy(x, obj + 0xC0);
    qcopy(y, obj + 0xD0);
    qcopy(z, obj + 0xE0);
    qcopy(origin, socket_pos);
    qcopy(dir, obj + 0xE0);
    strength = FastVecLength(ctl + 0x1B0, x);
    {
        float jitter = math_random_float_range(0.0f, 0.1f);
        strength *= 60.0f;
        strength += jitter;
    }
    if (strength > 1.0f)
        strength = 1.0f;
    else if (strength < 0.0f)
        strength = 0.0f;
    qcopy(offset_a, g_ship_thruster_spray_first_offset);
    qcopy(offset_b, g_ship_thruster_spray_second_offset);
    if (flip) {
        offset_a[1] = -offset_a[1];
        offset_b[1] = -offset_b[1];
    }
    transform_vector(pos, offset_a, x);
    FastVecAdd(pos, pos, socket_pos);
    FastVecSub(tmp, g_tether_origin, pos);
    tmp[2] = 0.0f;
    vec_scale_to_length(tmp, tmp, g_ship_thruster_first_spray_tether_pull);
    FastVecAdd(pos, pos, tmp);
    for (i = 0; i < g_ship_thruster_first_spray_count; i++) {
        float jitter = math_random_float_range(0.0f, strength * g_ship_thruster_first_spray_speed_jitter);
        vec_scale_to_length(vel, dir, -((g_ship_thruster_first_spray_speed + jitter) * (1.0f / 60.0f)));
        vec_add_random_offset(pos, g_ship_thruster_first_spray_position_jitter);
        enemy_spawn_record(pos, vel, &g_ship_thruster_first_spray_settings, (void *)math_random_int_below(2), 1);
    }
    transform_vector(pos, offset_b, x);
    FastVecAdd(pos, pos, socket_pos);
    for (i = 0; (float)i < strength * (float)g_ship_thruster_second_spray_count_scale + 2.0f; i++) {
        float jitter = math_random_float_range(0.0f, strength * g_ship_thruster_second_spray_speed_jitter);
        vec_scale_to_length(vel, dir, -((g_ship_thruster_second_spray_speed + jitter) * (1.0f / 60.0f)));
        vec_add_random_offset(pos, g_ship_thruster_second_spray_position_jitter);
        enemy_spawn_record(pos, vel, &g_ship_thruster_second_spray_settings_a, (void *)math_random_int_below(2), 1);
        jitter = math_random_float_range(0.0f, strength * g_ship_thruster_second_spray_speed_jitter);
        vec_scale_to_length(vel, dir, -((g_ship_thruster_second_spray_speed + jitter) * (1.0f / 60.0f)));
        vec_add_random_offset(pos, g_ship_thruster_second_spray_position_jitter);
        enemy_spawn_record(pos, vel, &g_ship_thruster_second_spray_settings_b, (void *)math_random_int_below(2), 1);
    }
}
