#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct MobyPushVars {
    /* 0x00 */ u8 pad_00[0x198];
    /* 0x198 */ void *unk_198;
    /* 0x19C */ u8 pad_19C[0x14];
    /* 0x1B0 */ f32 unk_1B0[4];
} MobyPushVars;

extern char *moby_get_private_value_2(u8 *);
extern float math_fabs(float);
extern void FastVecSub(void *, void *, void *);
extern void vec_scale_to_length(void *, void *, float);
extern void FastVecAdd(void *, void *, void *);
extern void vec_clamp_length(float *, float);
extern float g_moby_l03_push_scale __attribute__((sda));
extern float g_moby_push_clamp __attribute__((sda));

/* Pushes the object toward a target point by adding a scaled offset to its drift velocity. */
void moby_push_toward_target(Moby *object, void *target)
{
    float delta[4];
    MobyPushVars *state;
    u8 *attachment;
    if (object->state != 4 && object->state != 2)
        return;
    state = object->pvars;
    if (state->unk_198 != 0) {
        attachment = (u8 *)moby_get_private_value_2(state->unk_198);
        if (attachment != 0 && 0.0016666668234393f < math_fabs(*(float *)(attachment + 0x18)))
            return;
    }
    FastVecSub(delta, object->position, target);
    delta[2] = 0.0f;
    vec_scale_to_length(delta, delta, (g_moby_l03_push_scale + g_moby_l03_push_scale) * 0.00027777778f);
    FastVecAdd(state->unk_1B0, state->unk_1B0, delta);
    vec_clamp_length(state->unk_1B0, g_moby_push_clamp * 0.016666668f);
}
