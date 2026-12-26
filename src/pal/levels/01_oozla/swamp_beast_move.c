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
void swamp_beast_move_pal(Moby *moby, void *input) {
    OozlaSwampBeastVars *state = moby->pvars;
    void *list[16];
    int count = 0;
    f32 saved_speed_a, saved_speed_b;

    if (state->touched_hero != 0) {
        swamp_beast_collect_nearby(moby, list, &count);
    }
    saved_speed_a = state->move.accel;
    saved_speed_b = state->move.max_speed;
    if (count > 0) {
        state->move.max_speed = saved_speed_b + saved_speed_b;
        state->move.accel = saved_speed_a + saved_speed_a;
    }
    enemy_update_wander_heading_pal(moby, input, &state->move.radius);
    moby_follow_attached_target_pal(moby);
    if (state->move.velocity[2] > PAL_SPEED(PER_SEC(5))) {
        f32 new_rate = state->move.velocity[2] * 0.9f;

        state->move.velocity[2] = (new_rate < PAL_SPEED(PER_SEC(5))) ? new_rate : PAL_SPEED(PER_SEC(5));
    }
    state->move.accel = saved_speed_a;
    state->move.max_speed = saved_speed_b;
    if (state->touched_hero != 0) {
        swamp_beast_clear_collected_marks(list, &count);
    }
}

extern int moby_turn_toward_target_and_step_pal(void *, void *, f32);

/* The same as swamp_beast_move, with the extra helper call the object asks for. */
int swamp_beast_move_with_speed_pal(Moby *moby, void *input, f32 *speed) {
    OozlaSwampBeastVars *state = moby->pvars;
    void *list[16];
    int count = 0;
    f32 saved_speed_a, saved_speed_b;
    int result;

    if (state->touched_hero != 0) {
        swamp_beast_collect_nearby(moby, list, &count);
    }
    saved_speed_a = state->move.accel;
    saved_speed_b = state->move.max_speed;
    if (count > 0) {
        state->move.max_speed = saved_speed_b + saved_speed_b;
        state->move.accel = saved_speed_a + saved_speed_a;
    }
    result = moby_turn_toward_target_and_step_pal(moby, input, *speed);
    moby_follow_attached_target_pal(moby);
    if (state->move.velocity[2] > PAL_SPEED(PER_SEC(5))) {
        f32 new_rate = state->move.velocity[2] * 0.9f;

        state->move.velocity[2] = (new_rate < PAL_SPEED(PER_SEC(5))) ? new_rate : PAL_SPEED(PER_SEC(5));
    }
    state->move.accel = saved_speed_a;
    state->move.max_speed = saved_speed_b;
    if (state->touched_hero != 0) {
        swamp_beast_clear_collected_marks(list, &count);
    }
    return result;
}
