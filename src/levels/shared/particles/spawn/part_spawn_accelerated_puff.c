/* KEPT: the qcopy options (config/cflags.txt) keep retail's 16-byte copy. */
#include "common.h"
#include "units.h"
#include "pvars/colliding_trail_projectile.h"
#include "structs/particle.h"
#include "structs/vector.h"
#include "structs/particles/color_changing.h"
#include "vector_math.h"


extern u8 *g_accelerated_puff_byte; /* the picture */

/* Spawns a puff that goes from orange to a dark grey and is pushed by a second velocity, drift. */
Particle *part_spawn_accelerated_puff(VecQuad *position, CollidingTrailProjectileVars *velocity, float *drift, int blend, int life, float scale)
{
    Particle *particle = part_alloc(PARTICLE_COLOR_CHANGING);
    ColorChanging *data;
    int gray, alpha;
    float *drift_out;

    if (particle) {
        *(VecQuad *)particle->position = *position;
        data = (ColorChanging *)particle->data;
        particle->draw_range = PARTICLE_DRAW_RANGE(1.0f, 4);
        particle->blend = blend;
        particle->shape = 0;
        particle->spin = math_random_int_below(255);
        particle->texture = *g_accelerated_puff_byte;
        particle->timer = life;
        data->velocity[0] = velocity->velocity_x;
        data->velocity[1] = velocity->velocity_y;
        data->velocity[2] = velocity->velocity_z;
        drift_out = data->drift;
        drift_out[0] = drift[0];
        drift_out[1] = drift[1];
        drift_out[2] = drift[2];
        gray = math_random_int_range(0, 11);
        alpha = math_random_int_range(0, 15);
        data->gray_alpha = gray | (alpha << 4);
        data->fading_spin = math_random_int_range(1, 4) << 4;
        data->life = life;
        data->size_start = FloatToInt(math_random_float_range(0.15f, 0.25f) * 128.0f);
        data->size_end = FloatToInt(math_random_float_range(0.5f, 1.0f) * 128.0f);
        data->speed_start = FloatToInt(math_random_float_range(0.9f, 1.1f) * PER_SEC(640));
        data->speed_end = FloatToInt(math_random_float_range(0.0f, 0.0125f) * 128.0f);
        data->drift_scale = FloatToInt(scale * 128.0f);
        particle->color = ((unsigned)(alpha + 0x70) << 24) | 0x103080;
    }
    return particle;
}
