#include "structs/moby.h"
#include "structs/particle.h"
#include "vector_math.h"

typedef int Quad __attribute__((mode(TI)));

/* What this file reads of the owner's own data. */
typedef struct {
    /* 0x00 */ u8 unk_00[0x30];
    /* 0x30 */ s32 unk_30; /* not 0: other speeds */
} SpriteBurstOwnerVars;

/* The speeds are in units a second. */
extern float g_sprite_burst_speed_min __attribute__((sda));
extern float g_sprite_burst_speed_max __attribute__((sda));
extern float g_sprite_burst_lift_min __attribute__((sda));
extern float g_sprite_burst_lift_max __attribute__((sda));
extern float g_sprite_burst_ground_param __attribute__((sda)); /* the gravity */
extern float g_sprite_burst_size_min __attribute__((sda));
extern float g_sprite_burst_size_max __attribute__((sda));
extern char g_origin_vec[]; /* the camera position (assumed) */
extern u8 *g_particle_params_table[] NOT_SDA; /* the pictures of each PARTICLE_* type */

/* Turns vector around axis. */
extern Particle *part_spawn_ground_effect(void *position, u32 life, f32 end_size, f32 start_size, u32 color,
                                          u32 turn, s32 spin_speed, void *velocity, f32 gravity, s32 carry);

/* Throws up count pairs of sparks, within 60 degrees of the direction to g_origin_vec: a coloured glow and a smaller
   white one inside it that turns the other way. It moves the caller's position a little with each pair. */
void part_spawn_sprite_pair_burst(float *position, int count, int color, Moby *owner)
{
    float velocity[4], unused_position[4], direction[4], up[4], half[4];
    int i, spin_side;
    float size, angle;
    Particle *particle;

    *(Quad *)up = 0;
    up[2] = 1.0f;
    up[3] = 1.0f;
    if (((SpriteBurstOwnerVars *)owner->pvars)->unk_30) {
        /* These stay for later calls too, with any owner. */
        g_sprite_burst_speed_min = 0.1f;
        g_sprite_burst_speed_max = 6.0f;
        g_sprite_burst_lift_min = 2.0f;
        g_sprite_burst_lift_max = 10.0f;
    }
    FastVecSub(direction, g_origin_vec, position);
    vec_scale_to_length(half, direction, 0.5f);
    direction[2] = 0.0f;
    for (i = 0; i < count; i++) {
        size = math_random_float_range(g_sprite_burst_size_min, g_sprite_burst_size_max);
        spin_side = math_random_int_below(2);
        if (!spin_side) {
            spin_side = spin_side - 1;
        }
        angle = math_random_float_range(-1.0471977f, 1.0471977f);
        math_apply_axis_rotation_to_quat(velocity, direction, up, angle);
        vec_scale_to_length(velocity, velocity,
                            math_random_float_range(g_sprite_burst_speed_min,
                                                    g_sprite_burst_speed_max) * (1.0f / 60.0f));
        velocity[2] = math_random_float_range(g_sprite_burst_lift_min, g_sprite_burst_lift_max) * (1.0f / 60.0f);
        /* BUG: nothing uses this place half a unit nearer to g_origin_vec. */
        FastVecAdd(unused_position, position, half);
        position[0] += math_random_signed_float_range(0.0f, 0.15f);
        position[1] += math_random_signed_float_range(0.0f, 0.15f);
        position[2] += math_random_signed_float_range(0.0f, 0.15f);
        particle = part_spawn_ground_effect(position, 60, size * 0.1f, size, color, 0, spin_side, velocity,
                                            g_sprite_burst_ground_param, 0);
        if (particle) {
            particle->texture = g_particle_params_table[PARTICLE_FADING_DRIFT_ALT][6];
            particle->draw_range = PARTICLE_DRAW_RANGE(1.0f, 7);
        }
        particle = part_spawn_ground_effect(position, 60, size * 0.07f, size * 0.7f, 0x7F7F7F7F, 1, -spin_side,
                                            velocity, g_sprite_burst_ground_param, 0);
        if (particle) {
            particle->texture = g_particle_params_table[PARTICLE_FADING_DRIFT_ALT][6];
            particle->draw_range = PARTICLE_DRAW_RANGE(1.0f, 7);
        }
    }
}
