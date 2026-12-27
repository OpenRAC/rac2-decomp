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
extern int moby_turn_toward_target_l01_pal(void *, void *);

/* Same as AimAtGroupEntityInCone_pal, with the third set of range and cone limits. */
s32 enemy_aim_at_group_entity_in_cone_c_pal(Moby *obj)
{
    JobaTurretEnemyVars *state = obj->pvars;
    float pos_copy[4];
    float aim_point[4];
    u16 *id_ptr;
    Moby *entity;
    float saved_value;
    float angle_to_entity;
    float turn_angle;

    *(VecQuad *)aim_point = 0;
    aim_point[0] = obj->position[0];
    aim_point[1] = obj->position[1];
    aim_point[2] = obj->position[2];
    aim_point[3] = 2.0f;
    vec_copy(pos_copy, aim_point);
    if (fast_bsphere_check(pos_copy, 128.0f) <= 0)
        return 0;
    if (state->group == -1)
        return 0;
    for (id_ptr = g_moby_group_lists_l11[state->group];
         (state->group & 0xFF) != 0xFF && state->group <= g_moby_group_count_l11 && id_ptr != 0 &&
         ((id_ptr != 0 && (s16)id_ptr[-1] >= 0) || id_ptr == g_moby_group_lists_l11[state->group]);
         id_ptr++) {
        entity = (EntityPositionPrefix *)&g_moby_pool_start_l11[0][*id_ptr & 0x7FFF];
        if (entity == 0)
            return 0;
        if (!moby_get_busy_flag(entity))
            continue;
        if (!(vec_distance_xy(obj->position, entity->position) < g_enemy_aim_range_c))
            continue;
        angle_to_entity = fast_arc_tan(entity->position[0] - obj->position[0], entity->position[1] - obj->position[1]);
        if (!(FastDiffRots(obj->rot[2], angle_to_entity) < g_enemy_aim_cone_deg_c * DEG(1)))
            continue;
        if (id_ptr == 0)
            return 0;
        FastVecSub(aim_point, obj->position, entity->position);
        turn_angle = g_enemy_aim_turn_deg_c * DEG(1);
        angle_to_entity = fast_arc_tan(entity->position[0] - obj->position[0], entity->position[1] - obj->position[1]);
        math_apply_axis_rotation_to_quat(aim_point, aim_point, ((unsigned char *)obj->rot_rows[2]),
                      fast_subtract_rotations(obj->rot[2], angle_to_entity) >= 0.0f ? -turn_angle : turn_angle);
        FastVecAdd(aim_point, aim_point, entity->position);
        saved_value = state->move.arrive_distance;
        state->move.arrive_distance = 0.0001f;
        moby_turn_toward_target_l01_pal(obj, aim_point);
        state->move.arrive_distance = saved_value;
        return 1;
    }
    return 0;
}
