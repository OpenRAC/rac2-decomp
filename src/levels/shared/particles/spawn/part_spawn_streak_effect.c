/* KEPT: the qcopy options (config/cflags.txt) keep retail's 16-byte copies. */
#include "structs/particle.h"
#include "vector_math.h"

/* Particle.data of PARTICLE_STREAK: a line from Particle.position to `end`. */
typedef struct {
    f32 end[4]; /* end[3]: the width there (assumed) */
    f32 velocity[4]; /* velocity[3]: how much alpha it loses each frame */
} Streak;

extern u8 *g_streak_effect_byte; /* the picture */

/* Spawns a short faint blue streak at a position that flies with a velocity. */
Particle *part_spawn_streak_effect(void *position, void *velocity)
{
    Particle *particle = part_alloc(PARTICLE_STREAK);
    float *velocity_out;
    float *end;
    int color;

    if (particle) {
        color = (math_random_int_below(6) * 6 + 64) | 0x78404000;
        particle->color = color;
        *(s32 *)&particle->size = color; /* the colour of the other end (assumed) */
        particle->draw_range = PARTICLE_DRAW_RANGE(0.5f, 2);
        particle->blend = PARTICLE_ADDS;
        particle->shape = 3; /* a line between two places (assumed) */
        particle->texture = *g_streak_effect_byte;
        qcopy(particle->position, position);
        velocity_out = ((Streak *)particle->data)->velocity;
        qcopy(velocity_out, velocity);
        /* It is as long as it flies in two frames. */
        end = ((Streak *)particle->data)->end;
        FastVecSub(end, position, velocity_out);
        FastVecSub(end, end, velocity_out);
        velocity_out[3] = 6.0f;
        particle->position[3] = 0.09f;
        ((Streak *)particle->data)->end[3] = 0.5f;
    }
    return particle;
}
