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

    if (!g_oozla_intro_stage) *(int *)state->group_count = 0;
    qcopy(state->ground_point, moby->position);
    moby_update_floor_and_ceiling_heights(moby);
    value = 0.0f;
    state->info.look_range = FloatToInt(10.0f);
    state->info.look_height = FloatToInt(4.0f);
    state->update_distance = moby->update_dist;
    if (state->near_record != -1) {
        record = g_firefly_radius_record;
        record += state->near_record;
        value = record->radius;
    }
    if (value > 0.0f) moby->update_dist = FloatToInt(value + 2.0f);
    state->update_distance = state->full_update_distance = moby->update_dist;
    if (state->far_record != -1) {
        record = g_firefly_radius_record;
        record += state->far_record;
        value = record->radius;
    }
    if (value > 0.0f) state->update_distance = FloatToInt(value + 2.0f);
    if (state->shape_index != -1) path_l01_compute_segment_lengths(g_path_l01_table[state->shape_index]);
    if (state->chase_path != -1) path_l01_compute_segment_lengths(g_path_l01_table[state->chase_path]);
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
    state->frames_awake = 0;
    state->info.weight = 0;
    state->info.aim_height = 0.0f;
    qcopy(state->goal, moby->position);
    state->radius = 0.0f;
    state->bob_height = math_random_float_range(0.0f, 1.0f);
    state->sway_phase_x = math_random_float_range(-3.1415927f, 3.1415927f);
    state->sway_phase_y = math_random_float_range(-3.1415927f, 3.1415927f);
    state->bob_phase = math_random_float_range(-3.1415927f, 3.1415927f);
    state->sway_speed_x = math_random_float_range(-3.1415927f, 3.1415927f) * 0.0003490659f;
    state->sway_speed_y = math_random_float_range(-3.1415927f, 3.1415927f) * 0.0003490659f;
    state->sway_size = math_random_float_range(-3.1415927f, 3.1415927f) * 0.0003490659f;
    state->unk_190 = g_str_firefly_default;
    state->scale = moby->pclass->scale;
    state->aim_height = state->info.aim_height;
    state->glow_slot = -1;
    state->glow_level = 0.0f;
    *(int *)&state->spark_effect = 0;
    moby->flags = moby->flags | (func_001163B0() & -0x8000);
    state->range = 0.0f;
    state->reaction.area_path = state->chase_path;
    state->aim_target = state->near_record;
    switch (state->attack_kind) {
    case 0:
        moby->position[2] = state->lowest_z - 1.7f;
        qcopy(state->ground_point, moby->position);
        qzero_nc(&state->movement);
        moby->flags &= ~MOBY_IS_TARGET;
        if (moby->next_seq != 1) anim_start_blended_pal(moby, 1, 0, 3);
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        moby->position[2] = state->lowest_z;
        moby->position[2] += state->bob_height + 1.7f;
        qcopy(state->ground_point, moby->position);
        qzero_nc(&state->movement);
        moby->flags |= MOBY_IS_TARGET;
        if (moby->next_seq != 1) anim_start_blended_pal(moby, 1, 0, 3);
        moby_set_state(moby, 6, 0);
        break;
    case 2:
        qcopy(&state->movement, state->reaction.velocity);
        FastVecAdd(moby->position, moby->position, &state->movement);
        qcopy(state->ground_point, moby->position);
        if (moby->next_seq != 5) anim_start_blended_pal(moby, 5, 0, 3);
        moby->flags |= MOBY_IS_TARGET;
        moby_set_state(moby, 4, -1);
        break;
    }
}
