#include "common.h"
#include "pvars/flamethrower_robot.h"
#include "structs/moby.h"

/* Same aim routine as func_L02_003D26B0, with this enemy's group and tuning data.
 * Keep the list guard and block order to preserve the target-position copy. */

extern u16 *g_entity_group_lists[];
extern u8 *D_L02_001B359C_1[] __attribute__((sda));
extern int g_group_max_index __attribute__((sda));
extern float g_robot_aim_distance_limit __attribute__((sda));
extern float g_robot_aim_tolerance_degrees __attribute__((sda));
extern float g_robot_turn_angle_degrees __attribute__((sda));

extern void FastVecSub(float *, float *, float *);
extern int moby_get_busy_flag(u8 *);
extern float fast_arc_tan(float, float);
extern float FastDiffRots(float, float);
extern float fast_subtract_rotations(float, float);
extern void math_apply_axis_rotation_to_quat(float *, float *, char *, float);
extern void FastVecAdd(float *, float *, u8 *);
extern int moby_l01_turn_toward_target(char *, float *);
extern float vec_distance_xy(char *, void *);

/* Looks for a nearby target in front of the robot and turns it toward that target. Returns 1 if it found one, otherwise 0. */
int robot_turn_toward_target(Moby *self) {
    FlamethrowerRobotVars *state = self->pvars;
    float aim_point[4];
    u16 *list_entry;
    char *target;
    float saved_value;
    float turn_angle;
    char *axis;

    if ((*(int *)((u8 *)state + 0x2D0)) == -1)
        return 0;
    for (list_entry = g_entity_group_lists[(*(int *)((u8 *)state + 0x2D0))];
         ((*(int *)((u8 *)state + 0x2D0)) & 0xFF) != 0xFF && (*(int *)((u8 *)state + 0x2D0)) <= g_group_max_index && list_entry != 0 &&
         ((list_entry != 0 && (s16)list_entry[-1] >= 0) || list_entry == g_entity_group_lists[(*(int *)((u8 *)state + 0x2D0))]);
         list_entry++) {
        target = (char *)D_L02_001B359C_1[0] + ((*list_entry & 0x7FFF) << 8);
        if (target == 0)
            return 0;
        if (moby_get_busy_flag(target) == 0)
            continue;
        if (!(vec_distance_xy(((Moby *)self)->position, target + 0x10) < g_robot_aim_distance_limit))
            continue;
        if (!(FastDiffRots(self->rot[2], fast_arc_tan(*(float *)(target + 0x10) - self->position[0], *(float *)(target + 0x14) - self->position[1])) < g_robot_aim_tolerance_degrees * 0.017453294f))
            continue;
        if (list_entry == 0)
            return 0;

        FastVecSub(aim_point, (float *)self->position, (float *)(target + 0x10));
        axis = ((char *)self->rot_rows[2]);
        turn_angle = g_robot_turn_angle_degrees * 0.017453294f;
        math_apply_axis_rotation_to_quat(aim_point, aim_point, axis,
                      0.0f <= fast_subtract_rotations(self->rot[2], fast_arc_tan(*(float *)(target + 0x10) - self->position[0], *(float *)(target + 0x14) - self->position[1])) ? -turn_angle : turn_angle);
        FastVecAdd(aim_point, aim_point, target + 0x10);
        saved_value = state->move.arrive_distance;
        state->move.arrive_distance = 0.0001f;
        moby_l01_turn_toward_target(self, aim_point);
        state->move.arrive_distance = saved_value;
        return 1;
    }
    return 0;
}
