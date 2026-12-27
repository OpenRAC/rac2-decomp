#include "common.h"
#include "vector_math.h"

#include "structs/moby.h"
typedef struct {
    char pad00[4];
    float value;
    int index;
    float limit;
    char *points;
} AdvancePathFollowerPath;

/* Moves the object along its path points at a speed that grows over time, or at a fixed speed
   when asked. */
void advance_path_follower_pal(Moby *object, int use_fixed_speed) {
    AdvancePathFollowerPath *state = object->pvars;
    float delta[4];

    if (state->index == *(int *)state->points - 1) {
        state->index = 0;
        qcopy(object->position, state->points + 0x10);
    }
    if (use_fixed_speed == 0) {
        if (state->limit < 480.0f) {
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
