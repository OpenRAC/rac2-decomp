#include "common.h"

extern unsigned int g_race_state_flags;

extern unsigned int g_race_state_flag_c_l04;

extern unsigned int g_race_state_request __attribute__((sda));

void race_set_state_flags_a_jp(void)
{
    g_race_state_request = 1;
    g_race_state_flags = 2;
    g_race_state_flag_c_l04 = 1;
}

extern unsigned int g_race_state_flag_b __attribute__((sda));

void race_set_state_flag_b_jp(void)
{
    g_race_state_flag_b = 1;
    g_race_state_flag_c_l04 = 1;
}
