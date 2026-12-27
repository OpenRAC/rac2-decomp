#include "common.h"
#include "structs/particle.h"
#include "pvars/spark_trail.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/collision.h"
#include "game/math.h"
#include "game/moby.h"

extern void *part_spawn_gravity_fade(void *, void *, int, unsigned int, int, int, int, float, float, float, int);
extern void ref_L00_003FC228_00(void (*)(void *), void *);
extern Vec4 g_zero_vector_l00 MACRO_ADDR;
extern unsigned char *g_part_tex_ground_effect_l00;
extern void spark_trail_draw_ribbon(char *);

/* Advance the emitter, spawn its paired particles, and discard out-of-bounds owners. */

void spark_trail_update(Moby *object) {
    float before[4] __attribute__((aligned(16)));
    float scratch[4] __attribute__((aligned(16)));
    float after[4] __attribute__((aligned(16)));
    SparkTrailVars *state = object->pvars;
    char *position = object->position;
    Particle *particle;
    int phase;
    qcopy(before, position);
    gravity_get_up_direction(position, scratch, 1);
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
        particle = part_spawn_gravity_fade(position, &g_zero_vector_l00, 2, 0x00202080,
                               phase, 64, 16, 420000.0f, 420000.0f, 0.0f, 0);
        if (particle != 0) particle->texture = *g_part_tex_ground_effect_l00;
        particle = part_spawn_gravity_fade(position, &g_zero_vector_l00, 2, 0x00202080,
                               (phase + 128) % 255, 64, 16, 420000.0f, 420000.0f, 0.0f, 0);
        if (particle != 0) particle->texture = *g_part_tex_ground_effect_l00;
        ref_L00_003FC228_00((void (*)(void *))spark_trail_draw_ribbon, object);
    }
    if (object->position[0] < 2.0f || object->position[0] > 1021.0f ||
        object->position[1] < 2.0f || object->position[1] > 1021.0f ||
        object->position[2] < 2.0f || object->position[2] > 1021.0f)
        DeleteMoby(object);
}
