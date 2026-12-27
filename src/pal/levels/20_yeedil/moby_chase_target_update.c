#include "common.h"
#include "pal_frames.h"
#include "structs/moby.h"
#include "pvars/yeedil_boss.h"
#include "vector_math.h"
#include "game/moby.h"

extern int coll_sweep_from_object(char *, char *, int, int, float, float, float, int,
                          int);
extern int coll_sweep_from_object(char *, char *, int, int, float, float, float, int,
                          int);

/* Draws an effect at the moby, then moves it toward a target if it is close enough, or uses the other approach when it is far away. (PAL) */
void moby_chase_target_update_pal(Moby *moby, char *target, float speed) {
    YeedilBossVars *state = moby->pvars;

    coll_sweep_from_object(moby, moby->position, 0x04010000, 0,
                  state->move.radius + 0.5f, 50.0f, 1.0f, 1, 0);
    if (vec_distance_xy(moby->position, target) <= state->move.arrive_distance) {
        moby_step_controller(moby, target, speed);
    } else {
        moby_turn_toward_target_l01(moby, target);
    }
}


extern char *yeedil_boss_find_group_target(char *);

/* Picks the next behaviour state for an enemy based on what it did last, and remembers the choice. (PAL) */
void enemy_choose_next_state_pal(Moby *moby) {
    YeedilBossVars *state = moby->pvars;
    int last_state = state->previous_mode;
    int result;

    if (last_state != 2) {
        if (last_state < 3) {
            if (last_state == 1) {
                result = yeedil_boss_find_group_target(moby);
                *(s32 *)&state->prey = result;
                if (result == 0) {
                    moby_set_state(moby, YEEDIL_BOSS_SENDS_MINIONS, 4);
                } else {
                    moby_set_state(moby, YEEDIL_BOSS_CHASES, 2);
                }
                goto done;
            }
        }
    }
    result = math_random_int_below(2) + 2;
    state->choice = result;
    state->timer_1810 = PAL_FRAMES(math_random_int_range(0xB4, 0x168));
    moby_set_state(moby, YEEDIL_BOSS_JUMPS, 1);
done:
    state->previous_mode = moby->behavior;
}
