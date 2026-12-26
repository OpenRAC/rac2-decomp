#include "common.h"
#include "pvars/sliding_platform.h"
#include "pvars/brawler_legs.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "pvars/chainblade.h"
#include "structs/vector.h"
#include "structs/hit_info.h"


extern void joint_turn_set_cheat_scale(char *, char *, int, int, float);


extern void gfx_add_draw_callback_third(void (*)(char *), char *);


extern void SpawnJointParticleBursts(char *, int, int);

extern void chainblade_draw_glows(char *);


/* func_L02_003D26B0 is defined in L02_003D26B0-aim-g8.c. */

/* func_L02_003D2DE0 is defined in L02_003D2DE0-g16.c. */

/* func_L02_003D4308 is defined in L02_003D4308-g8.c. */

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

/* func_L02_003D47B0 is matched in L02_003D47B0-g8.c (built with -frac2-qcopy -frac2-qcopy-barrier). */

/* Advances the actor's step counter until the float at +0x20 no longer lies below the share
   (3 - step) / 3 of the count at +0x24, then latches the done flag; once only. */
/* func_L02_003D4E00 is matched in L02_003D4E00-g8.c (built with -frac2-qcopy -frac2-qcopy-barrier). */

/* func_L02_003D4ED0 is matched in L02_003D4ED0.c (built with -frac2-qcopy). */


/* func_L02_003D5118 is matched in L02_003D5118.c (built with -frac2-qcopy -frac2-qcopy-barrier). */

/* func_L02_003D5748 is defined in L02_003D5748-g8-dbg.c. */

/* func_L02_003D5CF0 is matched in L02_003D5CF0.c (built with -frac2-qcopy -frac2-qcopy-barrier). */


/* func_L02_003D5E40 is matched in L02_003D5E40-g8.c. */

/* func_L02_003D5F50 is defined in L02_003D26B0-g8.c. */

/* func_L02_003D6388 is matched in L02_003D6388-g8.c (built with -frac2-qcopy -frac2-qcopy-barrier). */

/* func_L02_003D6570 is matched in L02_003D6570-g8.c (built with -frac2-qcopy -frac2-qcopy-barrier). */

/* func_L02_003D6690 is defined in L02_003D6690-helpers-g8.c. */

/* func_L02_003D6A20 is matched in L02_003D6A20-g8.c (built with -frac2-qcopy -frac2-qcopy-barrier -g). */

/* Whether the object's variant byte is one of the later ones. */
/* func_L02_003D7330 is defined in L02_003D7330-g8.c. */


/* Builds a four-float vector and hands it to the two vector helpers, tints the three colour
   records of the actor's state from it, then walks the three actors the state points at:
   each gets the angle to the hero written at 0xF8 and the behaviour its type selects. */
/* func_L02_003D91A0 is defined in L02_003D91A0.c. */


/* Runs only while the state's target pointer (+0x240) is set.  The word at +0x98 of the object
   table entry the state selects (+0x244) is zeroed for the duration and put back at the end.
   Four rounds, for the joint pairs (1, 2), (3, 4), (5, 6) and (7, 8): the two joint positions
   (func_0029FCC0), func_L00_0031BDC0 on them and the target's position, the offset from the
   actor's position to its result, a vector made of the offset's first two floats turned a
   quarter turn, scaled by func_00282D30 (2.0) and completed with 1.0 and HIT_PUSH_MARK, an effect
   record started from it (func_002A8C00), and two func_00277F48 calls on that record (0.65 and
   0.95). */
/* func_L02_003DAE60 is matched in L02_003DAE60-g8.c (built with -frac2-qcopy -frac2-qcopy-barrier). */

/* func_L02_003DAF90 uses its dedicated G16 vector unit. */

/* func_L02_003DB030 is matched in L02_003DB030-g8.c (built with -frac2-qcopy -frac2-qcopy-barrier). */

/* func_L02_003DB158 is matched in L02_003DB158-g8.c (built with -frac2-qcopy -frac2-qcopy-barrier). */

/* func_L02_003DB200 is matched in L02_003DB200-g8.c (built with -frac2-zero-ti-por). */

