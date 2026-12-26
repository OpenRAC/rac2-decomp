#include "names.h"
/* func_PAL_L08_0043B2AC, the PAL copy of func_L08_004356B8: the same C, where both
   `vars+0x18` steps become `D_L08_001B1F90 * 1.2f` and 0.00029088825f becomes 0.0003490659f. */
#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct TargetFollowerVars {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ f32 follower_initial;
    /* 0x10 */ void *target;
    /* 0x14 */ u8 pad_14[0x4];
    /* 0x18 */ f32 unk_18;
} TargetFollowerVars;

extern float g_attached_effect_scale __attribute__((sda)), g_follower_scale_max __attribute__((sda)), g_follower_near_distance __attribute__((sda)), g_follower_target_range __attribute__((sda)), g_follower_initial_value __attribute__((sda));
extern float g_follower_base_height __attribute__((sda)), g_follower_delta_x __attribute__((sda)), g_follower_delta_y __attribute__((sda)), g_follower_delta_z __attribute__((sda));
extern float g_follower_scale_step __attribute__((sda)), g_follower_float_param_a __attribute__((sda)), g_follower_angle_degrees __attribute__((sda));
extern u8 g_follower_moby_flag __attribute__((sda));
extern float g_hud_l08_bar_threshold[] __attribute__((sda));
extern float g_hero_l08_matrix[];
extern void DeleteMoby(void *);
extern float vec_distance_xy(void *, void *);
extern int fast_bsphere_check(void *, float);
extern void matrix_mul_vec3(void *, void *, void *);
extern void FastVecAdd(void *, void *, void *);
extern void UpdateNearestTarget(void *, void *);
extern void FastVecSub(void *, void *, void *);
extern void FastVecScale(void *, void *, float);
extern float fast_arc_tan(float, float);
extern float FastAddRotations(float, float);

/* Interpolates an object between two points and turns it toward its target. */
void target_l08_follower_update_pal(Moby *moby)
{
    float base[4] __attribute__((aligned(16)));
    float endpoint[4] __attribute__((aligned(16)));
    float delta[4] __attribute__((aligned(16)));
    TargetFollowerVars *vars = moby->pvars;
    u8 *target;
    float distance;
    float limit, scale;
    int result;
    moby->scale = moby->pclass->scale *
        (g_attached_effect_scale + (g_follower_scale_max-g_attached_effect_scale)* vars->unk_18);
    moby->alpha = g_follower_moby_flag;
    target = vars->target;
    if (!target || target[0x20]==0xFE || target[0x20]==0xFD) {
        DeleteMoby(moby);
        return;
    }
    distance = vec_distance_xy(target+0x10, vars);
    limit = g_follower_target_range;
    vars->follower_initial = g_follower_initial_value;
    result = fast_bsphere_check(vars,limit);
    qcopy(base, vars);
    base[2] += g_follower_base_height;
    delta[0] = g_follower_delta_x;
    delta[1] = g_follower_delta_y;
    delta[2] = g_follower_delta_z;
    matrix_mul_vec3(delta,delta,g_hero_l08_matrix);
    FastVecAdd(endpoint,delta,g_hero_l08_matrix-140);
    if (distance < g_follower_near_distance) UpdateNearestTarget(moby,vars);
    if (distance < g_follower_target_range && (result > 0 || distance < g_hud_l08_bar_threshold[0]))
        vars->unk_18 += g_follower_scale_step * 1.2f;
    else vars->unk_18 -= g_follower_scale_step * 1.2f;
    if (vars->unk_18>1.0f) vars->unk_18=1.0f;
    else if (vars->unk_18<0.0f) vars->unk_18=0.0f;
    FastVecSub(delta,base,endpoint);
    FastVecScale(delta,delta,vars->unk_18);
    FastVecAdd(moby->position,endpoint,delta);
    moby->rot[2] = fast_arc_tan(*(float *)vars-moby->position[0],vars->unk_04-moby->position[1]);
    distance = vec_distance_xy(moby->position,vars);
    distance = fast_arc_tan(distance,vars->unk_08-moby->position[2]);
    scale = g_follower_angle_degrees*0.0003490659f;
    moby->rot[1] = -distance;
    moby->rot[0] = FastAddRotations(moby->rot[0],scale);
}
