#include "include_asm.h"

#include "common.h"
#include "pvars/sheepinator_trail.h"
#include "structs/moby.h"
#include "structs/vector.h"

extern float g_aim_target_range MACRO_ADDR;
extern int fast_dec_word_timer(int *);
extern void DeleteMoby(void *);
extern void vec_clear_128(VecQuad *);
extern void matrix_mul_vec3(void *, void *, void *);
extern void FastVecAdd(void *, void *, void *);
extern int FloatToInt(float);

/* Moves the child down its owner's local axis, fading it near the end of its life. */
void sheepinator_trail_update_pal(Moby *actor) {
    SheepinatorTrailVars *state = actor->pvars;
    Moby *owner;
    char *owner_state;
    state->distance += (g_aim_target_range + g_aim_target_range) * 0.020000001f;
    if (fast_dec_word_timer((int *)(&state->timer)) || g_aim_target_range * 1.1f <= state->distance) {
        DeleteMoby(actor);
        return;
    }
    owner = (char *)state->owner;
    if (!owner || owner->oclass != 0xA5D || owner->state == MOBY_FREE || owner->state == MOBY_DELETED) {
        DeleteMoby(actor);
        return;
    }
    owner_state = owner->pvars;
    vec_clear_128((VecQuad *)actor->position);
    actor->position[1] = -state->distance;
    matrix_mul_vec3(actor->position, actor->position, state->owner->rot_rows);
    FastVecAdd(actor->position, actor->position, owner_state);
    *(VecQuad *)actor->rot = *(VecQuad *)state->owner->rot;
    if (state->distance > g_aim_target_range)
        actor->alpha = FloatToInt((1.0f - (state->distance - g_aim_target_range) * 10.0f) * 127.0f);
    actor->scale = state->start_scale * 0.1f + (state->start_scale * state->distance) / g_aim_target_range;
}
