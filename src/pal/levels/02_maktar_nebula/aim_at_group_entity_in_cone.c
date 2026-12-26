#include "include_asm.h"

#include "common.h"
#include "pvars/armed_enemy.h"
#include "structs/moby.h"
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
extern int moby_l01_turn_toward_target_pal(char *, float *);
extern float vec_distance_xy(char *, void *);

/* Looks for a group member in front of the enemy and turns the enemy toward it. Returns 1 if one was found. */
int AimAtGroupEntityInConeL02_pal(Moby *self) {
    ArmedEnemyVars *state = self->pvars;
    float buf[4];
    u16 *entry;
    char *e;
    float saved;
    float turn_radians;
    char *axis;

    if ((*(int *)((u8 *)state + 0x2EC)) == -1)
        return 0;
    for (entry = g_entity_group_lists[(*(int *)((u8 *)state + 0x2EC))];
         ((*(int *)((u8 *)state + 0x2EC)) & 0xFF) != 0xFF && (*(int *)((u8 *)state + 0x2EC)) <= g_group_max_index && entry != 0 &&
         ((entry != 0 && (s16)entry[-1] >= 0) || entry == g_entity_group_lists[(*(int *)((u8 *)state + 0x2EC))]);
         entry++) {
        e = (char *)D_L02_001B359C_1[0] + ((*entry & 0x7FFF) << 8);
        if (e == 0)
            return 0;
        if (moby_get_busy_flag(e) == 0)
            continue;
        if (!(vec_distance_xy(((Moby *)self)->position, e + 0x10) < g_enemy_aim_range))
            continue;
        if (!(FastDiffRots(self->rot[2], fast_arc_tan(*(float *)(e + 0x10) - self->position[0], *(float *)(e + 0x14) - self->position[1])) < g_enemy_l02_aim_cone_degrees * 0.017453294f))
            continue;
        if (entry == 0)
            return 0;

        FastVecSub(buf, (float *)self->position, (float *)(e + 0x10));
        axis = ((char *)self->rot_rows[2]);
        turn_radians = g_enemy_turn_angle_degrees * 0.017453294f;
        math_apply_axis_rotation_to_quat(buf, buf, axis,
                      0.0f <= fast_subtract_rotations(self->rot[2], fast_arc_tan(*(float *)(e + 0x10) - self->position[0], *(float *)(e + 0x14) - self->position[1])) ? -turn_radians : turn_radians);
        FastVecAdd(buf, buf, e + 0x10);
        saved = state->move.arrive_distance;
        state->move.arrive_distance = 0.0001f;
        moby_l01_turn_toward_target_pal(self, buf);
        state->move.arrive_distance = saved;
        return 1;
    }
    return 0;
}
