#include "common.h"
#include "units.h"
#include "pvars/armed_enemy.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/math.h"

/* AimAtGroupEntityInConeL02, split out of chainblade_update_effects_timers.c: its unit needs -frac2-keep-block-order. The
 * list-pointer guard in front of the aim code is deleted by the compiler's null-pointer-check
 * pass (p was just dereferenced); without the block merge it leaves retail's CSE block boundary
 * there, which keeps the second saved copy of the target position (daddu of e + 0x10). The same
 * body, with a visibility test in front, is AimAtGroupEntityInCone. */

extern u16 *g_moby_group_lists_l02[];
extern u8 *D_L02_001B359C_1[] __attribute__((sda));
extern int g_moby_group_count_l02 __attribute__((sda));
extern float g_enemy_aim_range __attribute__((sda));
extern float g_enemy_aim_cone_degrees_l02 __attribute__((sda));
extern float g_enemy_turn_angle_degrees __attribute__((sda));


/* Looks for a group member in front of the enemy and turns the enemy toward it. Returns 1 if one was found. */
int AimAtGroupEntityInConeL02(Moby *self) {
    ArmedEnemyVars *state = self->pvars;
    float aim_point[4];
    u16 *id_ptr;
    Moby *entity;
    float saved_step;
    float turn_angle;
    char *up_axis;

    if (state->group == -1)
        return 0;
    for (id_ptr = g_moby_group_lists_l02[state->group];
         (state->group & 0xFF) != 0xFF && state->group <= g_moby_group_count_l02 && id_ptr != 0 &&
         ((id_ptr != 0 && (s16)id_ptr[-1] >= 0) || id_ptr == g_moby_group_lists_l02[state->group]);
         id_ptr++) {
        entity = (char *)D_L02_001B359C_1[0] + ((*id_ptr & 0x7FFF) << 8);
        if (entity == 0)
            return 0;
        if (moby_get_busy_flag(entity) == 0)
            continue;
        if (!(vec_distance_xy(((Moby *)self)->position, entity->position) < g_enemy_aim_range))
            continue;
        if (!(FastDiffRots(self->rot[2], fast_arc_tan(entity->position[0] - self->position[0], entity->position[1] - self->position[1])) < g_enemy_aim_cone_degrees_l02 * DEG(1)))
            continue;
        if (id_ptr == 0)
            return 0;

        FastVecSub(aim_point, (float *)self->position, (float *)entity->position);
        up_axis = ((char *)self->rot_rows[2]);
        turn_angle = g_enemy_turn_angle_degrees * DEG(1);
        math_apply_axis_rotation_to_quat(aim_point, aim_point, up_axis,
                      0.0f <= fast_subtract_rotations(self->rot[2], fast_arc_tan(entity->position[0] - self->position[0], entity->position[1] - self->position[1])) ? -turn_angle : turn_angle);
        FastVecAdd(aim_point, aim_point, entity->position);
        saved_step = state->move.arrive_distance;
        state->move.arrive_distance = 0.0001f;
        moby_turn_toward_target_l01(self, aim_point);
        state->move.arrive_distance = saved_step;
        return 1;
    }
    return 0;
}
