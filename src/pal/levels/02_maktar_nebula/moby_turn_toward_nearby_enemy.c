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
extern int moby_l01_turn_toward_target_pal(char *, float *);

/* Looks through the actor's group for a nearby enemy in front of it and, if one is found, turns away from it slightly (PAL). Returns 1 when it turned, else 0. */
int moby_turn_toward_nearby_enemy_pal(Moby *self) {
    CombatActorVars *state = self->pvars;
    float turn_point[4];
    u16 *entry;
    Moby *e;
    float saved_turn_speed;
    float turn_angle;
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
        if (!(vec_distance_xy(((Moby *)self)->position, e->position) < g_moby_turn_max_distance))
            continue;
        if (!(FastDiffRots(self->rot[2], fast_arc_tan(e->position[0] - self->position[0], e->position[1] - self->position[1])) < g_moby_turn_max_angle_deg * DEG(1)))
            continue;
        if (entry == 0)
            return 0;

        FastVecSub(turn_point, (float *)self->position, (float *)e->position);
        axis = ((char *)self->rot_rows[2]);
        turn_angle = g_moby_turn_angle_deg * DEG(1);
        math_apply_axis_rotation_to_quat(turn_point, turn_point, axis,
                      0.0f <= fast_subtract_rotations(self->rot[2], fast_arc_tan(e->position[0] - self->position[0], e->position[1] - self->position[1])) ? -turn_angle : turn_angle);
        FastVecAdd(turn_point, turn_point, e->position);
        saved_turn_speed = state->move.arrive_distance;
        state->move.arrive_distance = 0.0001f;
        moby_l01_turn_toward_target_pal(self, turn_point);
        state->move.arrive_distance = saved_turn_speed;
        return 1;
    }
    return 0;
}
