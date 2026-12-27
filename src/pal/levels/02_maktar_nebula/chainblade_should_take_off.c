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
