#include "include_asm.h"
#include "common.h"
#include "pvars/oozla_swamp_beast.h"
#include "structs/moby.h"

extern void swamp_beast_collect_nearby(void *, void **, int *);

extern void swamp_beast_clear_collected_marks(char **, int *);

extern void moby_follow_attached_target(void *);

extern void enemy_update_wander_heading(void *, void *, void *);

extern int moby_turn_toward_target_and_step(void *, void *, f32);

/* Doubles the two speeds while the object list is not empty, runs the two helpers
   and clamps the 0x1B8 rate to an eighth; the speeds are put back afterwards.
   The clamp needs -ffast-math (the retail's min.s): it is in a file of its own
   because the flag changes the other bodies of a shared unit. */
/* Moves a swimming creature for one frame. It moves faster while it is touching other objects, and limits how fast it can turn. */
void swamp_beast_move(Moby *object, void *input) {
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
    enemy_update_wander_heading(object, input, &vars->move.radius);
    moby_follow_attached_target(object);
    if (vars->move.velocity[2] > 0.083333336f) {
        f32 scaled = vars->move.velocity[2] * 0.9f;

        vars->move.velocity[2] = (scaled < 0.083333336f) ? scaled : 0.083333336f;
    }
    vars->move.accel = saved_speed_a;
    vars->move.max_speed = saved_speed_b;
    if (vars->touched_hero != 0) {
        swamp_beast_clear_collected_marks(list, &count);
    }
}

/* The same as func_L01_003B49D8, with the extra helper call the object asks for. */
/* Same as the function above but uses a different move helper and returns its result. */
int swamp_beast_move_with_speed(Moby *object, void *input, f32 *speed) {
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
    result = moby_turn_toward_target_and_step(object, input, *speed);
    moby_follow_attached_target(object);
    if (vars->move.velocity[2] > 0.083333336f) {
        f32 scaled = vars->move.velocity[2] * 0.9f;

        vars->move.velocity[2] = (scaled < 0.083333336f) ? scaled : 0.083333336f;
    }
    vars->move.accel = saved_speed_a;
    vars->move.max_speed = saved_speed_b;
    if (vars->touched_hero != 0) {
        swamp_beast_clear_collected_marks(list, &count);
    }
    return result;
}
