#include "common.h"
#include "game/render.h"
#include "game/gameplay.h"
#include "game/text.h"

extern unsigned char *g_dma_packet_cursor __attribute__((sda));
extern unsigned char g_qcopy_source_block[];

/* gfx_append_splash_packet_pal, PAL's own function, built like vu1_add_vif_code: appends a packet header for
   three quadwords to the buffer at g_dma_packet_cursor, the quadword at g_qcopy_source_block, and four doublewords.
   g_qcopy_source_block is PAL's own name: v1.01's g_vu1_preset_a_packet is another object, which gfx_append_vu1_preset_a
   reads from elsewhere in PAL.
   -G0 as gfx_append_vif_unpack_data: g_dma_packet_cursor is loaded absolutely, and the store in the return's delay
   slot takes the assembler's $gp form. */
void gfx_append_splash_packet_pal(void)
{
    unsigned char *p;

    *(unsigned int *)(g_dma_packet_cursor + 0) = 0x10000003u;
    *(unsigned int *)(g_dma_packet_cursor + 4) = 0;
    *(unsigned int *)(g_dma_packet_cursor + 8) = 0;
    *(unsigned int *)(g_dma_packet_cursor + 0xC) = 0x50000003u;
    g_dma_packet_cursor += 16;
    p = g_dma_packet_cursor;
    qcopy(p, g_qcopy_source_block);
    p += 16;
    g_dma_packet_cursor = p;
    *(unsigned long long *)(p + 0) = 0x101;
    *(unsigned long long *)(p + 8) = 0x80000000u;
    *(unsigned long long *)(p + 16) = 0x8FE86FF8u;
    *(unsigned long long *)(p + 24) = 0x8FE88FF8u;
    g_dma_packet_cursor += 32;
}

typedef struct { char prefix[20]; int *data; } SplashState;
extern char g_loader_memory[];
extern int g_vram_display_address[] __attribute__((sda));
extern int fast_decompress_pal(int, void *);
extern int sceGsSyncV(int);
extern void gfx_remove_dma_handlers(void);

/* ShowSplashImage_pal, the PAL copy of ShowSplashImage: the same C with three more calls before the
   image draw (SetBackgroundColor, gfx_append_draw_list_header, gfx_append_draw_list_buffer_tag) and gfx_append_splash_packet_pal() before the
   second FlushCache(0). Draws the loaded splash image over 65 frames, fading its alpha from
   128 to 0. */
void ShowSplashImage_pal(int image_src)
{
    int *data;
    int count;

    fast_decompress_pal(image_src, ((SplashState *)g_loader_memory)->data);
    FlushCache(0);
    for (count = 0x80; count >= 0; count -= 2) {
        gfx_reset_packet_buffer();
        SetBackgroundColor(0, 0, 0);
        gfx_append_draw_list_header();
        gfx_append_draw_list_buffer_tag(0);
        data = ((SplashState *)g_loader_memory)->data;
        tex_upload_blocks_return_setup(data + 4, g_vram_display_address[0], data[0], data[1]);
        gfx_write_clear_color_packets();
        gfx_set_clear_color_packet(0, 0, 0, count);
        PutDrawBufferSmall();
        gfx_queue_second_strip_packet();
        gfx_append_splash_packet_pal();
        FlushCache(0);
        SubmitBufferedDmaChain();
        gfx_wait_for_dma_status_bits(1);
        gfx_wait_paths_idle(0, 0);
        sceGsSyncV(0);
    }
}

/* gfx_draw_splash_screen_frame_pal, the PAL copy of gfx_draw_splash_screen_frame: the same C with one more call,
   gfx_append_splash_packet_pal(), before the second FlushCache(0). */

void gfx_draw_splash_screen_frame_pal(int image_src)
{
    char *state = g_loader_memory;
    int *data;
    fast_decompress_pal(image_src, *(void **)(state + 0x14));
    FlushCache(0);
    gfx_reset_packet_buffer();
    gfx_install_dma_handlers();
    SetBackgroundColor(0, 0, 0);
    gfx_append_draw_list_header();
    gfx_append_draw_list_buffer_tag(0);
    data = *(int **)(state + 0x14);
    tex_upload_blocks_return_setup(data + 4, g_vram_display_address[0], data[0], data[1]);
    gfx_write_clear_color_packets();
    PutDrawBufferSmall();
    gfx_queue_second_strip_packet();
    gfx_append_splash_packet_pal();
    FlushCache(0);
    SubmitBufferedDmaChain();
    gfx_wait_for_dma_status_bits(1);
    gfx_wait_paths_idle(0, 0);
    sceGsSyncV(0);
    gfx_remove_dma_handlers();
}
