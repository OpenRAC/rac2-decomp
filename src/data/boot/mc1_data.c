/* The boot executable: objects of its mc1_data section, by address (tools/data_in_c.py). */
#include "data.h"

char g_splash_screen_buffer_a[] DATA_SECTION(D_01806380) = {
#include "data_inc/D_01806380.inc"
};

char g_splash_screen_buffer_b[] DATA_SECTION(D_0180DA80) = {
#include "data_inc/D_0180DA80.inc"
};

u16 section_mc1_data_next[] DATA_SECTION(section_mc1_data_next) = {
#include "data_inc/section_mc1_data_next.inc"
};

u8 section_mc1_data_2_next[] DATA_SECTION(section_mc1_data_2_next) = {
#include "data_inc/section_mc1_data_2_next.inc"
};
