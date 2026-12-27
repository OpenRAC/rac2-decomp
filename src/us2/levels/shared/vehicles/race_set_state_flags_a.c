#include "common.h"

/* race_set_state_flags_a_us2 and race_set_state_flag_b_us2, the v2.00 copies of race_set_state_flags_a
   and race_set_state_flag_b: the same C with one more store, to 0x001A8EE4.  The $gp-relative
   store comes first in the source: cc1 moves it to the end of the run, into the delay
   slot, the only place it gets that form (see src/levels/shared/vehicles/race_set_state_flags_a.c). */

extern unsigned int g_race_state_flags;

extern unsigned int g_race_state_flag_c_l04;

extern unsigned int g_race_state_request __attribute__((sda));

void race_set_state_flags_a_us2(void)
{
    g_race_state_request = 1;
    g_race_state_flags = 2;
    g_race_state_flag_c_l04 = 1;
}

extern unsigned int g_race_state_flag_b __attribute__((sda));

void race_set_state_flag_b_us2(void)
{
    g_race_state_flag_b = 1;
    g_race_state_flag_c_l04 = 1;
}
