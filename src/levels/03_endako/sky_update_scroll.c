#include "common.h"
#include "structs/gs_packet.h"
#include "game/render.h"

/* This unit is built with -G8: these bodies reach a global through $gp. */

extern char g_str_sky_scroll_data[];

extern int g_sky_shell_heights_l03 __attribute__((sda));

extern int g_vram_zbuffer_address;

extern int g_sky_scroll_base;


/* Sets up the Endako sky effect each frame and slowly scrolls a texture offset that wraps around at 1.0. */
void sky_update_scroll(void) {
    float *scroll;

    gfx_resident_table_reset();
    g_sky_shell_heights_l03 = (int)g_str_sky_scroll_data;
    gfx_update_all_view_transforms();
    gfx_link_packet_chain();
    VU1_addGSregister(GS_REG_TEST, GS_TEST_ALPHA(96) | GS_FAIL_COLOUR | GS_DEPTH_CLOSER);
    VU1_addGSregister(GS_REG_ZBUF, GS_ZBUF_24(g_vram_zbuffer_address));
    scroll = (float *)(g_sky_scroll_base + 0x74);
    *scroll += 0.011100001f;
    if (*scroll > 1.0f)
        *scroll -= 1.0f;
}
