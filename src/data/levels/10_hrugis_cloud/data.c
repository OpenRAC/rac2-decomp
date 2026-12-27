/* Level 10: objects of its data section, by address (tools/data_in_c.py). */
#include "data.h"

u8 g_scene_target_data[32] DATA_SECTION(D_L10_00296E90) = {
#include "data_inc/D_L10_00296E90.inc"
};

u8 g_scene_marker_dest[80] DATA_SECTION(D_L10_00296EB0) = {
#include "data_inc/D_L10_00296EB0.inc"
};

u8 g_scene_spark_table[96] DATA_SECTION(D_L10_00296F00) = {
#include "data_inc/D_L10_00296F00.inc"
};

s16 **g_zone_trigger_lists[28] DATA_SECTION(D_L10_002BA740) = {
#include "data_inc/D_L10_002BA740.inc"
};

char g_cloud_start_points[80] DATA_SECTION(D_L10_002BABF0) = {
#include "data_inc/D_L10_002BABF0.inc"
};

char g_cloud_path_points[80] DATA_SECTION(D_L10_002BAC40) = {
#include "data_inc/D_L10_002BAC40.inc"
};

char g_str_zone_trigger_debug_l10[80] DATA_SECTION(D_L10_002BDBB0) = {
#include "data_inc/D_L10_002BDBB0.inc"
};
