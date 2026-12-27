#include "common.h"
#include "units.h"
#include "game/math.h"
#include "game/moby.h"
#include "vector_math.h"

#include "pvars/combat_actor.h"
#include "structs/moby.h"
extern u16 *g_moby_group_lists_l02[];
extern u8 *D_L02_001B359C_1[] __attribute__((sda));
extern int g_moby_group_count_l02 __attribute__((sda));
extern float g_moby_turn_max_distance __attribute__((sda));
extern float g_moby_turn_max_angle_deg __attribute__((sda));
extern float g_moby_turn_angle_deg __attribute__((sda));
extern int moby_turn_toward_target_l01_pal(char *, float *);

/* Looks through the actor's group for a nearby enemy in front of it and, if one is found, turns away from it slightly (PAL). Returns 1 when it turned, else 0. */
int moby_turn_toward_nearby_enemy_pal(Moby *moby) {
    CombatActorVars *vars = moby->pvars;
    float aim_target[4];
    u16 *group_entry;
    Moby *target_moby;
    float saved_turn_rate;
    float turn_angle;
    char *up_axis;

    if (vars->group == -1)
        return 0;
    for (group_entry = g_moby_group_lists_l02[vars->group];
         (vars->group & 0xFF) != 0xFF && vars->group <= g_moby_group_count_l02 && group_entry != 0 &&
         ((group_entry != 0 && (s16)group_entry[-1] >= 0) || group_entry == g_moby_group_lists_l02[vars->group]);
         group_entry++) {
        target_moby = (char *)D_L02_001B359C_1[0] + ((*group_entry & 0x7FFF) << 8);
        if (target_moby == 0)
            return 0;
        if (moby_get_busy_flag(target_moby) == 0)
            continue;
        if (!(vec_distance_xy(((Moby *)moby)->position, target_moby->position) < g_moby_turn_max_distance))
            continue;
        if (!(FastDiffRots(moby->rot[2], fast_arc_tan(target_moby->position[0] - moby->position[0], target_moby->position[1] - moby->position[1])) < g_moby_turn_max_angle_deg * DEG(1)))
            continue;
        if (group_entry == 0)
            return 0;

        FastVecSub(aim_target, (float *)moby->position, (float *)target_moby->position);
        up_axis = ((char *)moby->rot_rows[2]);
        turn_angle = g_moby_turn_angle_deg * DEG(1);
        math_apply_axis_rotation_to_quat(aim_target, aim_target, up_axis,
                      0.0f <= fast_subtract_rotations(moby->rot[2], fast_arc_tan(target_moby->position[0] - moby->position[0], target_moby->position[1] - moby->position[1])) ? -turn_angle : turn_angle);
        FastVecAdd(aim_target, aim_target, target_moby->position);
        saved_turn_rate = vars->move.arrive_distance;
        vars->move.arrive_distance = 0.0001f;
        moby_turn_toward_target_l01_pal(moby, aim_target);
        vars->move.arrive_distance = saved_turn_rate;
        return 1;
    }
    return 0;
}
