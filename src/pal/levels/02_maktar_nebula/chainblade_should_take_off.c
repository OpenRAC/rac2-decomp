#include "common.h"
#include "pal_frames.h"
#include "pvars/chainblade.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/hit_info.h"
#include "vector_math.h"

/* chainblade_should_take_off_pal, the PAL copy of chainblade_should_take_off: the same C, where scale 0x1F4 - *(short *)(state + 0x32A). */


extern void chainblade_free_chain_links(char *);

extern void chainblade_free_effect_trail(char *);

extern void chainblade_draw_glows(char *);

extern void chainblade_draw_arm_glows(char *);

extern void chainblade_draw_blade_flares(char *);

/* Advances the actor's step counter until the float at +0x20 no longer lies below the share
   (3 - step) / 3 of the count at +0x24, then latches the done flag; once only. */
int chainblade_should_take_off_pal(Moby *self) {
    ChainbladeVars *state = self->pvars;
    short timer = state->timer;
    int delta;

    if (timer < 0x12C) {
        return 0;
    }
    if (timer < 0x1F5) {
        delta = PAL_FRAMES(0x1F4 - state->throw_frames);
        if (delta > 0) {
            if (math_random_int_below(delta) != 0) {
                return 0;
            }
        }
    }
    state->throw_frames = 0;
    state->timer = 0;
    return 1;
}

void chainblade_free_chain_links(char *self);

void chainblade_free_effect_trail(char *self);

void chainblade_draw_glows(char *self);

void chainblade_draw_arm_glows(char *self);

void chainblade_draw_blade_flares(char *self);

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
