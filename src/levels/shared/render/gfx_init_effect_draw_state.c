#include "common.h"
#include "structs/gs_packet.h"
#include "game/render.h"


/* per level: the pointer handed to the first setter and the $gp slot it lands in */
extern int g_sky_heights_active __attribute__((sda));
extern char g_sky_heights_source[];

extern int g_vram_zbuffer_address __attribute__((sda));

/* Sets up the drawing state for effects by running three setup routines and writing two graphics chip registers. */
void gfx_init_effect_draw_state(void)
{
    gfx_resident_table_reset();
    g_sky_heights_active = (int)g_sky_heights_source;
    gfx_update_all_view_transforms();
    gfx_link_packet_chain();
    VU1_addGSregister(GS_REG_TEST, GS_TEST_ALPHA(96) | GS_FAIL_COLOUR | GS_DEPTH_CLOSER);
    VU1_addGSregister(GS_REG_ZBUF, GS_ZBUF_24(g_vram_zbuffer_address));
}
