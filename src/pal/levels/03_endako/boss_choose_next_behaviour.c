#include "common.h"
#include "globals/scene_playback_state.h"
#include "units.h"
#include "pal_frames.h"
#include "structs/moby.h"
#include "pvars/endako_boss.h"
#include "game/moby.h"
#include "vector_math.h"
#include "globals/endako_state.h"

/* boss_choose_next_behaviour_pal, the PAL copy of boss_choose_next_behaviour: the same C, where scale g_endako_boss_initial_timer. */

/* These bodies reach g_moby_pool_start_l03 with `lw $a2,0x3A2C($gp)`, which only a
 * -G8 unit emits; the same symbol is reached with an absolute `lui`/`lw` pair
 * inside endako_boss_process_group and sweeper_bot_reset_delays, so those stay in the -G0 file. */
/* The two words the entity's state is chosen by, both reached through $gp. */
extern s32 g_endako_boss_forced_behaviour __attribute__((sda));
extern u32 g_endako_boss_initial_timer __attribute__((sda));

/* The engine's particle and light helpers, called with the level's own copies. */
/* The level's own float, reached through $gp. */
/* Two more of the level's floats, at +0x2C10 and +0x2C14 from $gp. */
/* What the engine builds a particle from: two words, then two floats. */
/* The stream table itself is `lui $v0,0x20 ; addiu $v0,$v0,-0x4A60` (absolute). */
/* Picks the entity's next behaviour.  A global word chooses it when it is not
 * negative; else the state's own counters do, each one running down as it is
 * used.  Every behaviour sets up its timers and calls. */
void boss_choose_next_behaviour_pal(Moby *entity) {
    EndakoBossVars *state = entity->pvars;
    s32 behaviour;

    if (g_endako_boss_forced_behaviour >= 0) {
        behaviour = g_endako_boss_forced_behaviour;
    } else if (state->attack_skips_2 != 0) {
        state->attack_skips_2--;
        behaviour = 1;
    } else if (state->attack_skips != 0) {
        state->attack_skips--;
        behaviour = 0;
    } else if (state->attack_skips_3 != 0) {
        state->attack_skips_3--;
        behaviour = 2;
    } else {
        behaviour = math_random_int_below(state->attack_choices + 1);
    }

    switch (behaviour) {
    case 0:
        moby_set_state(entity, 7, 3);
        if (state->attack_choices >= 2) {
            state->left_speed = DEG(40);
            state->right_speed = -DEG(40);
        } else if (math_random_int_below(2) != 0) {
            state->left_speed = DEG(40);
        } else {
            state->right_speed = -DEG(40);
        }
        state->attack_skips_3 = 1;
        break;
    case 1:
        state->timer_2E4 = 250;
        moby_set_state(entity, 9, 4);
        state->attack_skips = math_random_int_below(2) + 1;
        break;
    case 2:
        state->timer_2E4 = PAL_FRAMES(g_endako_boss_initial_timer);
        moby_set_state(entity, 12, 5);
        state->attack_skips = 1;
        break;
    }
}

/* Walks the entity's stream, storing 1 at +0x2D6 of every record whose halfword
 * at +0xAA is 0xFFC.  Twin of swamp_beast_alert_group (same file layout, level 1). */
/* Same walk as sweeper_bot_mark_stream after seeding two state halfwords. */
/* Sets the entity's two blend channels up, then fires two particles: the engine builds
 * each one from the state's direction, a random count and a colour, and the caller fills
 * the record's own fields in.  The two blocks fill the FIRST particle's header again, and
 * the second one keeps its own pointer to the sub-record: both are the original's own
 * wording, and the compiler's schedule depends on it. */
/* Sets the entity up for a shot: the state's own counter, its two blend rates and the
 * frame the shot was prepared on. */

/* The level's mode word, reached through $gp. */
