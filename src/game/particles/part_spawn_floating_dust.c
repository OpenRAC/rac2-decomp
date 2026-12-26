/* KEPT: the qcopy options (config/cflags.txt) keep retail's 16-byte copies. */
#include "structs/particle.h"
#include "names.h"
#include "names.h"
#include "structs/particles/floating_dust.h"
#include "vector_math.h"

typedef int Quad __attribute__((mode(TI)));

extern u8 *g_part_tex_floating_dust;

/* Spawns a speck of floating dust with a random size, weight and spin. It fades out in the second half of its life.
   It returns the particle, or 0 when none is free. */
Particle *part_spawn_floating_dust(Quad *position, Quad *velocity, int life)
{
    Particle *particle = part_alloc(PARTICLE_FLOATING_DUST);
    FloatingDust *dust;

    if (particle != 0) {
        dust = (FloatingDust *)particle->data;
        particle->draw_range = PARTICLE_DRAW_RANGE(0.5f, 4);
        particle->blend = PARTICLE_BLENDS;
        particle->shape = 0;
        particle->texture = g_part_tex_floating_dust[0];
        particle->size = math_random_float_range(0.05f, 0.2f) * PARTICLE_SIZE_ONE;
        particle->spin = math_random_int_below(255);
        particle->timer = life;
        *(Quad *)particle->position = *position;
        *(Quad *)dust->velocity = *velocity;
        dust->gravity = math_random_float_range(0.6f, 2.6f) * 0.00027777778f /* 1 / 3600 */;
        dust->full_size = particle->size * 2.0f;
        dust->spin_speed = math_random_int_range(0, 3);
        dust->fade_time = life / 2;
        dust->sway_angle = math_random_angle();
    }
    return particle;
}
