/* KEPT: a unit of its own, built with the grouped lq/sq copies. */
#include "structs/particle.h"
#include "structs/particles/growing_step_fade.h"
#include "vector_math.h"

typedef int TI128 __attribute__((mode(TI)));

extern int func_001163B0(void); /* rand */
extern u8 *g_part_tex_puff_table; /* 2 pictures */

/* Creates a flat splat that grows and drifts slowly in a random direction. Color -1: a faint grey. */
Particle *part_spawn_puff(void *position, int color, float size, float size_step)
{
    Particle *particle = part_alloc(PARTICLE_GROWING_STEP_FADE);
    float angle;
    float speed;
    GrowingSplat *splat;

    if (particle != 0) {
        *(TI128 *)particle->position = *(TI128 *)position;
        particle->color = (color == -1) ? ((math_random_int_below(6) + 20) << 24) | 0x808080 : color;
        particle->draw_range = PARTICLE_DRAW_RANGE(0.25f, 2);
        particle->blend = PARTICLE_ADDS;
        particle->shape = 1;
        if (math_random_int_below(256) & 1) {
            particle->texture = g_part_tex_puff_table[0];
        } else {
            particle->texture = g_part_tex_puff_table[1];
        }
        particle->spin = func_001163B0();
        particle->timer = 4;
        particle->size = size * PARTICLE_SIZE_ONE;
        splat = (GrowingSplat *)particle->data;
        angle = math_random_angle();
        speed = math_random_float_range(0.0015f, 0.0025f);
        splat->velocity[0] = math_fast_sin_or_cos_a(angle) * speed;
        splat->velocity[1] = math_fast_sin_or_cos_b(angle) * speed;
        splat->size_step = size_step;
        splat->velocity[2] = 0.0f;
    }
    return particle;
}
