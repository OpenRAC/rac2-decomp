#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"
typedef int Quad __attribute__((mode(TI)));
extern float g_aim_target_range MACRO_ADDR;
extern int fast_dec_word_timer(int *);
extern void DeleteMoby(void *);
extern void vec_clear_128(Quad *);
extern void matrix_mul_vec3(void *, void *, void *);
extern void FastVecAdd(void *, void *, void *);
extern int FloatToInt(float);

/* Moves the child down its owner's local axis, fading it near the end of its life. */
void sheepinator_trail_update_pal(Moby *actor) {
    char *state = actor->pvars;
    Moby *owner;
    char *owner_state;
    *(float *)(state + 4) += (g_aim_target_range + g_aim_target_range) * 0.020000001f;
    if (fast_dec_word_timer((int *)(state + 8)) || g_aim_target_range * 1.1f <= *(float *)(state + 4)) {
        DeleteMoby(actor);
        return;
    }
    owner = *(char **)state;
    if (!owner || owner->oclass != 0xA5D || owner->state == 0xFE || owner->state == 0xFD) {
        DeleteMoby(actor);
        return;
    }
    owner_state = owner->pvars;
    vec_clear_128((Quad *)actor->position);
    actor->position[1] = -*(float *)(state + 4);
    matrix_mul_vec3(actor->position, actor->position, *(char **)state + 0xC0);
    FastVecAdd(actor->position, actor->position, owner_state);
    *(Quad *)actor->rot = *(Quad *)(*(char **)state + 0xF0);
    if (*(float *)(state + 4) > g_aim_target_range)
        actor->alpha = FloatToInt((1.0f - (*(float *)(state + 4) - g_aim_target_range) * 10.0f) * 127.0f);
    actor->scale = *(float *)(state + 0xC) * 0.1f + (*(float *)(state + 0xC) * *(float *)(state + 4)) / g_aim_target_range;
}
