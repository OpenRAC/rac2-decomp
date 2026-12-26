#include "include_asm.h"
#include "names.h"
#include "structs/moby.h"
#include "pvars/yeedil_boss.h"

extern int coll_sweep_from_object(char *, char *, int, int, float, float, float, int,
                          int);
extern int coll_sweep_from_object(char *, char *, int, int, float, float, float, int,
                          int);
extern float vec_distance_xy(char *, char *);
extern int moby_step_controller(char *, char *, float);
extern int moby_l01_turn_toward_target(char *, char *);

/* Draws an effect at the moby, then moves it toward a target if it is close enough, or uses the other approach when it is far away. (PAL) */
void moby_chase_target_update_pal(Moby *moby, char *target, float speed) {
    YeedilBossVars *state = moby->pvars;

    coll_sweep_from_object(moby, moby->position, 0x04010000, 0,
                  state->move.radius + 0.5f, 50.0f, 1.0f, 1, 0);
    if (vec_distance_xy(moby->position, target) <= state->move.arrive_distance) {
        moby_step_controller(moby, target, speed);
    } else {
        moby_l01_turn_toward_target(moby, target);
    }
}

#include "common.h"

extern void moby_set_state(int, int, int);
extern int math_random_int_range(int, int);
extern char *yeedil_boss_find_group_target(char *);
extern int math_random_int_below(int);

/* Picks the next behaviour state for an enemy based on what it did last, and remembers the choice. (PAL) */
void enemy_choose_next_state_pal(Moby *moby) {
    YeedilBossVars *state = moby->pvars;
    int last_state = state->previous_mode;
    int choice;

    if (last_state != 2) {
        if (last_state < 3) {
            if (last_state == 1) {
                choice = yeedil_boss_find_group_target(moby);
                *(s32 *)&state->prey = choice;
                if (choice == 0) {
                    moby_set_state(moby, 0xC, 4);
                } else {
                    moby_set_state(moby, 4, 2);
                }
                goto done;
            }
        }
    }
    choice = math_random_int_below(2) + 2;
    state->choice = choice;
    state->timer_1810 = ((s32)(math_random_int_range(0xB4, 0x168)) * 5 + 2) / 6;
    moby_set_state(moby, 3, 1);
done:
    state->previous_mode = moby->behavior;
}

