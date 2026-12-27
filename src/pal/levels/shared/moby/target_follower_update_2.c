#include "common.h"
#include "structs/camera.h"
#include "pal_units.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/math.h"
/* target_l08_follower_update_pal, the PAL copy of target_l08_follower_update: the same C, where both
   `vars+0x18` steps become `g_follower_scale_step * 1.2f` and 0.00029088825f becomes 0.0003490659f. */
#include "pvars/target_follower.h"
#include "structs/moby.h"

extern float g_attached_effect_scale __attribute__((sda)), g_follower_scale_max __attribute__((sda)), g_follower_near_distance __attribute__((sda)), g_follower_target_range __attribute__((sda)), g_follower_initial_value __attribute__((sda));
extern float g_follower_base_height __attribute__((sda)), g_follower_delta_x __attribute__((sda)), g_follower_delta_y __attribute__((sda)), g_follower_delta_z __attribute__((sda));
extern float g_follower_scale_step __attribute__((sda)), g_follower_float_param_a __attribute__((sda)), g_follower_angle_degrees __attribute__((sda));
extern u8 g_follower_moby_flag __attribute__((sda));
extern float g_hud_l08_bar_threshold[] __attribute__((sda));
extern CameraSystem g_camera_l08;
extern void UpdateNearestTarget(void *, void *);

/* Interpolates an object between two points and turns it toward its target. */
void target_l08_follower_update_pal(Moby *moby)
{
    float base[4] __attribute__((aligned(16)));
    float endpoint[4] __attribute__((aligned(16)));
    float delta[4] __attribute__((aligned(16)));
    TargetFollowerVars *vars = moby->pvars;
    Moby *target;
    float distance;
    float limit, scale;
    int result;
    moby->scale = moby->pclass->scale *
        (g_attached_effect_scale + (g_follower_scale_max-g_attached_effect_scale)* vars->grow);
    moby->alpha = g_follower_moby_flag;
    target = vars->target;
    if (!target || target->state==0xFE || target->state==0xFD) {
        DeleteMoby(moby);
        return;
    }
    distance = vec_distance_xy((unsigned char *)target->position, vars);
    limit = g_follower_target_range;
    vars->follower_initial = g_follower_initial_value;
    result = fast_bsphere_check(vars,limit);
    qcopy(base, vars);
    base[2] += g_follower_base_height;
    delta[0] = g_follower_delta_x;
    delta[1] = g_follower_delta_y;
    delta[2] = g_follower_delta_z;
    matrix_mul_vec3(delta,delta,g_camera_l08.matrix[0]);
    FastVecAdd(endpoint,delta,g_camera_l08.pos);
    if (distance < g_follower_near_distance) UpdateNearestTarget(moby,vars);
    if (distance < g_follower_target_range && (result > 0 || distance < g_hud_l08_bar_threshold[0]))
        vars->grow += g_follower_scale_step * 1.2f;
    else vars->grow -= g_follower_scale_step * 1.2f;
    if (vars->grow>1.0f) vars->grow=1.0f;
    else if (vars->grow<0.0f) vars->grow=0.0f;
    FastVecSub(delta,base,endpoint);
    FastVecScale(delta,delta,vars->grow);
    FastVecAdd(moby->position,endpoint,delta);
    moby->rot[2] = fast_arc_tan(vars->goal_x-moby->position[0],vars->goal_y-moby->position[1]);
    distance = vec_distance_xy(moby->position,vars);
    distance = fast_arc_tan(distance,vars->goal_z-moby->position[2]);
    scale = g_follower_angle_degrees*PAL_SPEED(DEG_PER_SEC(1));
    moby->rot[1] = -distance;
    moby->rot[0] = FastAddRotations(moby->rot[0],scale);
}
