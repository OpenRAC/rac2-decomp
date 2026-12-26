#include "common.h"
#include "game/render.h"

/* This unit is built with -G8: these bodies reach a global through $gp. */

extern char g_str_sky_scroll_data[];

extern int g_sky_scroll_value __attribute__((sda));

extern int g_vram_zbuffer_address;

extern int g_sky_scroll_base;


/* Sets up the Endako sky effect each frame and slowly scrolls a texture offset that wraps around at 1.0. */
void sky_update_scroll(void) {
    float *scroll;

    gfx_resident_table_reset();
    g_sky_scroll_value = (int)g_str_sky_scroll_data;
    gfx_update_all_view_transforms();
    gfx_link_packet_chain();
    VU1_addGSregister(0x47, 0x5360B);
    VU1_addGSregister(0x4E, 0x1000000 | (g_vram_zbuffer_address >> 13));
    scroll = (float *)(g_sky_scroll_base + 0x74);
    *scroll += 0.011100001f;
    if (*scroll > 1.0f)
        *scroll -= 1.0f;
}
