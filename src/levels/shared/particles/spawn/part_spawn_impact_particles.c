#include "structs/camera_view.h"
#include "structs/particle.h"
#include "vector_math.h"

extern CameraPosition g_hero_effect_state __attribute__((nosda)); /* the camera */

extern float g_impact_particle_speed_min __attribute__((sda)); /* units a second */
extern float g_impact_particle_speed_max __attribute__((sda));
extern float g_impact_particle_rise_min __attribute__((sda));
extern float g_impact_particle_rise_max __attribute__((sda));
extern float g_ground_effect_last_arg __attribute__((sda)); /* the gravity */
extern float g_impact_size_min __attribute__((sda));
extern float g_impact_size_max __attribute__((sda));
extern u32 g_ground_effect_color_a __attribute__((sda));
extern u32 g_ground_effect_color_b __attribute__((sda));

extern int func_001163B0(void); /* rand */
/* Turns vector around axis. */
extern Particle *part_spawn_ground_effect(void *position, int life, u32 color, float end_size, float start_size,
                                          int turn, int spin_speed, void *velocity, int carry, float gravity);

/* Throws up count pairs of sparks from an impact, within 60 degrees of the side where the camera is: a glow and a
   smaller one inside it that turns the other way. About half of them fly on towards the camera itself. */
void part_spawn_impact_particles(void *origin, int count, int is_small)
{
    float velocity[4] __attribute__((aligned(16)));
    float position[4] __attribute__((aligned(16)));
    float base[4] __attribute__((aligned(16)));
    float axis[4] __attribute__((aligned(16)));
    float to_camera[4] __attribute__((aligned(16)));
    int i, spin_side;
    float size, angle, speed;
    Particle *particle;

    FastVecSub(base, g_hero_effect_state.position, origin);
    base[2] = 0.0f;
    axis[0] = 0.0f;
    axis[1] = 0.0f;
    axis[2] = 1.0f;
    axis[3] = 1.0f;
    for (i = 0; i < count; i++) {
        size = math_random_float_range(g_impact_size_min, g_impact_size_max);
        spin_side = math_random_int_below(2);
        if (!spin_side) {
            spin_side--;
        }
        angle = math_random_float_range(-1.0471977f, 1.0471977f);
        math_apply_axis_rotation_to_quat(velocity, base, axis, angle);
        speed = math_random_float_range(g_impact_particle_speed_min, g_impact_particle_speed_max) * 0.016666668f;
        vec_scale_to_length(velocity, velocity, speed);
        velocity[2] = math_random_float_range(g_impact_particle_rise_min,
                                              g_impact_particle_rise_max) * 0.016666668f;
        qcopy(position, origin);
        position[0] += math_random_signed_float_range(0.0f, 0.15f);
        position[1] += math_random_signed_float_range(0.0f, 0.15f);
        position[2] += math_random_signed_float_range(0.0f, 0.15f);
        if (!is_small) {
            if (!(func_001163B0() & 1)) {
                FastVecScale(velocity, velocity, 1.5f);
                particle = part_spawn_ground_effect(position, 60, g_ground_effect_color_a, size * 0.35f, size, 0,
                                                    spin_side, velocity, 0, g_ground_effect_last_arg);
                if (particle) {
                    particle->draw_range = PARTICLE_DRAW_RANGE(1.0f, 7);
                }
                particle = part_spawn_ground_effect(position, 60, g_ground_effect_color_b, size * 0.245f,
                                                    size * 0.7f, 1, -spin_side, velocity, 0,
                                                    g_ground_effect_last_arg);
            } else {
                FastVecSub(to_camera, g_hero_effect_state.position, position);
                vec_scale_to_length(to_camera, to_camera, speed);
                FastVecAdd(velocity, velocity, to_camera);
                particle = part_spawn_ground_effect(position, 40, g_ground_effect_color_a, size * 2.05f, size, 0,
                                                    spin_side, velocity, 0, g_ground_effect_last_arg);
                if (particle) {
                    particle->draw_range = PARTICLE_DRAW_RANGE(1.0f, 7);
                }
                particle = part_spawn_ground_effect(position, 40, g_ground_effect_color_b, size * 1.4350001f,
                                                    size * 0.7f, 1, -spin_side, velocity, 0,
                                                    g_ground_effect_last_arg);
            }
        } else {
            if (!(func_001163B0() & 1)) {
                FastVecScale(velocity, velocity, 1.5f);
                particle = part_spawn_ground_effect(position, 60, g_ground_effect_color_a, size * 0.3f, size, 0,
                                                    spin_side, velocity, 0, g_ground_effect_last_arg);
                if (particle) {
                    particle->draw_range = PARTICLE_DRAW_RANGE(1.0f, 7);
                }
                particle = part_spawn_ground_effect(position, 60, g_ground_effect_color_b, size * 0.21000001f,
                                                    size * 0.7f, 1, -spin_side, velocity, 0,
                                                    g_ground_effect_last_arg);
            } else {
                FastVecSub(to_camera, g_hero_effect_state.position, position);
                vec_scale_to_length(to_camera, to_camera, speed);
                FastVecAdd(velocity, velocity, to_camera);
                particle = part_spawn_ground_effect(position, 40, g_ground_effect_color_a, size * 0.25f, size, 0,
                                                    spin_side, velocity, 0, g_ground_effect_last_arg);
                if (particle) {
                    particle->draw_range = PARTICLE_DRAW_RANGE(1.0f, 7);
                }
                particle = part_spawn_ground_effect(position, 40, g_ground_effect_color_b, size * 0.175f,
                                                    size * 0.7f, 1, -spin_side, velocity, 0,
                                                    g_ground_effect_last_arg);
            }
        }
        if (particle) {
            particle->draw_range = PARTICLE_DRAW_RANGE(1.0f, 7);
        }
    }
}
