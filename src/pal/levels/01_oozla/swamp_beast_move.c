#include "common.h"
#include "pal_units.h"

#include "pvars/oozla_swamp_beast.h"
#include "structs/moby.h"
extern void swamp_beast_collect_nearby(void *, void **, int *);
extern void swamp_beast_clear_collected_marks(char **, int *);
extern void moby_follow_attached_target_pal(void *);
extern void enemy_update_wander_heading_pal(void *, void *, void *);

/* Doubles the two speeds while the object list is not empty, runs the two helpers
   and clamps the 0x1B8 rate to an eighth; the speeds are put back afterwards.
   The clamp needs -ffast-math (the retail's min.s): it is in a file of its own
   because the flag changes the other bodies of a shared unit. */
void swamp_beast_move_pal(Moby *object, void *input) {
    OozlaSwampBeastVars *vars = object->pvars;
    void *list[16];
    int count = 0;
    f32 saved_speed_a, saved_speed_b;

    if (vars->touched_hero != 0) {
        swamp_beast_collect_nearby(object, list, &count);
    }
    saved_speed_a = vars->move.accel;
    saved_speed_b = vars->move.max_speed;
    if (count > 0) {
        vars->move.max_speed = saved_speed_b + saved_speed_b;
        vars->move.accel = saved_speed_a + saved_speed_a;
    }
    enemy_update_wander_heading_pal(object, input, &vars->move.radius);
    moby_follow_attached_target_pal(object);
    if (vars->move.velocity[2] > PAL_SPEED(PER_SEC(5))) {
        f32 new_rate = vars->move.velocity[2] * 0.9f;

        vars->move.velocity[2] = (new_rate < PAL_SPEED(PER_SEC(5))) ? new_rate : PAL_SPEED(PER_SEC(5));
    }
    vars->move.accel = saved_speed_a;
    vars->move.max_speed = saved_speed_b;
    if (vars->touched_hero != 0) {
        swamp_beast_clear_collected_marks(list, &count);
    }
}

extern int moby_turn_toward_target_and_step_pal(void *, void *, f32);

/* The same as swamp_beast_move, with the extra helper call the object asks for. */
int swamp_beast_move_with_speed_pal(Moby *object, void *input, f32 *speed) {
    OozlaSwampBeastVars *vars = object->pvars;
    void *list[16];
    int count = 0;
    f32 saved_speed_a, saved_speed_b;
    int result;

    if (vars->touched_hero != 0) {
        swamp_beast_collect_nearby(object, list, &count);
    }
    saved_speed_a = vars->move.accel;
    saved_speed_b = vars->move.max_speed;
    if (count > 0) {
        vars->move.max_speed = saved_speed_b + saved_speed_b;
        vars->move.accel = saved_speed_a + saved_speed_a;
    }
    result = moby_turn_toward_target_and_step_pal(object, input, *speed);
    moby_follow_attached_target_pal(object);
    if (vars->move.velocity[2] > PAL_SPEED(PER_SEC(5))) {
        f32 new_rate = vars->move.velocity[2] * 0.9f;

        vars->move.velocity[2] = (new_rate < PAL_SPEED(PER_SEC(5))) ? new_rate : PAL_SPEED(PER_SEC(5));
    }
    vars->move.accel = saved_speed_a;
    vars->move.max_speed = saved_speed_b;
    if (vars->touched_hero != 0) {
        swamp_beast_clear_collected_marks(list, &count);
    }
    return result;
}
