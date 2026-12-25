#include "structs/effect_slot.h"
#include "vector_math.h"

/* The part of the hero that this file reads. */
typedef struct {
    u8 unk_00[0x348];
    /* 0x348 */ s16 attached; /* his moby says which way is up (assumed) */
    u8 unk_34A[0x1F46];
    /* 0x2290 */ Moby *moby;
} HeroState;

extern HeroState g_hero_state;
extern int g_ground_check_inhibit MACRO_ADDR;
extern int g_hero_effect_inhibit MACRO_ADDR;
/* KEPT: g_hero_effect_inhibit again. Retail reads it by its address for the tests and through $gp for the weight. */
extern int D_001A8CA4_gp SDATA(D_001A8CA4) __attribute__((sda));

/* Which way is up at a position (assumed: it also gives the direction of gravity). */
extern void cam_compute_view_direction(void *position, void *out, int mode);
extern void FastVecCross(void *out, void *a, void *b);
extern void multiply_quaternions(void *out, void *a, void *b);

/* Turns a direction by as much as the up direction turned since the last call, times the weight of the effect slot.
   Its length and its fourth value stay. */
void part_steer_effect_direction(int index, float *direction, void *position)
{
    float old_up[4] __attribute__((aligned(16)));
    float axis[4] __attribute__((aligned(16)));
    float rotation[4] __attribute__((aligned(16)));
    float conjugate[4] __attribute__((aligned(16)));
    float rotated[4] __attribute__((aligned(16)));
    float origin[4] __attribute__((aligned(16)));
    EffectSlot *slot;
    float weight;
    float length, saved_w, angle, cosine;
    int on_ground_mode;

    if (index < 0) {
        return;
    }
    on_ground_mode = g_ground_check_inhibit;
    /* Without these three, up is the same everywhere (assumed). */
    if (!on_ground_mode && !g_hero_effect_inhibit && !g_hero_state.attached) {
        return;
    }
    slot = &g_effect_slot_table[index];
    weight = 1.0f;
    if (position) {
        qcopy(origin, position);
    } else {
        if (!slot->owner) {
            return;
        }
        qcopy(origin, slot->owner->position);
    }
    if (g_hero_state.attached) {
        if (D_001A8CA4_gp) {
            weight = slot->hero_weight;
        } else {
            weight = slot->attached_weight;
        }
    } else if (D_001A8CA4_gp) {
        weight = slot->hero_weight;
    }
    if (on_ground_mode) {
        weight = slot->ground_weight;
    }
    qcopy(old_up, slot->up);
    saved_w = direction[3];
    direction[3] = 0.0f;
    length = FastVecLength(direction);
    if (g_hero_state.attached && !g_hero_effect_inhibit) {
        qcopy(slot->up, g_hero_state.moby->rot_rows[2]);
    } else {
        cam_compute_view_direction(origin, slot, 1);
    }
    vec_scale_to_length(direction, direction, 1.0f);
    FastVecCross(axis, old_up, slot);
    /* The rotation is a quaternion: turn by it with q * direction * conjugate(q). */
    angle = -FastVecDot(old_up, slot);
    angle *= weight * 0.5f;
    FastVecScale(rotation, axis, math_fast_sin_or_cos_b(angle));
    cosine = math_fast_sin_or_cos_a(angle);
    conjugate[0] = -rotation[0];
    conjugate[1] = -rotation[1];
    conjugate[2] = -rotation[2];
    rotation[3] = cosine;
    conjugate[3] = cosine;
    multiply_quaternions(rotated, rotation, direction);
    multiply_quaternions(direction, rotated, conjugate);
    vec_scale_to_length(direction, direction, length);
    direction[3] = saved_w;
}
