/* Level 08: objects of its data section, by address (tools/data_in_c.py). */
#include "data.h"

f32 g_hero_anim_float_table[4][25] DATA_SECTION(D_L08_002682A0) = {
#include "data_inc/D_L08_002682A0.inc"
};

u8 g_hero_state_data_ptr[96] DATA_SECTION(D_L08_00268430) = {
#include "data_inc/D_L08_00268430.inc"
};

u8 g_hero_l08_blend_table[128] DATA_SECTION(D_L08_00268490) = {
#include "data_inc/D_L08_00268490.inc"
};

TaboraEffectEntry g_tabora_effect_entries[4] DATA_SECTION(D_L08_00288D10) = {
#include "data_inc/D_L08_00288D10.inc"
};

s32 g_mystic_prices[40] DATA_SECTION(D_L08_00295E50) = {
#include "data_inc/D_L08_00295E50.inc"
};

char g_water_spawn_table_zero[31472] DATA_SECTION(D_L08_002A0D00) = {
#include "data_inc/D_L08_002A0D00.inc"
};

char g_water_spawn_table_three[144] DATA_SECTION(D_L08_002A87F0) = {
#include "data_inc/D_L08_002A87F0.inc"
};

u8 *g_moby_pointer_table[] DATA_SECTION(D_L08_002B2540) = {
#include "data_inc/D_L08_002B2540.inc"
};

u8 g_str_debug_object_ids[112] DATA_SECTION(D_L08_002B5270) = {
#include "data_inc/D_L08_002B5270.inc"
};

char g_str_tabora_debug[80] DATA_SECTION(D_L08_002B53E0) = {
#include "data_inc/D_L08_002B53E0.inc"
};

char g_str_sandfly_debug[112] DATA_SECTION(D_L08_002B5600) = {
#include "data_inc/D_L08_002B5600.inc"
};
