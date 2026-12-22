/* Level 19: objects of its data section, by address (tools/data_in_c.py). */
#include "data.h"

f32 g_hero_l19_float_sequences[4][25] DATA_SECTION(D_L19_00260E20) = {
#include "data_inc/D_L19_00260E20.inc"
};

u8 g_hero_l19_state_data[96] DATA_SECTION(D_L19_00260FB0) = {
#include "data_inc/D_L19_00260FB0.inc"
};

u8 g_hero_l19_blend_table[128] DATA_SECTION(D_L19_00261010) = {
#include "data_inc/D_L19_00261010.inc"
};
