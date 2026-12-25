#include "structs/particle.h"
#include "structs/particles/size_tween.h"
#include "vector_math.h"

extern u8 *g_glow_particle_color; /* the picture */

/* Spawns a flat glow just above a position that goes from one size and colour to another over its life. Sizes are
   parts of PARTICLE_SIZE_ONE. */
Particle *part_l01_spawn_glow(void *position, int start_color, int end_color, float start_size, float end_size,
                              int life)
{
    Particle *particle;
    SizeTween *tween;

    particle = part_alloc(PARTICLE_SIZE_TWEEN);
    if (particle) {
        tween = (SizeTween *)particle->data;
        qcopy(particle->position, position);
        particle->color = start_color;
        particle->blend = PARTICLE_BLENDS;
        particle->position[2] = particle->position[2] + 0.05f;
        particle->draw_range = PARTICLE_DRAW_RANGE(0.5f, 2);
        particle->shape = 1; /* it lies flat (assumed) */
        particle->texture = *g_glow_particle_color;
        particle->timer = life;
        particle->size = start_size * PARTICLE_SIZE_ONE;
        particle->spin = math_random_int_below(255);
        tween->color_start = start_color;
        tween->color_end = end_color;
        tween->size_start = start_size;
        tween->size_end = end_size;
        tween->inv_life = 1.0f / IntToFloat(life);
    }
    return particle;
}
