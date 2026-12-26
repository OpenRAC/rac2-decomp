#include "common.h"
#include "pvars/sliding_platform.h"
#include "pvars/brawler_legs.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "pvars/chainblade.h"
#include "structs/vector.h"
#include "structs/hit_info.h"
#include "game/render.h"
#include "game/animation.h"


extern void SpawnJointParticleBursts(char *, int, int);

extern void chainblade_draw_glows(char *);


/* Per-frame upkeep for the Chainblade: jet puffs while flying, glow drawing, timers, and a timer reset when it is the target. */
void chainblade_update_effects_timers_pal(Moby *self) {
    ChainbladeVars *state = self->pvars;

    if (self->behavior == 2 ||
        self->state == 0x12) {
        SpawnJointParticleBursts(self, 2, 0);
        SpawnJointParticleBursts(self, 3, 1);
    }
    gfx_add_draw_callback_third(chainblade_draw_glows, self);
    if (self->state_time < 0xFFFF) {
        (self->state_time)++;
    }
    if (g_hero.damage_source_moby != 0 &&
        (g_hero.damage_source_moby == self || g_hero.damage_source_moby->oclass == MOBY_CLASS_CHAINBLADE)) {
        state->throw_frames = -1;
    }
    state->throw_frames = (unsigned short)state->throw_frames + 1;
    state->timer = *(u16 *)&state->timer + 1;
    joint_turn_set_cheat_scale(self, &state->joint6_turn, 6, 1, 2.5f);
}

/* Advances the actor's step counter until the float at +0x20 no longer lies below the share
   (3 - step) / 3 of the count at +0x24, then latches the done flag; once only. */


/* Whether the object's variant byte is one of the later ones. */

/* Builds a four-float vector and hands it to the two vector helpers, tints the three colour
   records of the actor's state from it, then walks the three actors the state points at:
   each gets the angle to the hero written at 0xF8 and the behaviour its type selects. */

/* Runs only while the state's target pointer (+0x240) is set.  The word at +0x98 of the object
   table entry the state selects (+0x244) is zeroed for the duration and put back at the end.
   Four rounds, for the joint pairs (1, 2), (3, 4), (5, 6) and (7, 8): the two joint positions
   (moby_transform_joint_to_world), coll_project_point_on_segment on them and the target's position, the offset from the
   actor's position to its result, a vector made of the offset's first two floats turned a
   quarter turn, scaled by FastVecScale (2.0) and completed with 1.0 and HIT_PUSH_MARK, an effect
   record started from it (make_hit_descriptor), and two coll_process_hit calls on that record (0.65 and
   0.95). */
/* boss_draw_joint_four_glow uses its dedicated G16 vector unit. */
