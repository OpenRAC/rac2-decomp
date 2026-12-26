#include "common.h"
#include "structs/gs_packet.h"
#include "game/render.h"

extern int g_moby_tex_dma_cursor[] __attribute__((sda));
extern int g_moby_tex_reserved_tag[] __attribute__((sda));
extern int g_moby_tex_vram_cursor[1] __attribute__((sda));
extern void upload_used_moby_textures(int);
extern char g_water_vu_program[];
extern unsigned short g_water_vu_data_size[];
extern char g_str_dma_boot_data[];
extern int g_moby_setup_pass_mode[] __attribute__((sda));
extern int g_moby_setup_dma_cursor[] __attribute__((sda));
extern int g_moby_setup_packet_area_end[] __attribute__((sda));
extern int g_moby_setup_upload_base[] __attribute__((sda));
extern int g_moby_setup_reserved_tag[] __attribute__((sda));
extern int g_moby_setup_upload_cursor[] __attribute__((sda));
extern int g_moby_setup_packet_limit[] __attribute__((sda));
extern int g_moby_setup_upload_result[] __attribute__((sda));
extern int g_vram_cursor;
extern int g_vram_frame_base;

/* Splice texture uploads into the DMA chain using NEXT tags. The integer
 * cursor advances before publication while the original tag remains saved.
 */
void DmaMobyTextures(void)
{
    unsigned int *saved;
    int next = g_moby_tex_dma_cursor[0];
    saved = (unsigned int *)next;
    next += 16;
    g_moby_tex_dma_cursor[0] = next;
    ((unsigned int *)g_moby_tex_reserved_tag[0])[0] = 0x20000000;
    ((unsigned int *)g_moby_tex_reserved_tag[0])[1] = (unsigned int)g_moby_tex_dma_cursor[0];
    ((unsigned int *)g_moby_tex_reserved_tag[0])[2] = 0;
    ((unsigned int *)g_moby_tex_reserved_tag[0])[3] = 0;
    upload_used_moby_textures(g_moby_tex_vram_cursor[0]);
    gfx_append_vu1_preset_a();
    ((unsigned int *)g_moby_tex_dma_cursor[0])[0] = 0x20000000;
    ((unsigned int *)g_moby_tex_dma_cursor[0])[1] = (unsigned int)(g_moby_tex_reserved_tag[0] + 16);
    ((unsigned int *)g_moby_tex_dma_cursor[0])[2] = 0;
    ((unsigned int *)g_moby_tex_dma_cursor[0])[3] = 0;
    g_moby_tex_dma_cursor[0] += 16;
    saved[0] = 0x20000000;
    saved[1] = (unsigned int)g_moby_tex_dma_cursor[0];
    saved[2] = 0;
    saved[3] = 0;
}

/* Reserve the moby texture tag and snapshot the render setup cursors. */
void DrawMobysSetup(void)
{
    int p;
    int limit;
    int frame;
    int anim;

    VU1_addDataRef((unsigned int)g_water_vu_program, g_water_vu_data_size[0]);
    g_moby_setup_pass_mode[0] = 6;
    VU0_loadMicroProgram((int)g_str_dma_boot_data);
    VU1_addGSregister(GS_REG_TEST, GS_TEST_ALPHA(96) | GS_FAIL_COLOUR | GS_DEPTH_CLOSER);
    p = g_moby_setup_dma_cursor[0];
    limit = g_moby_setup_packet_area_end[0] + 0xFFFF0000;
    frame = g_vram_frame_base;
    g_moby_setup_reserved_tag[0] = p;
    anim = g_moby_setup_upload_base[0];
    p += 0x10;
    g_vram_cursor = frame;
    g_moby_setup_dma_cursor[0] = p;
    g_moby_setup_packet_limit[0] = limit;
    g_moby_setup_upload_cursor[0] = anim;
    g_moby_setup_upload_result[0] = 0;
}
