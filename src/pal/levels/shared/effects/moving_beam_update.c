#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"
typedef int VectorBits __attribute__((mode(TI)));
extern int save_is_record_value(int, int);
extern void DeleteMoby(void *);
extern void vec_transform_or_copy(void *, void *);
extern void beam_l00_effect_update(char *);
extern void FastVecAdd(void *, void *, void *);
extern void lerp_vector(void *, void *, void *, float);
extern void beam_spawn_particle_pal(void *, int);
extern int beam_test_segment_hit_pal(char *, void *);
extern int FastDecTimer(void *);

/* Advance a moving effect, clip its path and schedule its next update. */
void moving_beam_update_pal(Moby *moby)
{
    float previous[4], midpoint[4];
    char *state = moby->pvars;
    char *position;
    if (!save_is_record_value(0x5CB, *(short *)(state + 0x1A))) {
        DeleteMoby(moby);
        return;
    }
    if (moby->state == 2) {
        vec_transform_or_copy(moby->position, moby->position);
        beam_l00_effect_update(moby);
        return;
    }
    if (*(short *)(state + 0x12) == 1) {
        *(VectorBits *)previous = *(VectorBits *)(state + 0x30);
        position = moby->position;
    } else {
        *(VectorBits *)previous = *(VectorBits *)moby->position;
        position = moby->position;
    }
    FastVecAdd(position, position, state);
    if (*(short *)(state + 0x12) == 1)
        FastVecAdd(state + 0x30, state + 0x30, state + 0x20);
    if (moby->state == 0)
        moby->state = 1;
    else
        beam_spawn_particle_pal(previous, *(short *)(state + 0x1A));
    lerp_vector(midpoint, previous, position, 0.5f);
    beam_spawn_particle_pal(midpoint, *(short *)(state + 0x1A));
    if (moby->position[0] < 2.0f || moby->position[0] > 1021.0f ||
        moby->position[1] < 2.0f || moby->position[1] > 1021.0f ||
        moby->position[2] < 2.0f || moby->position[2] > 1021.0f ||
        beam_test_segment_hit_pal(moby, previous) || FastDecTimer(state + 0x10))
        moby->state = 2;
    else
        beam_l00_effect_update(moby);
}
