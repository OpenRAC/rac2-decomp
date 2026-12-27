#include "common.h"
#include "units.h"
#include "vector_math.h"
#include "game/particles.h"
#include "game/math.h"

struct ParticleSettings {
    int *colors;
    short *sizes;
    short *range;
    int unknown0C;
    int lifetime;
    float jitter;
};
extern float g_spark_ring_speed_min __attribute__((sda));
extern float g_spark_ring_speed_max __attribute__((sda));
extern float g_spark_ring_rise_min __attribute__((sda));
extern float g_spark_ring_rise_max __attribute__((sda));
extern u32 g_spark_puff_color __attribute__((sda));
extern struct ParticleSettings g_spark_ring_particle_settings __attribute__((sda));

/* Spawns a ring of sparks and puffs around a position, spread evenly in angle with random speeds (PAL: 50 Hz speeds). */
void part_spawn_spark_ring_l11_pal(void *position, int count) {
    float velocity[4];
    float step = (2 * PI) / IntToFloat(count);
    float angle = math_random_float_range(-PI, PI);
    float speed;
    int sparks_left, spark_kind, spin_speed;
    if (count > 0) {
        sparks_left = count;
        do {
            sparks_left--;
            speed = math_random_float_range(g_spark_ring_speed_min, g_spark_ring_speed_max) * 0.020000001f;
            velocity[0] = speed * FastCos(angle);
            velocity[1] = speed * FastSin(angle);
            velocity[2] = math_random_float_range(g_spark_ring_rise_min, g_spark_ring_rise_max) * 0.020000001f;
            spark_kind = math_random_int_below(2);
            spin_speed = math_random_int_range(-2, 2);
            enemy_spawn_record(position, velocity, &g_spark_ring_particle_settings, (void *)spark_kind, spin_speed);
            velocity[2] = 0.0f;
            part_spawn_gravity_fade(position, velocity, 60, g_spark_puff_color, 3, 48, 0, math_random_float_range(5.0f, 6.0f) * 210000.0f, 0.0f, 0.0f, 0);
            angle = FastAddRotations(angle, step);
        } while (sparks_left);
    }
}
