/* KEPT: built with -g (config/cflags.txt), for the nop that its line label puts before the divide. */
#include "structs/particle.h"
#include "vector_math.h"

/* What enemy_spawn_record makes its sparks from. */
typedef struct {
    s32 *colors;
    s16 *sizes;
    s16 *range;
    s32 unk_0C;
    s32 life;
    f32 jitter;
} ParticleSettings;

/* Speeds are in units per second. */
extern float g_spark_ring_speed_min __attribute__((sda));
extern float g_spark_ring_speed_max __attribute__((sda));
extern float g_spark_ring_rise_min __attribute__((sda));
extern float g_spark_ring_rise_max __attribute__((sda));
extern u32 g_spark_particle_texture __attribute__((sda)); /* the colour of the puffs, not a texture */
extern ParticleSettings g_spark_ring_particle_settings __attribute__((sda));
extern void *enemy_spawn_record(void *position, void *velocity, ParticleSettings *settings, void *kind,
                                int spin_speed);
/* KEPT: the floats stand before the last int; they go to registers of their own. */
extern Particle *part_spawn_gravity_fade(void *position, void *velocity, int life, u32 color, int spin_speed,
                                         int start_alpha, int end_alpha, float start_size, float end_size,
                                         float gravity, int position_w);

/* Throws a ring of sparks that rise and flat puffs out from a position, spread evenly from a random angle. */
void part_l11_spawn_spark_ring(void *position, int count)
{
    float velocity[4];
    float step = 6.2831855f / IntToFloat(count);
    float angle = math_random_float_range(-3.1415927f, 3.1415927f);
    float speed;
    int sparks_left, spark_kind, spin_speed;

    if (count > 0) {
        sparks_left = count;
        do {
            sparks_left--;
            speed = math_random_float_range(g_spark_ring_speed_min, g_spark_ring_speed_max) * (1.0f / 60.0f);
            velocity[0] = speed * math_fast_sin_or_cos_a(angle);
            velocity[1] = speed * math_fast_sin_or_cos_b(angle);
            velocity[2] = math_random_float_range(g_spark_ring_rise_min, g_spark_ring_rise_max) * (1.0f / 60.0f);
            spark_kind = math_random_int_below(2);
            spin_speed = math_random_int_range(-2, 2);
            enemy_spawn_record(position, velocity, &g_spark_ring_particle_settings, (void *)spark_kind, spin_speed);
            velocity[2] = 0.0f;
            part_spawn_gravity_fade(position, velocity, 60, g_spark_particle_texture, 3, 48, 0,
                                    math_random_float_range(5.0f, 6.0f) * PARTICLE_SIZE_ONE, 0.0f, 0.0f, 0);
            angle = FastAddRotations(angle, step);
        } while (sparks_left);
    }
}
