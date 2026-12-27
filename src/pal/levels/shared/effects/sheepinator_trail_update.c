#include "common.h"
#include "pal_units.h"
#include "game/math.h"
#include "game/moby.h"
#include "vector_math.h"

#include "moby_classes.h"
#include "pvars/sheepinator_trail.h"
#include "structs/moby.h"
#include "structs/vector.h"

extern float g_aim_target_max_distance MACRO_ADDR;

/* Moves the child down its owner's local axis, fading it near the end of its life. */
void sheepinator_trail_update_pal(Moby *actor) {
    SheepinatorTrailVars *state = actor->pvars;
    Moby *owner;
    char *owner_state;
    state->distance += (g_aim_target_max_distance + g_aim_target_max_distance) * PAL_SPEED(PER_SEC(1));
    if (fast_dec_word_timer((int *)(&state->timer)) || g_aim_target_max_distance * 1.1f <= state->distance) {
        DeleteMoby(actor);
        return;
    }
    owner = (char *)state->owner;
    if (!owner || owner->oclass != MOBY_CLASS_SHEEPINATOR || owner->state == MOBY_FREE || owner->state == MOBY_DELETED) {
        DeleteMoby(actor);
        return;
    }
    owner_state = owner->pvars;
    vec_clear_128((VecQuad *)actor->position);
    actor->position[1] = -state->distance;
    matrix_mul_vec3(actor->position, actor->position, state->owner->rot_rows);
    FastVecAdd(actor->position, actor->position, owner_state);
    vec_copy(actor->rot, state->owner->rot);
    if (state->distance > g_aim_target_max_distance)
        actor->alpha = FloatToInt((1.0f - (state->distance - g_aim_target_max_distance) * 10.0f) * 127.0f);
    actor->scale = state->start_scale * 0.1f + (state->start_scale * state->distance) / g_aim_target_max_distance;
}
