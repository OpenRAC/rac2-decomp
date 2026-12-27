#include "common.h"
#include "globals/player_stats.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "pvars/chainblade.h"
#include "vector_math.h"
#include "game/animation.h"
#include "game/moby.h"

/* Timed state step; the -g line labels give the pre-division nop. */

extern PlayerStats g_player_stats MACRO_ADDR;

/* Picks a random idle animation for the current phase, avoiding the one already playing, and records the state. */
void chainblade_pick_idle_anim(Moby *self, int previous) {
    int phase = self->behavior;
    ChainbladeVars *state = self->pvars;
    float elapsed;
    float fraction;
    float choice;
    if (phase == 1) {
        fraction = ((float)state->info.max_health - state->info.health) / (float)state->info.max_health;
        elapsed = (float)((*(int *)g_player_stats.unk_000 - g_hero.health.hp) / *(int *)g_player_stats.unk_000);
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
    if (self->behavior == CHAINBLADE_IN_AIR) {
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
