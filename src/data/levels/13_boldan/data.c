/* Level 13: objects of its data section, by address (tools/data_in_c.py). */
#include "data.h"

f32 g_hero_l13_action_float_table[4][25] DATA_SECTION(D_L13_00268820) = {
#include "data_inc/D_L13_00268820.inc"
};

u8 g_hero_l13_action_data[96] DATA_SECTION(D_L13_002689B0) = {
#include "data_inc/D_L13_002689B0.inc"
};

s16 **g_reward_switch_links[26] DATA_SECTION(D_L13_002AA9F0) = {
#include "data_inc/D_L13_002AA9F0.inc"
};

char g_str_l13_reward_switch_debug_2[80] DATA_SECTION(D_L13_002ADB90) = {
#include "data_inc/D_L13_002ADB90.inc"
};

void *D_L13_002ADD00[8] DATA_SECTION(D_L13_002ADD00) = {
#include "data_inc/D_L13_002ADD00.inc"
};
