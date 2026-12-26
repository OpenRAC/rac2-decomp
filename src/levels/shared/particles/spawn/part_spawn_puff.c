/* KEPT: the qcopy options (config/cflags.txt) keep retail's 16-byte copy. */
#include "common.h"
#include "structs/particle.h"
#include "structs/vector.h"
#include "structs/particles/flying.h"
#include "vector_math.h"


extern u8 *g_puff_effect_byte; /* the picture */

/* Spawns a puff that goes from orange to a dark grey, speeds up and grows. */
Particle *part_l00_spawn_puff(VecQuad *position, float *direction, int blend, int life, float speed)
{
    Particle *particle = part_alloc(PARTICLE_FLYING);
    Flying *data;
    int gray;

    if (particle) {
        *(VecQuad *)particle->position = *position;
        data = (Flying *)particle->data;
        particle->draw_range = PARTICLE_DRAW_RANGE(1.0f, 4);
        particle->blend = blend;
        particle->shape = 0;
        particle->spin = math_random_int_below(255);
        particle->texture = *g_puff_effect_byte;
        particle->timer = life;
        data->direction[0] = direction[0];
        data->direction[1] = direction[1];
        data->direction[2] = direction[2];
        gray = math_random_int_range(15, 31);
        data->color = (gray << 16) + (gray << 8) + gray;
        data->spin_speed = math_random_int_range(1, 4);
        data->duration = life;
        data->is_fading = 0;
        data->alpha = math_random_int_range(95, 127);
        data->size_start = math_random_float_range(0.0625f, 0.125f) * PARTICLE_SIZE_ONE;
        data->size_end = math_random_float_range(0.5f, 0.6f) * PARTICLE_SIZE_ONE;
        data->speed = speed;
        particle->color = ((unsigned)data->alpha << 24) | 0x103080;
    }
    return particle;
}
