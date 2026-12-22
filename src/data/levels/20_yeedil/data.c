/* Level 20: objects of its data section, by address (tools/data_in_c.py). */
#include "data.h"

u8 g_hero_l20_timer_records[336] DATA_SECTION(D_L20_00267060) = {
#include "data_inc/D_L20_00267060.inc"
};

u8 g_hero_speed_blend_value[4] DATA_SECTION(D_L20_00267270) = {0};

f32 g_hero_l20_action_float_table[4][25] DATA_SECTION(D_L20_00268F20) = {
#include "data_inc/D_L20_00268F20.inc"
};

u8 g_hero_l20_action_data[96] DATA_SECTION(D_L20_002690B0) = {
#include "data_inc/D_L20_002690B0.inc"
};

u8 g_hero_l20_blend_table[128] DATA_SECTION(D_L20_00269110) = {
#include "data_inc/D_L20_00269110.inc"
};

s16 **g_message_l20_trigger_lists[26] DATA_SECTION(D_L20_002AB830) = {
#include "data_inc/D_L20_002AB830.inc"
};

u8 g_water_tile_grid[26976] DATA_SECTION(D_L20_002AB980) = {
#include "data_inc/D_L20_002AB980.inc"
};

WaterHeaderSlot g_water_header_slots[6] DATA_SECTION(D_L20_002B22E0) = {
#include "data_inc/D_L20_002B22E0.inc"
};

char g_str_l20_message_trigger_debug_2[80] DATA_SECTION(D_L20_002B5770) = {
#include "data_inc/D_L20_002B5770.inc"
};
