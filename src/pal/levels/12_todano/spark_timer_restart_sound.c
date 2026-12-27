#include "common.h"
#include "pal_frames.h"
#include "game/math.h"
#include "vector_math.h"
#include "game/audio.h"
/* spark_timer_restart_sound_pal, the PAL copy of spark_timer_restart_sound: the same C, where scale math_random_int_range(g_spark_timer_min, (s32)g_spark_timer_max). */
#include "pvars/todano_path_wandering.h"
#include "structs/moby.h"

/* A unit of its own for -mno-split-addresses (config/cflags.txt): the level word at 0x001B20C4
   is then one assembler operand, which the assembler expands to the retail's absolute lui + load
   through the destination register, never in a delay slot. -G0 splits the address into a
   high-part register of its own; the flag would change the other bodies of the old unit. */

extern u8 *g_spark_timer_max;
extern s32 g_spark_timer_min __attribute__((sda));

/* Starts the sub-object's timer when it has finished, then tells the engine to
   advance to mode 1.  The gp word at 0x30D0 needs its `sda` declaration (measured). */
void spark_timer_restart_sound_pal(Moby *self) {
    TodanoPathWanderingVars *vars = self->pvars;

    if (fast_dec_word_timer(&vars->timer) != 0) {
        vars->timer = PAL_FRAMES(math_random_int_range(g_spark_timer_min, (s32)g_spark_timer_max));
        PlayMobySound(1, 0, self);
    }
}
