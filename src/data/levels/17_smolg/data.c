/* Level 17: objects of its data section, by address (tools/data_in_c.py). */
#include "data.h"

u32 g_vendor_price_table_l17[] DATA_SECTION(D_L17_0028C550) = {
#include "data_inc/D_L17_0028C550.inc"
};

s32 g_vendor_price_low DATA_SECTION(D_L17_0028C580) = {
#include "data_inc/D_L17_0028C580.inc"
};

s32 g_vendor_price_high DATA_SECTION(D_L17_0028C584) = {
#include "data_inc/D_L17_0028C584.inc"
};

u32 D_L17_0028C584_next[] DATA_SECTION(D_L17_0028C584_next) = {
#include "data_inc/D_L17_0028C584_next.inc"
};

char g_path_point_template[112] DATA_SECTION(D_L17_00296F80) = {
#include "data_inc/D_L17_00296F80.inc"
};

char g_path_transform_template[112] DATA_SECTION(D_L17_00296FF0) = {
#include "data_inc/D_L17_00296FF0.inc"
};

s16 **g_trigger_entry_table[26] DATA_SECTION(D_L17_002A0E60) = {
#include "data_inc/D_L17_002A0E60.inc"
};

char g_str_trigger_debug_entry[80] DATA_SECTION(D_L17_002A4140) = {
#include "data_inc/D_L17_002A4140.inc"
};
