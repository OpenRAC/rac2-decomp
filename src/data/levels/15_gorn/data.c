/* Level 15: objects of its data section, by address (tools/data_in_c.py). */
#include "data.h"

f32 g_effect_row_table[3][8] DATA_SECTION(D_L15_00293010) = {
#include "data_inc/D_L15_00293010.inc"
};

s16 **g_trigger_pickup_table[28] DATA_SECTION(D_L15_002B6840) = {
#include "data_inc/D_L15_002B6840.inc"
};

char g_ship_route_points[96] DATA_SECTION(D_L15_002B6CF0) = {
#include "data_inc/D_L15_002B6CF0.inc"
};

RenderVec g_backdrop_vertex_table[121] DATA_SECTION(D_L15_002B6D50) = {
#include "data_inc/D_L15_002B6D50.inc"
};

GornCorner g_backdrop_corner_table[100][4] DATA_SECTION(D_L15_002B74E0) = {
#include "data_inc/D_L15_002B74E0.inc"
};

f32 g_backdrop_uv_table[265][2] DATA_SECTION(D_L15_002B7E40) = {
#include "data_inc/D_L15_002B7E40.inc"
};

u32 g_backdrop_color_table[402] DATA_SECTION(D_L15_002B8688) = {
#include "data_inc/D_L15_002B8688.inc"
};

char g_str_pickup_debug[80] DATA_SECTION(D_L15_002BBCB0) = {
#include "data_inc/D_L15_002BBCB0.inc"
};
