#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "pvars/chainblade.h"

/* Timed state step; the -g line labels give the pre-division nop. */

extern void anim_start_blended(char *, int, int, int);
extern void moby_set_state(char *, int, int);
extern int math_random_int_below(int);
extern int g_player_stats MACRO_ADDR;
extern float math_random_float_range(float, float);

/* Picks a random idle animation for the current phase, avoiding the one already playing, and records the state. */
void chainblade_pick_idle_anim(Moby *self, int previous) {
    int phase = self->behavior;
    ChainbladeVars *state = self->pvars;
    float elapsed;
    float fraction;
    float choice;
    if (phase == 1) {
        fraction = ((float)state->info.max_health - state->info.health) / (float)state->info.max_health;
        elapsed = (float)((g_player_stats - g_hero.health.hp) / g_player_stats);
        choice = elapsed - fraction + math_random_float_range(-0.2f, 0.2f);
        {
            if (previous != phase && (choice < 0.0f || previous == -1)) {
                if (math_random_int_below(2)) {
                    if (self->next_seq != 5)
                        anim_start_blended(self, 5, 0, 10);
                } else {
                    if (self->next_seq != 6)
                        anim_start_blended(self, 6, 0, 10);
                }
            } else {
                if (math_random_int_below(2)) {
                    if (self->next_seq != 7)
                        anim_start_blended(self, 7, 0, 10);
                } else {
                    if (self->next_seq != 8)
                        anim_start_blended(self, 8, 0, 10);
                }
            }
        }
    }
    if (self->behavior == 2) {
        if (math_random_int_below(2)) {
            if (self->next_seq != 20)
                anim_start_blended(self, 20, 0, 10);
        } else {
            if (self->next_seq != 19)
                anim_start_blended(self, 19, 0, 10);
        }
    }
    state->previous_state = self->state;
    state->previous_behavior = self->behavior;
    moby_set_state(self, 10, self->behavior);
}
