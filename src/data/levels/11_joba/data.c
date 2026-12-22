/* Level 11: objects of its data section, by address (tools/data_in_c.py). */
#include "data.h"

f32 g_hero_speed_by_step[28] DATA_SECTION(D_L11_002A4BB0) = {
#include "data_inc/D_L11_002A4BB0.inc"
};

f32 g_walk_dust_scale_curve[24] DATA_SECTION(D_L11_002B6B60) = {
#include "data_inc/D_L11_002B6B60.inc"
};

BurstSphere g_blast_burst_template DATA_SECTION(D_L11_002B6BC0) = {
#include "data_inc/D_L11_002B6BC0.inc"
};

f32 g_fighter_dust_scale_curve[24] DATA_SECTION(D_L11_002B6C10) = {
#include "data_inc/D_L11_002B6C10.inc"
};

s16 **g_trigger_entry_lists_by_map[26] DATA_SECTION(D_L11_002B7800) = {
#include "data_inc/D_L11_002B7800.inc"
};

char g_str_debug_rider[80] DATA_SECTION(D_L11_002BACF0) = {
#include "data_inc/D_L11_002BACF0.inc"
};

char g_str_debug_lieutenant[88] DATA_SECTION(D_L11_002BADF8) = {
#include "data_inc/D_L11_002BADF8.inc"
};

char g_str_debug_trigger[80] DATA_SECTION(D_L11_002BBE70) = {
#include "data_inc/D_L11_002BBE70.inc"
};
