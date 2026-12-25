#include "structs/particle.h"
#include "structs/particles/flying.h"
#include "vector_math.h"

#define PUFF_START_COLOR 0x103080
#define PUFF_FADE_TIME 20 /* frames */

/* Aliases that are part of the object. */
extern int func_00283CF0_2(float value); /* FloatToInt */
/* FastTweenColor. KEPT: the float first: retail sets it up before the colours. */
extern int func_00283D38_1(float amount, int from, int to);
extern void func_00282D30_13(void *out, void *vector, float scale); /* FastVecScale */
extern void func_00282CC0_13(void *out, void *a, void *b); /* FastVecAdd */
extern void func_00300190_1(void *out, void *position); /* vec_transform_or_copy */
extern int func_00282978_3(void *timer); /* FastDecTimer */
extern void func_002B9180_6(void *particle); /* part_kill */

extern float math_ease_out_quad(float value);
extern float math_square(float value);

/* Hand-adapted from func_002C8880. */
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
    func_00300190_1(particle->position, particle->position);
    time_left = IntToFloat(particle->timer) / IntToFloat(puff->duration);
    progress = 1.0f - time_left;
    if (puff->is_fading == 0) {
        color = func_00283D38_1(progress, PUFF_START_COLOR, puff->color);
        particle->color = color | (puff->alpha << 24);
        particle->size = puff->size_start + (puff->size_end - puff->size_start) * progress;
        func_00282D30_13(step, direction, puff->speed * math_ease_out_quad(progress));
    } else {
        alpha_start = IntToFloat(puff->alpha);
        alpha_drop = IntToFloat(puff->alpha);
        alpha_drop = alpha_drop * math_square(progress);
        particle->color = puff->color | (func_00283CF0_2(alpha_start - alpha_drop) << 24);
        func_00282D30_13(step, direction, puff->speed);
    }
    func_00282CC0_13(particle->position, step, particle->position);
    particle->spin += puff->spin_speed;
    if (func_00282978_3(&particle->timer)) {
        if (puff->is_fading == 0) {
            puff->is_fading = 1;
            puff->duration = PUFF_FADE_TIME;
            particle->timer = PUFF_FADE_TIME;
        } else {
            func_002B9180_6(particle);
        }
    }
}
