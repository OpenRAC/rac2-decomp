#include "common.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/particles.h"
#include "structs/particle.h"

extern int g_bounce_split_chance __attribute__((sda));
extern void *part_spawn_spark_pal(char *, char *, int, int, int, int, int, int, int, float);

/* Bouncing spark: falls with its timer, and when it reaches its floor it bounces and splits
   into one smaller spark, then frees itself. */
void part_update_bouncing_split_pal(Particle *particle)
{
    char *motion = particle->data;
    char *position;
    int ttl;
    if (FastDecTimer(&particle->timer))
        *(float *)(motion + 8) -= *(float *)(motion + 0x14);
    position = particle->position;
    FastVecAdd(position, position, motion);
    particle->spin += 2;
    if (particle->position[2] < *(float *)(motion + 0x10)) {
        if (math_random_int_below(g_bounce_split_chance - 1) == 0) {
            particle->position[2] = *(float *)(motion + 0x10);
            *(float *)(particle->data) *= math_random_float_range(1.0f, 3.5f);
            *(float *)(motion + 4) *= math_random_float_range(1.0f, 3.5f);
            *(float *)(motion + 8) *= math_random_float_range(-1.0f, -1.5f);
            ttl = math_random_int_range(50, 100);
            part_spawn_spark_pal(position, motion, particle->color, *(int *)(motion + 0x18),
                ttl, 0, particle->texture, particle->blend, 0,
                particle->size * 0.5f);
        } else {
            particle->position[2] = *(float *)(motion + 0x10);
            *(float *)(particle->data) += math_random_float_range(-5.0f, 5.0f) * 0.020000001f;
            *(float *)(motion + 4) += math_random_float_range(-5.0f, 5.0f) * 0.020000001f;
            *(float *)(motion + 8) *= math_random_float_range(-0.5f, -1.0f);
            ttl = math_random_int_range(25, 50);
            part_spawn_spark_pal(position, motion, particle->color, *(int *)(motion + 0x18),
                ttl, 0, particle->texture, particle->blend, 0,
                particle->size * 0.25f);
        }
        part_kill(particle);
    }
}
