#include "common.h"
#include "units.h"
#include "game/math.h"
#include "game/moby.h"
#include "vector_math.h"

#include "structs/vector.h"
#include "structs/moby.h"
#include "pvars/joba_turret_enemy.h"
typedef struct {
    u8 reserved00[0x10];
    float position[4];
} EntityPositionPrefix;
extern u16 *g_moby_group_lists_l11[];
extern Moby *g_moby_pool_start_l11[] __attribute__((sda));
extern s32 g_moby_group_count_l11 __attribute__((sda));
extern float g_enemy_aim_range_c __attribute__((sda));
extern float g_enemy_aim_cone_deg_c __attribute__((sda));
extern float g_enemy_aim_turn_deg_c __attribute__((sda));
extern int moby_l01_turn_toward_target_pal(void *, void *);

/* Same as AimAtGroupEntityInCone_pal, with the third set of range and cone limits. */
s32 enemy_aim_at_group_entity_in_cone_c_pal(Moby *obj)
{
    JobaTurretEnemyVars *state = obj->pvars;
    float copy[4];
    float vec[4];
    u16 *p;
    Moby *e;
    float saved;
    float a;
    float b;

    *(VecQuad *)vec = 0;
    vec[0] = obj->position[0];
    vec[1] = obj->position[1];
    vec[2] = obj->position[2];
    vec[3] = 2.0f;
    vec_copy(copy, vec);
    if (fast_bsphere_check(copy, 128.0f) <= 0)
        return 0;
    if (state->group == -1)
        return 0;
    for (p = g_moby_group_lists_l11[state->group];
         (state->group & 0xFF) != 0xFF && state->group <= g_moby_group_count_l11 && p != 0 &&
         ((p != 0 && (s16)p[-1] >= 0) || p == g_moby_group_lists_l11[state->group]);
         p++) {
        e = (EntityPositionPrefix *)&g_moby_pool_start_l11[0][*p & 0x7FFF];
        if (e == 0)
            return 0;
        if (!moby_get_busy_flag(e))
            continue;
        if (!(vec_distance_xy(obj->position, e->position) < g_enemy_aim_range_c))
            continue;
        a = fast_arc_tan(e->position[0] - obj->position[0], e->position[1] - obj->position[1]);
        if (!(FastDiffRots(obj->rot[2], a) < g_enemy_aim_cone_deg_c * DEG(1)))
            continue;
        if (p == 0)
            return 0;
        FastVecSub(vec, obj->position, e->position);
        b = g_enemy_aim_turn_deg_c * DEG(1);
        a = fast_arc_tan(e->position[0] - obj->position[0], e->position[1] - obj->position[1]);
        math_apply_axis_rotation_to_quat(vec, vec, ((unsigned char *)obj->rot_rows[2]),
                      fast_subtract_rotations(obj->rot[2], a) >= 0.0f ? -b : b);
        FastVecAdd(vec, vec, e->position);
        saved = state->move.arrive_distance;
        state->move.arrive_distance = 0.0001f;
        moby_l01_turn_toward_target_pal(obj, vec);
        state->move.arrive_distance = saved;
        return 1;
    }
    return 0;
}
