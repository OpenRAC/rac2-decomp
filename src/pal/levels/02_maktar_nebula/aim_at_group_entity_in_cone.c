#include "common.h"
#include "units.h"
#include "game/math.h"
#include "game/moby.h"
#include "vector_math.h"

#include "pvars/armed_enemy.h"
#include "structs/moby.h"
extern u16 *g_moby_group_lists_l02[];
extern u8 *D_L02_001B359C_1[] __attribute__((sda));
extern int g_moby_group_count_l02 __attribute__((sda));
extern float g_enemy_aim_range __attribute__((sda));
extern float g_enemy_l02_aim_cone_degrees __attribute__((sda));
extern float g_enemy_turn_angle_degrees __attribute__((sda));
extern int moby_l01_turn_toward_target_pal(char *, float *);

/* Looks for a group member in front of the enemy and turns the enemy toward it. Returns 1 if one was found. */
int AimAtGroupEntityInConeL02_pal(Moby *self) {
    ArmedEnemyVars *state = self->pvars;
    float buf[4];
    u16 *entry;
    Moby *e;
    float saved;
    float turn_radians;
    char *axis;

    if (state->group == -1)
        return 0;
    for (entry = g_moby_group_lists_l02[state->group];
         (state->group & 0xFF) != 0xFF && state->group <= g_moby_group_count_l02 && entry != 0 &&
         ((entry != 0 && (s16)entry[-1] >= 0) || entry == g_moby_group_lists_l02[state->group]);
         entry++) {
        e = (char *)D_L02_001B359C_1[0] + ((*entry & 0x7FFF) << 8);
        if (e == 0)
            return 0;
        if (moby_get_busy_flag(e) == 0)
            continue;
        if (!(vec_distance_xy(((Moby *)self)->position, e->position) < g_enemy_aim_range))
            continue;
        if (!(FastDiffRots(self->rot[2], fast_arc_tan(e->position[0] - self->position[0], e->position[1] - self->position[1])) < g_enemy_l02_aim_cone_degrees * DEG(1)))
            continue;
        if (entry == 0)
            return 0;

        FastVecSub(buf, (float *)self->position, (float *)e->position);
        axis = ((char *)self->rot_rows[2]);
        turn_radians = g_enemy_turn_angle_degrees * DEG(1);
        math_apply_axis_rotation_to_quat(buf, buf, axis,
                      0.0f <= fast_subtract_rotations(self->rot[2], fast_arc_tan(e->position[0] - self->position[0], e->position[1] - self->position[1])) ? -turn_radians : turn_radians);
        FastVecAdd(buf, buf, e->position);
        saved = state->move.arrive_distance;
        state->move.arrive_distance = 0.0001f;
        moby_l01_turn_toward_target_pal(self, buf);
        state->move.arrive_distance = saved;
        return 1;
    }
    return 0;
}
