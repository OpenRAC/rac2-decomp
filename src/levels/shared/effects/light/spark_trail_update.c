#include "common.h"
#include "pvars/spark_trail.h"
#include "structs/moby.h"
#include "structs/vector.h"
extern void gravity_get_up_direction(char *, char *, int);
extern void vec_transform_or_copy(void *, void *);
extern void FastVecAdd(void *, void *, void *);
extern int fast_dec_word_timer(int *);
extern void DeleteMoby(void *);
extern int math_random_int_below(int);
extern void *part_spawn_gravity_fade(void *, void *, int, unsigned int, int, int, int, float, float, float, int);
extern void ref_L00_003FC228_00(void (*)(void *), void *);
extern char g_default_vector[] MACRO_ADDR;
extern unsigned char *g_effect_param_pointer_b;
extern void spark_trail_draw_ribbon(char *);
extern void large_spark_trail_draw_ribbon(char *);

/* Advance the emitter, spawn its paired particles, and discard out-of-bounds owners. */

void spark_trail_update(Moby *object) {
    float before[4] __attribute__((aligned(16)));
    float scratch[4] __attribute__((aligned(16)));
    float after[4] __attribute__((aligned(16)));
    SparkTrailVars *state = object->pvars;
    char *position = object->position;
    unsigned char *particle;
    int phase;
    qcopy(before, position);
    gravity_get_up_direction(position, (char *)scratch, 1);
    qcopy(after, position);
    vec_transform_or_copy(position, position);
    vec_transform_or_copy(state->position, state->position);
    if (object->state == 0) {
        /* Only the far end of the trail (pvars +0x50) moves, by the velocity at +0x20; the moby
           is removed when the timer at +0x38 runs out. */
        FastVecAdd(state->position, state->position, state->velocity);
        if (fast_dec_word_timer((int *)&state->life)) {
            DeleteMoby(object);
            return;
        }
        phase = math_random_int_below(255);
        particle = part_spawn_gravity_fade(position, g_default_vector, 2, 0x00202080,
                               phase, 64, 16, 420000.0f, 420000.0f, 0.0f, 0);
        if (particle != 0) particle[2] = *g_effect_param_pointer_b;
        particle = part_spawn_gravity_fade(position, g_default_vector, 2, 0x00202080,
                               (phase + 128) % 255, 64, 16, 420000.0f, 420000.0f, 0.0f, 0);
        if (particle != 0) particle[2] = *g_effect_param_pointer_b;
        ref_L00_003FC228_00((void (*)(void *))spark_trail_draw_ribbon, object);
    }
    if (object->position[0] < 2.0f || object->position[0] > 1021.0f ||
        object->position[1] < 2.0f || object->position[1] > 1021.0f ||
        object->position[2] < 2.0f || object->position[2] > 1021.0f)
        DeleteMoby(object);
}
