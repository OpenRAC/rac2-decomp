#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"
extern void FastVecSub(float *out, const float *a, const float *b);
extern void vec_scale_to_length(float *out, const float *in, float s);
extern void FastVecAdd(void *a0, void *a1, void *a2);
extern float vec_distance_xy(void *a, void *b);
typedef struct {
    char pad00[4];
    float value;
    int index;
    float limit;
    char *points;
} Path;

/* Moves the object along its path points at a speed that grows over time, or at a fixed speed
   when asked. */
void advance_path_follower_pal(Moby *object, int use_fixed_speed) {
    Path *state = object->pvars;
    float delta[4];

    if (state->index == *(int *)state->points - 1) {
        state->index = 0;
        qcopy(object->position, state->points + 0x10);
    }
    if (use_fixed_speed == 0) {
        if (state->limit < 4.8e+02f) {
            state->value += (0.03333f / state->value) * 0.00020000001f;
        } else {
            state->value += (0.03333f / state->value) * 0.000100000005f;
        }
    } else {
        state->value = 0.50000006f;
    }
    FastVecSub(delta, (float *)(state->points + (state->index * 16 + 0x20)), object->position);
    vec_scale_to_length(delta, delta, state->value);
    FastVecAdd(object->position, object->position, delta);
    if (vec_distance_xy(object->position, state->points + (state->index * 16 + 0x20)) <= state->value * 0.88f)
        state->index += 1;
}
