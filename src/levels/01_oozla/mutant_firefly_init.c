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

    if (!g_oozla_intro_stage) *(s32 *)vars->unk_250 = 0;
    qcopy(vars->unk_1D0, moby->position);
    moby_update_floor_and_ceiling_heights(moby);
    radius_value = 0.0f;
    vars->info.look_range = FloatToInt(10.0f);
    vars->info.look_height = FloatToInt(4.0f);
    vars->unk_200 = moby->update_dist;
    if (vars->unk_294 != -1) {
        record = g_firefly_radius_record;
        record += vars->unk_294;
        radius_value = record->radius;
    }
    if (radius_value > 0.0f) moby->update_dist = FloatToInt(radius_value + 2.0f);
    vars->unk_200 = vars->unk_201 = moby->update_dist;
    if (vars->unk_298 != -1) {
        record = g_firefly_radius_record;
        record += vars->unk_298;
        radius_value = record->radius;
    }
    if (radius_value > 0.0f) vars->unk_200 = FloatToInt(radius_value + 2.0f);
    if (vars->shape_index != -1) path_l01_compute_segment_lengths(g_path_l01_table[vars->shape_index]);
    if (vars->unk_214 != -1) path_l01_compute_segment_lengths(g_path_l01_table[vars->unk_214]);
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
    vars->unk_220 = 0;
    vars->info.weight = 0;
    vars->info.aim_height = 0.0f;
    qcopy(vars->unk_1E0, moby->position);
    vars->radius = 0.0f;
    vars->unk_24C = math_random_float_range(0.0f, 1.0f);
    vars->unk_26C = math_random_float_range(-3.1415927f, 3.1415927f);
    vars->unk_270 = math_random_float_range(-3.1415927f, 3.1415927f);
    vars->unk_274 = math_random_float_range(-3.1415927f, 3.1415927f);
    vars->unk_260 = math_random_float_range(-3.1415927f, 3.1415927f) * 0.0002908882452175021f;
    vars->unk_264 = math_random_float_range(-3.1415927f, 3.1415927f) * 0.0002908882452175021f;
    vars->unk_268 = math_random_float_range(-3.1415927f, 3.1415927f) * 0.0002908882452175021f;
    vars->unk_190 = g_str_firefly_default;
    vars->unk_1C0 = moby->pclass->scale;
    vars->unk_1B0 = vars->info.aim_height;
    vars->unk_202 = -1;
    vars->unk_204 = 0.0f;
    *(s32 *)&vars->unk_290 = 0;
    moby->flags = moby->flags | (func_001163B0() & -0x8000);
    vars->range = 0.0f;
    vars->reaction.area_path = vars->unk_214;
    vars->unk_29C = vars->unk_294;
    switch (vars->unk_208) {
    case 0:
        moby->position[2] = vars->unk_224 - 1.7f;
        qcopy(vars->unk_1D0, moby->position);
        qzero_nc(&vars->movement);
        moby->flags &= ~MOBY_IS_TARGET;
        if (moby->next_seq != 1) anim_start_blended(moby, 1, 0, 3);
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        moby->position[2] = vars->unk_224;
        moby->position[2] += vars->unk_24C + 1.7f;
        qcopy(vars->unk_1D0, moby->position);
        qzero_nc(&vars->movement);
        moby->flags |= MOBY_IS_TARGET;
        if (moby->next_seq != 1) anim_start_blended(moby, 1, 0, 3);
        moby_set_state(moby, 6, 0);
        break;
    case 2:
        qcopy(&vars->movement, vars->reaction.velocity);
        FastVecAdd(moby->position, moby->position, &vars->movement);
        qcopy(vars->unk_1D0, moby->position);
        if (moby->next_seq != 5) anim_start_blended(moby, 5, 0, 3);
        moby->flags |= MOBY_IS_TARGET;
        moby_set_state(moby, 4, -1);
        break;
    }
}
