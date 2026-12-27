#include "common.h"
#include "structs/path.h"
#include "pal_units.h"
#include "pvars/endako_path_actor.h"
#include "structs/moby.h"
#include "structs/voice.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/audio.h"
#include "game/gameplay.h"
#include "globals/path_entry_entry.h"

extern int moby_turn_toward_target_l01_pal(void *, void *);
extern LevelPath *g_paths_l03[];

/* Projects the state position onto its path, clamps lateral displacement,
 * advances the path blend nearby, and maintains its movement sound. */
void rivet_bot_move_along_path_pal(Moby *entity) {
    EndakoPathActorVars *state = entity->pvars;
    LevelPath *entry = g_paths_l03[state->path];
    float delta[4], along[4], across[4], axis[4], point[4], scaled[4];
    float distance;
    float side;
    set_vector_unit_z(axis);
    FastVecSub(along, &entry->points[1], entry->points);
    along[2] = 0;
    FastVecCross(across, along, axis);
    vec_scale_to_length(across, across, 1.0f);
    vec_scale_to_length(along, along, 1.0f);
    FastVecSub(delta, state->aim.position, entry->points);
    delta[2] = 0;
    distance = FastVecDot(delta, across);
    if (distance > state->distance) distance = state->distance;
    else if (distance < -state->distance) distance = -state->distance;
    lerp_vector(point, entry->points, &entry->points[1], state->path_distance);
    vec_scale_to_length(scaled, across, distance);
    FastVecAdd(point, point, scaled);
    FastVecSub(delta, state->aim.position, point);
    delta[2] = 0;
    side = FastVecDot(delta, along);
    if (vec_distance_xy(state->aim.position, point) < 6.0f) {
        float target = (side < 0.0f);
        ApproachValue(&state->path_distance, target, PAL_SPEED(PER_SEC(1)));
    }
    if (fast_vec_dist(entity->position, point) >= 0.5f) {
        if (g_sound_state.voices[state->slot].moby != entity || !g_sound_state.voices[state->slot].state)
            state->slot = PlayMobySound(0, 4, entity);
    } else {
        int slot = state->slot;
        if (slot != -1) {
            if (g_sound_state.voices[slot].moby == entity && g_sound_state.voices[slot].state) snd_stop_voice(slot);
        }
        state->slot = -1;
    }
    moby_turn_toward_target_l01_pal(entity, point);
    state->move.velocity[2] = 0;
}
