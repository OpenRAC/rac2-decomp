#include "common.h"
#include "structs/gs_packet.h"
#include "game/render.h"

extern char g_str_sky_scroll_data[];
extern int g_sky_shell_heights_l03 __attribute__((sda));
extern int g_vram_zbuffer_address;
extern int g_sky_scroll_base;

/* Sets up the Endako sky each frame: resets the tables, links the view transforms and packets, and scrolls the sky. (PAL: 50 Hz scroll speed) */
void sky_update_scroll_pal(void) {
    float *scroll;

    gfx_resident_table_reset();
    g_sky_shell_heights_l03 = (int)g_str_sky_scroll_data;
    gfx_update_all_view_transforms();
    gfx_link_packet_chain();
    VU1_addGSregister(GS_REG_TEST, GS_TEST_ALPHA(96) | GS_FAIL_COLOUR | GS_DEPTH_CLOSER);
    VU1_addGSregister(GS_REG_ZBUF, GS_ZBUF_24(g_vram_zbuffer_address));
    scroll = (float *)(g_sky_scroll_base + 0x74);
    *scroll += 0.013320001f;
    if (*scroll > 1.0f)
        *scroll -= 1.0f;
}
