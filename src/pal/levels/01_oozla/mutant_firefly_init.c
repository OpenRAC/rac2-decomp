#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"
extern char *g_path_l01_table[];
extern float math_random_float_range(float, float);
extern int func_001163B0(void);
extern void anim_start_blended_pal(void *, int, int, int);
extern void FastVecAdd(void *, void *, void *);
extern int g_oozla_intro_stage;
typedef struct {
    char pad[0x2C];
    float radius;
} L01RadiusRecord;
extern L01RadiusRecord *g_firefly_radius_record;
extern char g_str_firefly_default[] SDATA(D_L01_001AFE38);
extern void moby_update_floor_and_ceiling_heights(void *);
extern int FloatToInt(float);
extern float path_l01_compute_segment_lengths(void *);
extern void moby_set_state(void *, int, int);

/* Sets up a Mutant Firefly when it appears: its speeds, glow, wander timers and starting state (PAL version). */
void mutant_firefly_init_pal(Moby *moby)
{
    char *state = moby->pvars;
    float value;
    L01RadiusRecord *record;

    if (!g_oozla_intro_stage) **(int **)(state + 0x250) = 0;
    qcopy(state + 0x1D0, moby->position);
    moby_update_floor_and_ceiling_heights(moby);
    value = 0.0f;
    *(unsigned char *)(state + 0x48) = FloatToInt(10.0f);
    *(unsigned char *)(state + 0x4A) = FloatToInt(4.0f);
    *(unsigned char *)(state + 0x200) = moby->update_dist;
    if (*(int *)(state + 0x294) != -1) {
        record = g_firefly_radius_record;
        record += *(int *)(state + 0x294);
        value = record->radius;
    }
    if (value > 0.0f) moby->update_dist = FloatToInt(value + 2.0f);
    *(unsigned char *)(state + 0x200) = *(unsigned char *)(state + 0x201) = moby->update_dist;
    if (*(int *)(state + 0x298) != -1) {
        record = g_firefly_radius_record;
        record += *(int *)(state + 0x298);
        value = record->radius;
    }
    if (value > 0.0f) *(unsigned char *)(state + 0x200) = FloatToInt(value + 2.0f);
    if (*(int *)(state + 0x210) != -1) path_l01_compute_segment_lengths(g_path_l01_table[*(int *)(state + 0x210)]);
    if (*(int *)(state + 0x214) != -1) path_l01_compute_segment_lengths(g_path_l01_table[*(int *)(state + 0x214)]);
    *(char **)(state + 0x10) = state + 0x50;
    *(unsigned char *)(state + 0x60) = 9;
    *(float *)(state + 0x80) = 0.3f;
    *(float *)(state + 0x8C) = 0.4f;
    *(unsigned char *)(state + 0xC6) = 1;
    *(unsigned char *)(state + 0x69) = 1;
    *(short *)(state + 0x88) = 0;
    *(unsigned char *)(state + 0x6A) = 0;
    *(int *)(state + 0x98) = 0;
    *(float *)(state + 0x84) = 0.0f;
    *(int *)(state + 0x220) = 0;
    *(unsigned char *)(state + 0x28) = 0;
    *(float *)(state + 0x30) = 0.0f;
    qcopy(state + 0x1E0, moby->position);
    *(float *)(state + 0x240) = 0.0f;
    *(float *)(state + 0x24C) = math_random_float_range(0.0f, 1.0f);
    *(float *)(state + 0x26C) = math_random_float_range(-3.1415927f, 3.1415927f);
    *(float *)(state + 0x270) = math_random_float_range(-3.1415927f, 3.1415927f);
    *(float *)(state + 0x274) = math_random_float_range(-3.1415927f, 3.1415927f);
    *(float *)(state + 0x260) = math_random_float_range(-3.1415927f, 3.1415927f) * 0.0003490659f;
    *(float *)(state + 0x264) = math_random_float_range(-3.1415927f, 3.1415927f) * 0.0003490659f;
    *(float *)(state + 0x268) = math_random_float_range(-3.1415927f, 3.1415927f) * 0.0003490659f;
    *(void **)(state + 0x190) = g_str_firefly_default;
    *(float *)(state + 0x1C0) = moby->pclass->scale;
    *(float *)(state + 0x1B0) = *(float *)(state + 0x30);
    *(short *)(state + 0x202) = -1;
    *(float *)(state + 0x204) = 0.0f;
    *(int *)(state + 0x290) = 0;
    moby->flags = moby->flags | (func_001163B0() & -0x8000);
    *(float *)(state + 0x22C) = 0.0f;
    *(int *)(state + 0xCC) = *(int *)(state + 0x214);
    *(int *)(state + 0x29C) = *(int *)(state + 0x294);
    switch (*(int *)(state + 0x208)) {
    case 0:
        moby->position[2] = *(float *)(state + 0x224) - 1.7f;
        qcopy(state + 0x1D0, moby->position);
        qzero_nc(state + 0x1F0);
        moby->flags &= ~MOBY_IS_TARGET;
        if (moby->next_seq != 1) anim_start_blended_pal(moby, 1, 0, 3);
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        moby->position[2] = *(float *)(state + 0x224);
        moby->position[2] += *(float *)(state + 0x24C) + 1.7f;
        qcopy(state + 0x1D0, moby->position);
        qzero_nc(state + 0x1F0);
        moby->flags |= MOBY_IS_TARGET;
        if (moby->next_seq != 1) anim_start_blended_pal(moby, 1, 0, 3);
        moby_set_state(moby, 6, 0);
        break;
    case 2:
        qcopy(state + 0x1F0, state + 0xD0);
        FastVecAdd(moby->position, moby->position, state + 0x1F0);
        qcopy(state + 0x1D0, moby->position);
        if (moby->next_seq != 5) anim_start_blended_pal(moby, 5, 0, 3);
        moby->flags |= MOBY_IS_TARGET;
        moby_set_state(moby, 4, -1);
        break;
    }
}
