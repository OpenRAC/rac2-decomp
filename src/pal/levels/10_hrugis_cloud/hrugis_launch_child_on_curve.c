#include "common.h"
#include "structs/cuboid.h"
#include "game/math.h"
#include "vector_math.h"

#include "pvars/hrugis_cloud_boss.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "globals/mission_state.h"

extern u8 *SpawnFreeLevelObjectById_pal(s32, s32);
extern Cuboid *g_spheres_l10 MACRO_ADDR;
extern MissionState g_level_challenge_state_l10;
extern f32 g_child_curve_distance NOT_SDA;
extern s32 g_boss_flag_a __attribute__((sda));

/* Spawns a child on the curve point nearest the boss and sets up the curve points it will follow (PAL copy of hrugis_launch_child_on_curve). */
void hrugis_launch_child_on_curve_pal(Moby *obj) {
    f32 up[4] __attribute__((aligned(16)));
    f32 delta[4] __attribute__((aligned(16)));
    f32 scaled[4] __attribute__((aligned(16)));
    f32 closest[4] __attribute__((aligned(16)));
    f32 correction[4] __attribute__((aligned(16)));
    HrugisCloudBossVars *vars = obj->pvars;
    Cuboid *best;
    u8 *child_pos;
    Cuboid *target;
    Cuboid *p;
    s32 *index;
    f32 distance, d, scale;
    s32 i;
    *(VecQuad *)up = 0;
    up[2] = 1.0f;
    if (vars->childpos) return;
    p = SpawnFreeLevelObjectById_pal(0xF8D, 1);
    vars->childpos = p;
    distance = g_child_curve_distance;
    best = 0;
    for (index = (s32 *)vars->shots, i = 3; i >= 0; i--, index++) {
        p = &g_spheres_l10[*index];
        d = fast_vec_dist(p->position, obj->position);
        if (d < distance) {
            distance = d;
            best = p;
        }
    }
    if (!best) return;
    target = &g_spheres_l10[g_level_challenge_state_l10.idx];
    child_pos = (vars->childpos) + 0x10;
    qcopy(child_pos, best->position);
    FastVecSub(delta, target->position, child_pos);
    delta[3] = 0;
    vec_scale_to_length((vars->childpos) + 0xC0, delta, 1.0f);
    FastVecCross((vars->childpos) + 0xD0, (vars->childpos) + 0xC0, up);
    *(s32 *)((vars->childpos) + 0xDC) = 0;
    vec_scale_to_length((vars->childpos) + 0xD0, (vars->childpos) + 0xD0, 1.0f);
    FastVecCross((vars->childpos) + 0xE0, (vars->childpos) + 0xD0, (vars->childpos) + 0xC0);
    *(s32 *)((vars->childpos) + 0xEC) = 0;
    /* Retail keeps the saved position pointer live across these copies. */
    qcopy_nc(vars->segment_start, (vars->childpos) + 0x10);
    qcopy_nc(vars->segment_end, obj->position);
    d = fast_vec_dist(vars->segment_start, vars->segment_end);
    scale = math_ease_out_quad(d * 0.00195313f) * 160.0f;
    vec_scale_to_length(scaled, delta, scale);
    FastVecAdd(vars->previous, scaled, vars->segment_start);
    math_closest_point_on_segment(closest, vars->segment_start, vars->segment_end, vars->previous);
    FastVecSub(correction, vars->previous, closest);
    FastVecScale(correction, correction, -1.0f);
    FastVecAdd(vars->previous, closest, correction);
    FastVecSub(delta, target->position, vars->segment_end);
    vec_scale_to_length(scaled, delta, scale);
    FastVecAdd(vars->point, scaled, vars->segment_end);
    math_closest_point_on_segment(closest, vars->segment_start, vars->segment_end, vars->point);
    FastVecSub(correction, vars->point, closest);
    FastVecScale(correction, correction, -1.0f);
    FastVecAdd(vars->point, closest, correction);
    FastVecSub(delta, vars->segment_start, vars->segment_end);
    vec_scale_to_length(scaled, delta, 8.0f);
    FastVecAdd(vars->segment_end, scaled, vars->segment_end);
    vars->unk_2D4 = 0;
    vars->turn_speed = 0.013962637f;
    g_boss_flag_a = 1;
}
