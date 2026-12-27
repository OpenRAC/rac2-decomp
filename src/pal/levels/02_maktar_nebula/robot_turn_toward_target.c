#include "common.h"
#include "units.h"
#include "game/math.h"
#include "game/moby.h"
#include "vector_math.h"

#include "pvars/flamethrower_robot.h"
#include "structs/moby.h"
extern u16 *g_moby_group_lists_l02[];
extern u8 *D_L02_001B359C_1[] __attribute__((sda));
extern int g_moby_group_count_l02 __attribute__((sda));
extern float g_robot_aim_distance_limit __attribute__((sda));
extern float g_robot_aim_tolerance_degrees __attribute__((sda));
extern float g_robot_turn_angle_degrees __attribute__((sda));
extern int moby_l01_turn_toward_target_pal(char *, float *);

/* Looks through the robot's entity group for one in front of it and close enough; if found,
   turns the robot a little away from it and returns 1, otherwise returns 0 (PAL: 50 Hz timings). */
int robot_turn_toward_target_pal(Moby *self) {
    FlamethrowerRobotVars *state = self->pvars;
    float aim_point[4];
    u16 *id_ptr;
    Moby *e;
    float saved_turn_rate;
    float turn_angle;
    char *axis;

    if (state->group == -1)
        return 0;
    for (id_ptr = g_moby_group_lists_l02[state->group];
         (state->group & 0xFF) != 0xFF && state->group <= g_moby_group_count_l02 && id_ptr != 0 &&
         ((id_ptr != 0 && (s16)id_ptr[-1] >= 0) || id_ptr == g_moby_group_lists_l02[state->group]);
         id_ptr++) {
        e = (char *)D_L02_001B359C_1[0] + ((*id_ptr & 0x7FFF) << 8);
        if (e == 0)
            return 0;
        if (moby_get_busy_flag(e) == 0)
            continue;
        if (!(vec_distance_xy(((Moby *)self)->position, e->position) < g_robot_aim_distance_limit))
            continue;
        if (!(FastDiffRots(self->rot[2], fast_arc_tan(e->position[0] - self->position[0], e->position[1] - self->position[1])) < g_robot_aim_tolerance_degrees * DEG(1)))
            continue;
        if (id_ptr == 0)
            return 0;

        FastVecSub(aim_point, (float *)self->position, (float *)e->position);
        axis = ((char *)self->rot_rows[2]);
        turn_angle = g_robot_turn_angle_degrees * DEG(1);
        math_apply_axis_rotation_to_quat(aim_point, aim_point, axis,
                      0.0f <= fast_subtract_rotations(self->rot[2], fast_arc_tan(e->position[0] - self->position[0], e->position[1] - self->position[1])) ? -turn_angle : turn_angle);
        FastVecAdd(aim_point, aim_point, e->position);
        saved_turn_rate = state->move.arrive_distance;
        state->move.arrive_distance = 0.0001f;
        moby_l01_turn_toward_target_pal(self, aim_point);
        state->move.arrive_distance = saved_turn_rate;
        return 1;
    }
    return 0;
}
