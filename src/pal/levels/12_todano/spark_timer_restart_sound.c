#include "names.h"
/* func_PAL_L12_0042A8E0, the PAL copy of func_L12_00425448: the same C, where scale func_002A7820(D_L12_001B20C0, (s32)D_L12_001B20C4). */
#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct TodanoSparkTimerVars {
    /* 0x00 */ u8 pad_00[0x2C0];
    /* 0x2C0 */ s32 timer;
} TodanoSparkTimerVars;

/* A unit of its own for -mno-split-addresses (config/cflags.txt): the level word at 0x001B20C4
   is then one assembler operand, which the assembler expands to the retail's absolute lui + load
   through the destination register, never in a delay slot. -G0 splits the address into a
   high-part register of its own; the flag would change the other bodies of the old unit. */

extern u8 *g_spark_timer_max;
extern int fast_dec_word_timer(void *);
extern s32 math_random_int_range(s32, s32);
extern s32 PlayMobySound(s32, s32, void *);
extern s32 g_spark_timer_min __attribute__((sda));

/* Starts the sub-object's timer when it has finished, then tells the engine to
   advance to mode 1.  The gp word at 0x30D0 needs its `sda` declaration (measured). */
void spark_timer_restart_sound_pal(Moby *moby) {
    TodanoSparkTimerVars *vars = moby->pvars;

    if (fast_dec_word_timer((u8 *)vars + 0x2C0) != 0) {
        vars->timer = (((int)(math_random_int_range(g_spark_timer_min, (s32)g_spark_timer_max)) * 5 + 2) / 6);
        PlayMobySound(1, 0, moby);
    }
}
