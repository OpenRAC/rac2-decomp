/* The boot executable: objects of its data section, by address (tools/data_in_c.py). */
#include "data.h"

char g_hud_screen_default[244] DATA_SECTION(D_PAL_0025BF30) = {
#include "data_inc/D_PAL_0025BF30.inc"
};

char g_ui_object_data[104] DATA_SECTION(D_PAL_00261330) = {
#include "data_inc/D_PAL_00261330.inc"
};
