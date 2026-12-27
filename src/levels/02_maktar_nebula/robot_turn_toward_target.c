#include "common.h"
#include "units.h"
#include "pvars/flamethrower_robot.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/math.h"

/* Same aim routine as AimAtGroupEntityInConeL02, with this enemy's group and tuning data.
 * Keep the list guard and block order to preserve the target-position copy. */

extern u16 *g_moby_group_lists_l02[];
extern u8 *D_L02_001B359C_1[] __attribute__((sda));
extern int g_moby_group_count_l02 __attribute__((sda));
extern float g_robot_aim_distance_limit __attribute__((sda));
extern float g_robot_aim_tolerance_degrees __attribute__((sda));
extern float g_robot_turn_angle_degrees __attribute__((sda));


/* Looks for a nearby target in front of the robot and turns it toward that target. Returns 1 if it found one, otherwise 0. */
int robot_turn_toward_target(Moby *self) {
    FlamethrowerRobotVars *state = self->pvars;
    float aim_point[4];
    u16 *list_entry;
    Moby *target;
    float saved_value;
    float turn_angle;
    char *axis;

    if (state->group == -1)
        return 0;
    for (list_entry = g_moby_group_lists_l02[state->group];
         (state->group & 0xFF) != 0xFF && state->group <= g_moby_group_count_l02 && list_entry != 0 &&
         ((list_entry != 0 && (s16)list_entry[-1] >= 0) || list_entry == g_moby_group_lists_l02[state->group]);
         list_entry++) {
        target = (char *)D_L02_001B359C_1[0] + ((*list_entry & 0x7FFF) << 8);
        if (target == 0)
            return 0;
        if (moby_get_busy_flag(target) == 0)
            continue;
        if (!(vec_distance_xy(((Moby *)self)->position, target->position) < g_robot_aim_distance_limit))
            continue;
        if (!(FastDiffRots(self->rot[2], fast_arc_tan(target->position[0] - self->position[0], target->position[1] - self->position[1])) < g_robot_aim_tolerance_degrees * DEG(1)))
            continue;
        if (list_entry == 0)
            return 0;

        FastVecSub(aim_point, (float *)self->position, (float *)target->position);
        axis = ((char *)self->rot_rows[2]);
        turn_angle = g_robot_turn_angle_degrees * DEG(1);
        math_apply_axis_rotation_to_quat(aim_point, aim_point, axis,
                      0.0f <= fast_subtract_rotations(self->rot[2], fast_arc_tan(target->position[0] - self->position[0], target->position[1] - self->position[1])) ? -turn_angle : turn_angle);
        FastVecAdd(aim_point, aim_point, target->position);
        saved_value = state->move.arrive_distance;
        state->move.arrive_distance = 0.0001f;
        moby_turn_toward_target_l01(self, aim_point);
        state->move.arrive_distance = saved_value;
        return 1;
    }
    return 0;
}
