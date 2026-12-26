/* KEPT: the qcopy options (config/cflags.txt) keep retail's 16-byte copy. */
#include "common.h"
#include "units.h"
#include "structs/particle.h"
#include "structs/vector.h"
#include "structs/particles/drift.h"
#include "vector_math.h"


extern u8 *g_dark_puff_effect_byte; /* the picture */

/* Spawns a puff that goes from orange to a dark grey, grows, and stops after a distance (in units). */
Particle *part_spawn_dark_puff(VecQuad *position, float *direction, int blend, int life, float max_distance)
{
    Particle *particle = part_alloc(PARTICLE_DRIFT);
    DriftMotion *motion;
    int gray;

    if (particle) {
        *(VecQuad *)particle->position = *position;
        motion = (DriftMotion *)particle->data;
        particle->draw_range = PARTICLE_DRAW_RANGE(1.0f, 4);
        particle->blend = blend;
        particle->shape = 0;
        particle->spin = math_random_int_below(255);
        particle->texture = *g_dark_puff_effect_byte;
        particle->timer = life;
        motion->direction[0] = direction[0];
        motion->direction[1] = direction[1];
        motion->direction[2] = direction[2];
        gray = math_random_int_range(15, 11);
        motion->color = (gray << 16) + (gray << 8) + gray;
        motion->spin_speed = math_random_int_range(1, 4);
        motion->life = life;
        motion->flags = 0;
        motion->alpha = math_random_int_range(95, 127);
        motion->size_start = math_random_float_range(0.125f, 0.15f) * (PARTICLE_SIZE_ONE * 0.5f);
        motion->size_end = math_random_float_range(0.25f, 0.5f) * PARTICLE_SIZE_ONE;
        motion->max_distance = FloatToInt(max_distance * 128.0f);
        motion->speed_start = FloatToInt(math_random_float_range(0.9f, 1.1f) * PER_SEC(640));
        motion->speed_end = FloatToInt(math_random_float_range(0.0f, 0.0125f) * 128.0f);
        motion->distance = 0;
        particle->color = ((unsigned)motion->alpha << 24) | 0x103080;
    }
    return particle;
}
