#include "common.h"
#include "structs/cuboid.h"
#include "units.h"
#include "pvars/hrugis_cloud_boss.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/moby.h"
#include "structs/space_mission.h"

extern Cuboid *g_spheres_l10 MACRO_ADDR;
extern SpaceMissionState g_space_mission_state_l10;
extern f32 g_child_curve_distance NOT_SDA;
extern s32 g_hover_turret_destroyed __attribute__((sda));

/* Creates a small flying object next to the nearest of four marked spots and sets up the
   curved path it will follow towards the player. */
void hrugis_launch_child_on_curve(Moby *moby) {
    f32 up[4] __attribute__((aligned(16)));
    f32 delta[4] __attribute__((aligned(16)));
    f32 scaled[4] __attribute__((aligned(16)));
    f32 closest[4] __attribute__((aligned(16)));
    f32 correction[4] __attribute__((aligned(16)));
    HrugisCloudBossVars *vars = moby->pvars;
    Cuboid *best;
    u8 *childpos;
    Cuboid *target;
    Cuboid *record;
    s32 *index;
    f32 distance, dist, scale;
    s32 i;
    *(VecQuad *)up = 0;
    up[2] = 1.0f;
    if (vars->childpos) return;
    record = space_spawn_enemy(0xF8D, 1);
    vars->childpos = record;
    distance = g_child_curve_distance;
    best = 0;
    for (index = (s32 *)vars->shots, i = 3; i >= 0; i--, index++) {
        record = &g_spheres_l10[*index];
        dist = fast_vec_dist(record->position, moby->position);
        if (dist < distance) {
            distance = dist;
            best = record;
        }
    }
    if (!best) return;
    target = &g_spheres_l10[g_space_mission_state_l10.arena_sphere];
    childpos = vars->childpos->position;
    qcopy(childpos, best->position);
    FastVecSub(delta, target->position, childpos);
    delta[3] = 0;
    vec_scale_to_length(vars->childpos->rot_rows[0], delta, 1.0f);
    FastVecCross(((void *)vars->childpos) + 0xD0, vars->childpos->rot_rows[0], up);
    *(s32 *)(((void *)vars->childpos) + 0xDC) = 0;
    vec_scale_to_length(((void *)vars->childpos) + 0xD0, ((void *)vars->childpos) + 0xD0, 1.0f);
    FastVecCross(((void *)vars->childpos) + 0xE0, ((void *)vars->childpos) + 0xD0, vars->childpos->rot_rows[0]);
    *(s32 *)(((void *)vars->childpos) + 0xEC) = 0;
    /* Retail keeps the saved position pointer live across these copies. */
    qcopy_nc(vars->segment_start, vars->childpos->position);
    qcopy_nc(vars->segment_end, moby->position);
    dist = fast_vec_dist(vars->segment_start, vars->segment_end);
    scale = math_ease_out_quad(dist * 0.00195313f) * 160.0f;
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
    vars->curve_angle = 0;
    vars->turn_speed = PER_SEC(DEG(40));
    g_hover_turret_destroyed = 1;
}
