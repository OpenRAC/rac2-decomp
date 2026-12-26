#include "include_asm.h"

#include "common.h"
#include "pvars/mutant_firefly.h"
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
    MutantFireflyVars *state = moby->pvars;
    float value;
    L01RadiusRecord *record;

    if (!g_oozla_intro_stage) *(int *)state->unk_250 = 0;
    qcopy(state->unk_1D0, moby->position);
    moby_update_floor_and_ceiling_heights(moby);
    value = 0.0f;
    state->info.look_range = FloatToInt(10.0f);
    state->info.look_height = FloatToInt(4.0f);
    state->unk_200 = moby->update_dist;
    if (state->unk_294 != -1) {
        record = g_firefly_radius_record;
        record += state->unk_294;
        value = record->radius;
    }
    if (value > 0.0f) moby->update_dist = FloatToInt(value + 2.0f);
    state->unk_200 = state->unk_201 = moby->update_dist;
    if (state->unk_298 != -1) {
        record = g_firefly_radius_record;
        record += state->unk_298;
        value = record->radius;
    }
    if (value > 0.0f) state->unk_200 = FloatToInt(value + 2.0f);
    if (state->shape_index != -1) path_l01_compute_segment_lengths(g_path_l01_table[state->shape_index]);
    if (state->unk_214 != -1) path_l01_compute_segment_lengths(g_path_l01_table[state->unk_214]);
    state->blocks.reaction = ((char *)&state->reaction.fade.timer);
    state->reaction.state = 9;
    state->reaction.radius = 0.3f;
    state->reaction.bounce = 0.4f;
    state->reaction.no_motion = 1;
    state->reaction.burn_particles = 1;
    state->reaction.flags = 0;
    state->reaction.phase = 0;
    state->reaction.behavior = 0;
    state->reaction.height = 0.0f;
    state->unk_220 = 0;
    state->info.weight = 0;
    state->info.aim_height = 0.0f;
    qcopy(state->unk_1E0, moby->position);
    state->radius = 0.0f;
    state->unk_24C = math_random_float_range(0.0f, 1.0f);
    state->unk_26C = math_random_float_range(-3.1415927f, 3.1415927f);
    state->unk_270 = math_random_float_range(-3.1415927f, 3.1415927f);
    state->unk_274 = math_random_float_range(-3.1415927f, 3.1415927f);
    state->unk_260 = math_random_float_range(-3.1415927f, 3.1415927f) * 0.0003490659f;
    state->unk_264 = math_random_float_range(-3.1415927f, 3.1415927f) * 0.0003490659f;
    state->unk_268 = math_random_float_range(-3.1415927f, 3.1415927f) * 0.0003490659f;
    state->unk_190 = g_str_firefly_default;
    state->unk_1C0 = moby->pclass->scale;
    state->unk_1B0 = state->info.aim_height;
    state->unk_202 = -1;
    state->unk_204 = 0.0f;
    *(int *)&state->unk_290 = 0;
    moby->flags = moby->flags | (func_001163B0() & -0x8000);
    state->range = 0.0f;
    state->reaction.area_path = state->unk_214;
    state->unk_29C = state->unk_294;
    switch (state->unk_208) {
    case 0:
        moby->position[2] = state->unk_224 - 1.7f;
        qcopy(state->unk_1D0, moby->position);
        qzero_nc(&state->movement);
        moby->flags &= ~MOBY_IS_TARGET;
        if (moby->next_seq != 1) anim_start_blended_pal(moby, 1, 0, 3);
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        moby->position[2] = state->unk_224;
        moby->position[2] += state->unk_24C + 1.7f;
        qcopy(state->unk_1D0, moby->position);
        qzero_nc(&state->movement);
        moby->flags |= MOBY_IS_TARGET;
        if (moby->next_seq != 1) anim_start_blended_pal(moby, 1, 0, 3);
        moby_set_state(moby, 6, 0);
        break;
    case 2:
        qcopy(&state->movement, state->reaction.velocity);
        FastVecAdd(moby->position, moby->position, &state->movement);
        qcopy(state->unk_1D0, moby->position);
        if (moby->next_seq != 5) anim_start_blended_pal(moby, 5, 0, 3);
        moby->flags |= MOBY_IS_TARGET;
        moby_set_state(moby, 4, -1);
        break;
    }
}
