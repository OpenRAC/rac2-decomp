/* Level 07: objects of its data section, by address (tools/data_in_c.py). */
#include "data.h"

f32 g_followed_points_matrix[] DATA_SECTION(D_L07_0027E8C0) = {
#include "data_inc/D_L07_0027E8C0.inc"
};

f32 g_glow_disc_quad_points[8][4] DATA_SECTION(D_L07_0029F5B0) = {
#include "data_inc/D_L07_0029F5B0.inc"
};

f32 g_path_points[3][18][4] DATA_SECTION(D_L07_002A0100) = {
#include "data_inc/D_L07_002A0100.inc"
};

u32 D_L07_002A0100_next[] DATA_SECTION(D_L07_002A0100_next) = {
#include "data_inc/D_L07_002A0100_next.inc"
};

void *D_L07_002A3380[8] DATA_SECTION(D_L07_002A3380) = {
#include "data_inc/D_L07_002A3380.inc"
};
