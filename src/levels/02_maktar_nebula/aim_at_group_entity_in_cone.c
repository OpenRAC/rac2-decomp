#include "common.h"
#include "pvars/armed_enemy.h"
#include "structs/moby.h"

/* func_L02_003D26B0, split out of L02_003D26B0.c: its unit needs -frac2-keep-block-order. The
 * list-pointer guard in front of the aim code is deleted by the compiler's null-pointer-check
 * pass (p was just dereferenced); without the block merge it leaves retail's CSE block boundary
 * there, which keeps the second saved copy of the target position (daddu of e + 0x10). The same
 * body, with a visibility test in front, is func_L11_00449C70. */

extern u16 *g_entity_group_lists[];
extern u8 *D_L02_001B359C_1[] __attribute__((sda));
extern int g_group_max_index __attribute__((sda));
extern float g_enemy_aim_range __attribute__((sda));
extern float g_enemy_l02_aim_cone_degrees __attribute__((sda));
extern float g_enemy_turn_angle_degrees __attribute__((sda));

extern void FastVecSub(float *, float *, float *);
extern int moby_get_busy_flag(u8 *);
extern float fast_arc_tan(float, float);
extern float FastDiffRots(float, float);
extern float fast_subtract_rotations(float, float);
extern void math_apply_axis_rotation_to_quat(float *, float *, char *, float);
extern void FastVecAdd(float *, float *, u8 *);
extern int moby_l01_turn_toward_target(char *, float *);
extern float vec_distance_xy(char *, void *);

/* Looks for a group member in front of the enemy and turns the enemy toward it. Returns 1 if one was found. */
int AimAtGroupEntityInConeL02(Moby *self) {
    ArmedEnemyVars *state = self->pvars;
    float aim_point[4];
    u16 *id_ptr;
    char *entity;
    float saved_step;
    float turn_angle;
    char *up_axis;

    if ((*(int *)((u8 *)state + 0x2EC)) == -1)
        return 0;
    for (id_ptr = g_entity_group_lists[(*(int *)((u8 *)state + 0x2EC))];
         ((*(int *)((u8 *)state + 0x2EC)) & 0xFF) != 0xFF && (*(int *)((u8 *)state + 0x2EC)) <= g_group_max_index && id_ptr != 0 &&
         ((id_ptr != 0 && (s16)id_ptr[-1] >= 0) || id_ptr == g_entity_group_lists[(*(int *)((u8 *)state + 0x2EC))]);
         id_ptr++) {
        entity = (char *)D_L02_001B359C_1[0] + ((*id_ptr & 0x7FFF) << 8);
        if (entity == 0)
            return 0;
        if (moby_get_busy_flag(entity) == 0)
            continue;
        if (!(vec_distance_xy(((Moby *)self)->position, entity + 0x10) < g_enemy_aim_range))
            continue;
        if (!(FastDiffRots(self->rot[2], fast_arc_tan(*(float *)(entity + 0x10) - self->position[0], *(float *)(entity + 0x14) - self->position[1])) < g_enemy_l02_aim_cone_degrees * 0.017453294f))
            continue;
        if (id_ptr == 0)
            return 0;

        FastVecSub(aim_point, (float *)self->position, (float *)(entity + 0x10));
        up_axis = ((char *)self->rot_rows[2]);
        turn_angle = g_enemy_turn_angle_degrees * 0.017453294f;
        math_apply_axis_rotation_to_quat(aim_point, aim_point, up_axis,
                      0.0f <= fast_subtract_rotations(self->rot[2], fast_arc_tan(*(float *)(entity + 0x10) - self->position[0], *(float *)(entity + 0x14) - self->position[1])) ? -turn_angle : turn_angle);
        FastVecAdd(aim_point, aim_point, entity + 0x10);
        saved_step = state->move.arrive_distance;
        state->move.arrive_distance = 0.0001f;
        moby_l01_turn_toward_target(self, aim_point);
        state->move.arrive_distance = saved_step;
        return 1;
    }
    return 0;
}
