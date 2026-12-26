#include "include_asm.h"

#include "common.h"
#include "pvars/flamethrower_robot.h"
#include "structs/moby.h"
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
extern int moby_l01_turn_toward_target_pal(char *, float *);
extern float vec_distance_xy(char *, void *);

/* Looks through the robot's entity group for one in front of it and close enough; if found,
   turns the robot a little away from it and returns 1, otherwise returns 0 (PAL: 50 Hz timings). */
int robot_turn_toward_target_pal(Moby *self) {
    FlamethrowerRobotVars *state = self->pvars;
    float aim_point[4];
    u16 *id_ptr;
    char *e;
    float saved_turn_rate;
    float turn_angle;
    char *axis;

    if ((*(int *)((u8 *)state + 0x2D0)) == -1)
        return 0;
    for (id_ptr = g_entity_group_lists[(*(int *)((u8 *)state + 0x2D0))];
         ((*(int *)((u8 *)state + 0x2D0)) & 0xFF) != 0xFF && (*(int *)((u8 *)state + 0x2D0)) <= g_group_max_index && id_ptr != 0 &&
         ((id_ptr != 0 && (s16)id_ptr[-1] >= 0) || id_ptr == g_entity_group_lists[(*(int *)((u8 *)state + 0x2D0))]);
         id_ptr++) {
        e = (char *)D_L02_001B359C_1[0] + ((*id_ptr & 0x7FFF) << 8);
        if (e == 0)
            return 0;
        if (moby_get_busy_flag(e) == 0)
            continue;
        if (!(vec_distance_xy(((Moby *)self)->position, e + 0x10) < g_robot_aim_distance_limit))
            continue;
        if (!(FastDiffRots(self->rot[2], fast_arc_tan(*(float *)(e + 0x10) - self->position[0], *(float *)(e + 0x14) - self->position[1])) < g_robot_aim_tolerance_degrees * 0.017453294f))
            continue;
        if (id_ptr == 0)
            return 0;

        FastVecSub(aim_point, (float *)self->position, (float *)(e + 0x10));
        axis = ((char *)self->rot_rows[2]);
        turn_angle = g_robot_turn_angle_degrees * 0.017453294f;
        math_apply_axis_rotation_to_quat(aim_point, aim_point, axis,
                      0.0f <= fast_subtract_rotations(self->rot[2], fast_arc_tan(*(float *)(e + 0x10) - self->position[0], *(float *)(e + 0x14) - self->position[1])) ? -turn_angle : turn_angle);
        FastVecAdd(aim_point, aim_point, e + 0x10);
        saved_turn_rate = state->move.arrive_distance;
        state->move.arrive_distance = 0.0001f;
        moby_l01_turn_toward_target_pal(self, aim_point);
        state->move.arrive_distance = saved_turn_rate;
        return 1;
    }
    return 0;
}
