#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct JobaBeamPickVars {
    /* 0x00 */ u8 pad_00[0x80];
    /* 0x80 */ f32 unk_80[4];
    /* 0x90 */ u8 pad_90[0x1C8];
    /* 0x258 */ s32 unk_258;
    /* 0x25C */ s32 unk_25C;
} JobaBeamPickVars;

/* EE argument-bank order: owner/index/point/force in a0..a3, range/height in f12/f13. */
extern int weapon_select_aim_target(void *, int, float, float, void *, int);
extern void FastVecSub(void *, const void *, const void *);
extern float math_random_float_range(float, float), vec_dist_squared(const void *, const void *);
extern void vec_add_random_offset(float *, float), vec_scale_to_length(void *, const void *, float);
extern void FastVecAdd(void *, const void *, const void *);
extern void *arena_get_center_point(void *);
extern float g_joba_beam_target_params[] SDATA(D_L11_001B0590);
extern float g_joba_orbit_radius[] SDATA(D_L11_001B0558);

/* Picks a new beam target point near the given point and pulls it toward the arena centre. Returns 1 when the point was already close enough. */
int joba_beam_pick_target_point(Moby *object, float *from, float *to)
{
    JobaBeamPickVars *state = object->pvars;
    float delta[4] __attribute__((aligned(16)));
    float radial[4] __attribute__((aligned(16)));
    float radius, factor, height;
    int result;
    state->unk_258 = weapon_select_aim_target(object, state->unk_25C, 200.0f, 200.0f, from, 0);
    if (state->unk_258 == 1) qcopy(to, state->unk_80);
    else qcopy(to, g_hero.motion.pos);
    factor = 0.2f;
    /* The subtraction writes all 16 bytes, preserving the initialized input W. */
    FastVecSub(delta, to, from);
    result = 0;
    radius = g_joba_beam_target_params[0] + math_random_float_range(-g_joba_beam_target_params[1], g_joba_beam_target_params[1]);
    if (radius * radius < vec_dist_squared(from, to)) {
        vec_add_random_offset(delta, g_joba_beam_target_params[2]);
        vec_scale_to_length(delta, delta, radius);
        FastVecAdd(to, from, delta);
    } else {
        result = 1;
        factor = 0.5f;
    }
    height = to[2];
    FastVecSub(radial, to, arena_get_center_point(object->parent));
    radial[2] = 0.0f;
    vec_scale_to_length(radial, radial, g_joba_orbit_radius[0] - factor);
    FastVecAdd(to, arena_get_center_point(object->parent), radial);
    to[2] = height;
    return result;
}
