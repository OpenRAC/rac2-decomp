#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "game/collision.h"
#include "vector_math.h"
#include "game/math.h"
#include "pvars/pop_target.h"

extern int g_current_game_mode_l20;
extern float g_pop_target_param_a __attribute__((sda));
extern float g_pop_target_param_b __attribute__((sda));
extern int g_level_frame_count_l20;
extern void moby_reset_to_idle(char *);
extern void moby_vanish_with_effect(char *);
extern void path_follow_pop_on_touch(char *);
extern void pushable_moby_update_pal(void *, void *, float, float, float, int);

/* Update handler for moby class 4819: it sets itself up, waits quietly, and pops with an effect when the player targets it or comes close. */
void pop_target_update_pal(Moby *moby) {
    PopTargetVars *state = moby->pvars;
    int mode;

    if (g_current_game_mode_l20 == 2 && moby->state != 1) {
        moby_reset_to_idle(moby);
    }
    mode = moby->state;
    switch (mode) {
    case 0:
        state->info.health = 1.0f;
        state->info.max_health = 1;
        state->push.flags |= 6;
        state->push.hold_distance = g_pop_target_param_a;
        state->push.use_distance = g_pop_target_param_b;
        moby_reset_to_idle(moby);
        return;
    case 1:
        return;
    case 2:
        pushable_moby_update_pal(moby, state->push.velocity, 0.0f, 0.5f, 0.6f, state->wall_path);
        break;
    }
    if (g_hero.lock_moby == moby) {
        state->has_popped = 1;
    }
    if (((g_level_frame_count_l20 & 0xF) == (((int)moby >> 8) & 0xF)
         && 5.0f < math_fabs(moby->position[2]
                                 - coll_probe_ground_height_below(moby->position, 0, 0.5f)))
        || (state->has_popped != 0 && fast_dec_word_timer(&state->unk_A8) != 0)) {
        moby_vanish_with_effect(moby);
    } else {
        path_follow_pop_on_touch(moby);
    }
}
