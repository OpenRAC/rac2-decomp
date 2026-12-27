#include "names.h"
/* KEPT: the qcopy options (config/cflags.txt) keep retail's 16-byte copy. */
#include "common.h"
#include "structs/particle.h"
#include "structs/vector.h"
#include "vector_math.h"


extern u8 *g_part_tex_effect_record_l04;

/* Spawns a bright light that stands still for 2 frames, turned at random. */
Particle *part_spawn_effect_record(VecQuad *position, int color, float size)
{
    Particle *particle = part_alloc(PARTICLE_EXPIRING_2);

    if (particle != 0) {
        particle->color = color;
        particle->draw_range = PARTICLE_DRAW_RANGE(0.5f, 15);
        particle->blend = PARTICLE_ADDS;
        particle->shape = 0;
        particle->texture = *g_part_tex_effect_record_l04;
        particle->size = size;
        particle->spin = math_random_int_below(255);
        particle->timer = 2;
        *(VecQuad *)particle->position = *position;
    }
    return particle;
}
