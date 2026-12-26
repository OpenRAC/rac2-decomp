#include "common.h"
#include "enums/level.h"
#include "structs/gs_packet.h"
#include "game/render.h"

extern void gfx_update_sky_shell_heights(void);
extern float g_sky_shell_heights_2[];
extern float *g_sky_shell_heights __attribute__((sda));
extern int g_current_map_index;
extern int g_vram_zbuffer_address;

/* Sets up level drawing: picks one of two set-up paths by level number and writes two graphics settings. */
void draw_sky(void)
{
    gfx_resident_table_reset();
    g_sky_shell_heights = g_sky_shell_heights_2;
    if (g_current_map_index == LEVEL_ARANOS_TUTORIAL)
        gfx_update_sky_shell_heights();
    else
        gfx_update_all_view_transforms();
    gfx_link_packet_chain();
    VU1_addGSregister(GS_REG_TEST, GS_TEST_ALPHA(96) | GS_FAIL_COLOUR | GS_DEPTH_CLOSER);
    VU1_addGSregister(GS_REG_ZBUF, GS_ZBUF_24(g_vram_zbuffer_address));
}
