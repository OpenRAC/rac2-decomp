#include "common.h"
#include "pvars/moving_beam.h"
#include "structs/moby.h"
#include "structs/vector.h"

extern int save_is_record_value(int, int);
extern void DeleteMoby(void *);
extern void vec_transform_or_copy(void *, void *);
extern void beam_l00_effect_update(char *);
extern void FastVecAdd(void *, void *, void *);
extern void lerp_vector(void *, void *, void *, float);
extern void beam_spawn_particle(void *, int);
extern int beam_test_segment_hit(char *, void *);
extern int FastDecTimer(void *);

/* Advance a moving effect, clip its path and schedule its next update. */
/* Per-frame update for the moving beam moby (class 1494): moves it, checks what it hits and removes it when done. */
void moving_beam_update(Moby *moby)
{
    float previous[4], midpoint[4];
    MovingBeamVars *state = moby->pvars;
    char *position;
    if (!save_is_record_value(MOBY_CLASS_PULSE_RIFLE, state->weapon_slot)) {
        DeleteMoby(moby);
        return;
    }
    if (moby->state == 2) {
        vec_transform_or_copy(moby->position, moby->position);
        beam_l00_effect_update(moby);
        return;
    }
    if (state->owner_is_hero == 1) {
        *(VecQuad *)previous = *(VecQuad *)state->position;
        position = moby->position;
    } else {
        *(VecQuad *)previous = *(VecQuad *)moby->position;
        position = moby->position;
    }
    FastVecAdd(position, position, state);
    if (state->owner_is_hero == 1)
        FastVecAdd(state->position, state->position, state->velocity);
    if (moby->state == 0)
        moby->state = 1;
    else
        beam_spawn_particle(previous, state->weapon_slot);
    lerp_vector(midpoint, previous, position, 0.5f);
    beam_spawn_particle(midpoint, state->weapon_slot);
    if (moby->position[0] < 2.0f || moby->position[0] > 1021.0f ||
        moby->position[1] < 2.0f || moby->position[1] > 1021.0f ||
        moby->position[2] < 2.0f || moby->position[2] > 1021.0f ||
        beam_test_segment_hit(moby, previous) || FastDecTimer(&state->timer))
        moby->state = 2;
    else
        beam_l00_effect_update(moby);
}
