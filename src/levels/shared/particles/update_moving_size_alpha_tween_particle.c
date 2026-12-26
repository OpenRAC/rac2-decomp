#include "structs/particle.h"
#include "names.h"
#include "structs/particles/delayed_size_alpha.h"
#include "vector_math.h"

/* A particle is removed when it leaves the map. */
#define WORLD_MIN 2.0f
#define WORLD_MAX 1021.0f
/* Particle.position[3]: not 0, it moves along with what the hero stands on (assumed), from its second frame on. */
#define CARRIED_FROM_NOW 2.0f

extern int fast_dec_word_timer(void *timer); /* FastDecTimer for a 32-bit timer */
extern void vec_transform_or_copy(void *out, void *position);

/* Copies x, y and z and clears w (RAC1's vcopy_273090). */
static __inline__ void copy_xyz(float *out, float *in)
{
    out[0] = in[0];
    out[1] = in[1];
    out[2] = in[2];
    *(int *)&out[3] = 0;
}

/* After its delay a particle flies on, goes quickly halfway to its end size and half its alpha, and then slowly the
   rest of the way (RAC1's update_moving_size_alpha_tween_particle is alike). */
void UpdateMovingSizeAlphaTweenParticle(Particle *particle)
{
    DelayedSizeAlpha *tween = (DelayedSizeAlpha *)particle->data;
    float progress;
    float velocity[4] __attribute__((aligned(16)));
    int alpha;

    particle->spin += tween->spin_speed;
    if (fast_dec_word_timer(&tween->delay)) {
        if (tween->life - particle->timer < tween->first_part) {
            int max_alpha;
            int half_alpha;

            progress = (float)(tween->life - particle->timer) * 0.2f;
            particle->size = tween->start_size + ((tween->end_size + tween->start_size) * 0.5f - tween->start_size)
                             * progress;
            half_alpha = tween->max_alpha >> 1;
            max_alpha = tween->max_alpha;
            alpha = FloatToInt((float)max_alpha + (float)(half_alpha - max_alpha) * progress);
        } else {
            /* KEPT: the division on a line of its own: built with -g, whose line label puts nops before it. */
            progress = IntToFloat(tween->life - 6);
            progress = (float)particle->timer / progress;
            particle->size = tween->end_size + ((tween->end_size + tween->start_size) * 0.5f - tween->end_size)
                             * progress;
            alpha = FloatToInt((float)(tween->max_alpha >> 1) * progress);
        }
        particle->color = (alpha << 24) | (particle->color & PARTICLE_RGB);
        copy_xyz(velocity, tween->velocity);
        FastVecAdd(particle->position, particle->position, velocity);
        if ((particle->position[0] < WORLD_MIN) || (particle->position[0] > WORLD_MAX) ||
            (particle->position[1] < WORLD_MIN) || (particle->position[1] > WORLD_MAX) ||
            (particle->position[2] < WORLD_MIN) || (particle->position[2] > WORLD_MAX) ||
            FastDecTimer(&particle->timer)) {
            part_kill(particle);
            return;
        }
    }
    if (particle->position[3] != 0.0f) {
        if (particle->position[3] == CARRIED_FROM_NOW) {
            vec_transform_or_copy(particle->position, particle->position);
        }
        particle->position[3] = CARRIED_FROM_NOW;
    }
}
