/* Level 09: objects of its data section, by address (tools/data_in_c.py). */
#include "data.h"

f32 g_hero_state_float_sequences[4][25] DATA_SECTION(D_L09_002607A0) = {
#include "data_inc/D_L09_002607A0.inc"
};

u8 g_hero_state_data_block[96] DATA_SECTION(D_L09_00260930) = {
#include "data_inc/D_L09_00260930.inc"
};

u8 g_hero_l09_blend_table[128] DATA_SECTION(D_L09_00260990) = {
#include "data_inc/D_L09_00260990.inc"
};

char g_glow_dest_buffer[112] DATA_SECTION(D_L09_00281210) = {
#include "data_inc/D_L09_00281210.inc"
};

s32 g_dobbo_prices[4] DATA_SECTION(D_L09_0028E350) = {
#include "data_inc/D_L09_0028E350.inc"
};

s32 g_dobbo_currency_limit_low DATA_SECTION(D_L09_0028E360) = {
#include "data_inc/D_L09_0028E360.inc"
};

s32 g_dobbo_currency_limit_high DATA_SECTION(D_L09_0028E364) = {
#include "data_inc/D_L09_0028E364.inc"
};

char g_light_ring_uvs[656] DATA_SECTION(D_L09_002A23C8) = {
#include "data_inc/D_L09_002A23C8.inc"
};

s32 g_color_pulse_colors[82] DATA_SECTION(D_L09_002A2658) = {
#include "data_inc/D_L09_002A2658.inc"
};

s32 g_color_pulse_phases[84] DATA_SECTION(D_L09_002A27A0) = {
#include "data_inc/D_L09_002A27A0.inc"
};
