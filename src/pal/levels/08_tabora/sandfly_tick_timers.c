#include "common.h"
#include "structs/moby.h"

/* func_PAL_L08_00428D08, the PAL copy of func_L08_004237F0: the same C, where scale func_327898(0x12C, 0x168); rename func_327898 becomes func_002A7820; rename func_2F9A90 becomes func_00282978; rename func_329EC0 becomes func_L08_00329EC0. */

typedef struct { u8 pad[0x100]; } Ent;

extern int FastDecTimer();
extern s32 math_random_int_range(s32, s32);
extern void moby_set_ease_target_height(Ent *, f32);

/* Counts down the sandfly timers; the +0x1BA one gets a fresh random value (PAL: 50 Hz scaled) when it is flagged. */
void sandfly_tick_timers_pal(char *moby_in) {
    Moby *moby = moby_in;
    char *vars = moby->pvars;

    if (moby->unk_BC != 0) {
        moby->unk_BC = 0;
        if (*(s16 *)(vars + 0x1BA) < 0xa7) {
            *(s16 *)(vars + 0x1BA) = (s16)(((int)(math_random_int_range(0x12C, 0x168)) * 5 + 2) / 6);
        }
    }
    if (*(s32 *)(vars + 0x144) == 2) {
        FastDecTimer(vars + 0x1BA);
    }
    if (moby->state_time < 0x7FFD) {
        moby->state_time += 1;
    }
    FastDecTimer(vars + 0x1B8);
    FastDecTimer(vars + 0x1BC);
    if (moby->state >= 2) {
        moby_set_ease_target_height((Ent *)moby, *(f32 *)(vars + 0x1B0));
    }
}

