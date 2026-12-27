#include "common.h"
#include "pal_units.h"
#include "structs/particle.h"
#include "pvars/colliding_trail_projectile.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "structs/particles/drift.h"
#include "structs/particles/color_changing.h"

extern u8 *g_dark_puff_effect_byte; /* the picture */

/* Spawns a dark puff particle with the given velocity and lifetime (PAL). */
Particle *part_spawn_dark_puff_pal(VecQuad *position, float *direction, int blend, int life, float max_distance)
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
        motion->speed_start = FloatToInt(math_random_float_range(0.9f, 1.1f) * PAL_SPEED(PER_SEC(640)));
        motion->speed_end = FloatToInt(math_random_float_range(0.0f, 0.0125f) * 128.0f);
        motion->distance = 0;
        particle->color = ((unsigned)motion->alpha << 24) | 0x103080;
    }
    return particle;
}

extern u8 *g_accelerated_puff_byte; /* the picture */

/* Spawns a puff particle that is also pushed by an acceleration (PAL). */
Particle *part_spawn_accelerated_puff_pal(VecQuad *position, CollidingTrailProjectileVars *velocity, float *drift, int blend, int life, float scale)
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
        data->speed_start = FloatToInt(math_random_float_range(0.9f, 1.1f) * PAL_SPEED(PER_SEC(640)));
        data->speed_end = FloatToInt(math_random_float_range(0.0f, 0.0125f) * 128.0f);
        data->drift_scale = FloatToInt(scale * 128.0f);
        particle->color = ((unsigned)(alpha + 0x70) << 24) | 0x103080;
    }
    return particle;
}
