#include "common.h"
#include "pvars/mutant_firefly.h"
#include "structs/moby.h"

extern char *g_path_l01_table[];
extern float math_random_float_range(float, float);
extern int func_001163B0(void);
extern void anim_start_blended(void *, int, int, int);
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

/* Sets up a Mutant Firefly when it first appears: size, starting height, random spin, timers and its first animation. */
void mutant_firefly_init(Moby *moby)
{
    MutantFireflyVars *vars = moby->pvars;
    float radius_value;
    L01RadiusRecord *record;

    if (!g_oozla_intro_stage) *(s32 *)vars->group_count = 0;
    qcopy(vars->ground_point, moby->position);
    moby_update_floor_and_ceiling_heights(moby);
    radius_value = 0.0f;
    vars->info.look_range = FloatToInt(10.0f);
    vars->info.look_height = FloatToInt(4.0f);
    vars->update_distance = moby->update_dist;
    if (vars->near_record != -1) {
        record = g_firefly_radius_record;
        record += vars->near_record;
        radius_value = record->radius;
    }
    if (radius_value > 0.0f) moby->update_dist = FloatToInt(radius_value + 2.0f);
    vars->update_distance = vars->full_update_distance = moby->update_dist;
    if (vars->far_record != -1) {
        record = g_firefly_radius_record;
        record += vars->far_record;
        radius_value = record->radius;
    }
    if (radius_value > 0.0f) vars->update_distance = FloatToInt(radius_value + 2.0f);
    if (vars->shape_index != -1) path_l01_compute_segment_lengths(g_path_l01_table[vars->shape_index]);
    if (vars->chase_path != -1) path_l01_compute_segment_lengths(g_path_l01_table[vars->chase_path]);
    vars->blocks.reaction = ((char *)&vars->reaction.fade.timer);
    vars->reaction.state = 9;
    vars->reaction.radius = 0.3f;
    vars->reaction.bounce = 0.4f;
    vars->reaction.no_motion = 1;
    vars->reaction.burn_particles = 1;
    vars->reaction.flags = 0;
    vars->reaction.phase = 0;
    vars->reaction.behavior = 0;
    vars->reaction.height = 0.0f;
    vars->frames_awake = 0;
    vars->info.weight = 0;
    vars->info.aim_height = 0.0f;
    qcopy(vars->goal, moby->position);
    vars->radius = 0.0f;
    vars->bob_height = math_random_float_range(0.0f, 1.0f);
    vars->sway_phase_x = math_random_float_range(-3.1415927f, 3.1415927f);
    vars->sway_phase_y = math_random_float_range(-3.1415927f, 3.1415927f);
    vars->bob_phase = math_random_float_range(-3.1415927f, 3.1415927f);
    vars->sway_speed_x = math_random_float_range(-3.1415927f, 3.1415927f) * 0.0002908882452175021f;
    vars->sway_speed_y = math_random_float_range(-3.1415927f, 3.1415927f) * 0.0002908882452175021f;
    vars->sway_size = math_random_float_range(-3.1415927f, 3.1415927f) * 0.0002908882452175021f;
    vars->unk_190 = g_str_firefly_default;
    vars->scale = moby->pclass->scale;
    vars->aim_height = vars->info.aim_height;
    vars->glow_slot = -1;
    vars->glow_level = 0.0f;
    *(s32 *)&vars->spark_effect = 0;
    moby->flags = moby->flags | (func_001163B0() & -0x8000);
    vars->range = 0.0f;
    vars->reaction.area_path = vars->chase_path;
    vars->aim_target = vars->near_record;
    switch (vars->attack_kind) {
    case 0:
        moby->position[2] = vars->lowest_z - 1.7f;
        qcopy(vars->ground_point, moby->position);
        qzero_nc(&vars->movement);
        moby->flags &= ~MOBY_IS_TARGET;
        if (moby->next_seq != 1) anim_start_blended(moby, 1, 0, 3);
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        moby->position[2] = vars->lowest_z;
        moby->position[2] += vars->bob_height + 1.7f;
        qcopy(vars->ground_point, moby->position);
        qzero_nc(&vars->movement);
        moby->flags |= MOBY_IS_TARGET;
        if (moby->next_seq != 1) anim_start_blended(moby, 1, 0, 3);
        moby_set_state(moby, 6, 0);
        break;
    case 2:
        qcopy(&vars->movement, vars->reaction.velocity);
        FastVecAdd(moby->position, moby->position, &vars->movement);
        qcopy(vars->ground_point, moby->position);
        if (moby->next_seq != 5) anim_start_blended(moby, 5, 0, 3);
        moby->flags |= MOBY_IS_TARGET;
        moby_set_state(moby, 4, -1);
        break;
    }
}
