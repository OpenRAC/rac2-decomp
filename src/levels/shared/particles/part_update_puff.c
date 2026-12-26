#include "structs/particle.h"
#include "structs/particles/flying.h"
#include "vector_math.h"
#include "game/math.h"

#define PUFF_START_COLOR 0x103080
#define PUFF_FADE_TIME 20 /* frames */

/* Aliases that are part of the object. */
/* FastTweenColor. KEPT: the float first: retail sets it up before the colours. */
extern int func_00283D38_1(float amount, int from, int to);


/* Hand-adapted from part_update_flying. */
/* Updates a puff: first it grows and turns from dark blue to its colour, then it flies on and fades out. */
void part_update_puff(Particle *particle)
{
    float step[4];
    float direction[4];
    Flying *puff = (Flying *)particle->data;
    float time_left, alpha_drop, alpha_start, progress;
    int color;

    direction[0] = puff->direction[0];
    direction[1] = puff->direction[1];
    direction[2] = puff->direction[2];
    direction[3] = 0;
    vec_transform_or_copy(particle->position, particle->position);
    time_left = IntToFloat(particle->timer) / IntToFloat(puff->duration);
    progress = 1.0f - time_left;
    if (puff->is_fading == 0) {
        color = func_00283D38_1(progress, PUFF_START_COLOR, puff->color);
        particle->color = color | (puff->alpha << 24);
        particle->size = puff->size_start + (puff->size_end - puff->size_start) * progress;
        FastVecScale(step, direction, puff->speed * math_ease_out_quad(progress));
    } else {
        alpha_start = IntToFloat(puff->alpha);
        alpha_drop = IntToFloat(puff->alpha);
        alpha_drop = alpha_drop * math_square(progress);
        particle->color = puff->color | (FloatToInt(alpha_start - alpha_drop) << 24);
        FastVecScale(step, direction, puff->speed);
    }
    FastVecAdd(particle->position, step, particle->position);
    particle->spin += puff->spin_speed;
    if (FastDecTimer(&particle->timer)) {
        if (puff->is_fading == 0) {
            puff->is_fading = 1;
            puff->duration = PUFF_FADE_TIME;
            particle->timer = PUFF_FADE_TIME;
        } else {
            part_kill(particle);
        }
    }
}
