/* The boot executable: objects of its vutext section, by address (tools/data_in_c.py). */
#include "data.h"

char g_str_dma_boot_data[2656] DATA_SECTION(D_00100080) = {
#include "data_inc/D_00100080.inc"
};

char g_gfx_dma_chain_buffer[57088] DATA_SECTION(D_00100AE0) = {
#include "data_inc/D_00100AE0.inc"
};

char g_iop_send_dma_block[832] DATA_SECTION(D_0010E9E0) = {
#include "data_inc/D_0010E9E0.inc"
};

u16 g_font_vu_state_size DATA_SECTION(D_0010ED20) = {
#include "data_inc/D_0010ED20.inc"
};

s16 D_0010ED20_next DATA_SECTION(D_0010ED20_next) = {
#include "data_inc/D_0010ED20_next.inc"
};

char g_font_vu_program[4736] DATA_SECTION(D_0010ED30) = {
#include "data_inc/D_0010ED30.inc"
};

u16 g_water_vu_data_size DATA_SECTION(D_0010FFB0) = {
#include "data_inc/D_0010FFB0.inc"
};

s16 D_0010FFB0_next DATA_SECTION(D_0010FFB0_next) = {
#include "data_inc/D_0010FFB0_next.inc"
};

char g_water_vu_program[21024] DATA_SECTION(D_0010FFC0) = {
#include "data_inc/D_0010FFC0.inc"
};
