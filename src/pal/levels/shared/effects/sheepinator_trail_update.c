#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct SheepinatorTrailVars {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ u8 pad_08[0x4];
    /* 0x0C */ f32 unk_0C;
} SheepinatorTrailVars;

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
    SheepinatorTrailVars *state = actor->pvars;
    Moby *owner;
    char *owner_state;
    state->unk_04 += (g_aim_target_range + g_aim_target_range) * 0.020000001f;
    if (fast_dec_word_timer((int *)((char *)state + 8)) || g_aim_target_range * 1.1f <= state->unk_04) {
        DeleteMoby(actor);
        return;
    }
    owner = *(char **)state;
    if (!owner || owner->oclass != 0xA5D || owner->state == MOBY_FREE || owner->state == MOBY_DELETED) {
        DeleteMoby(actor);
        return;
    }
    owner_state = owner->pvars;
    vec_clear_128((Quad *)actor->position);
    actor->position[1] = -state->unk_04;
    matrix_mul_vec3(actor->position, actor->position, *(char **)(char *)state + 0xC0);
    FastVecAdd(actor->position, actor->position, owner_state);
    *(Quad *)actor->rot = *(Quad *)(*(char **)(char *)state + 0xF0);
    if (state->unk_04 > g_aim_target_range)
        actor->alpha = FloatToInt((1.0f - (state->unk_04 - g_aim_target_range) * 10.0f) * 127.0f);
    actor->scale = state->unk_0C * 0.1f + (state->unk_0C * state->unk_04) / g_aim_target_range;
}
