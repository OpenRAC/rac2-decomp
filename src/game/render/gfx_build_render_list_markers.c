#include "common.h"
#include "game/render.h"

extern char *g_render_list_head;
extern char *g_dma_packet_cursor_l00;
extern int g_render_list_max_chain_size;
extern int g_vram_cursor __attribute__((sda));
extern char g_str_render_list_marker[];

extern void ComputeTfragTextureUsage(void);
extern int BuildTfragTextureDma(int);
extern void STUB_printf(const char *, ...);

/* Adds an empty marker to the render list, runs the main render passes, records how big the list got, and links the markers together. */
void gfx_build_render_list_markers(void)
{
    char *oldHead;
    char *oldTail;
    int chainSize;

    oldHead = g_render_list_head;
    oldTail = g_dma_packet_cursor_l00;
    g_dma_packet_cursor_l00 = oldTail + 16;
    *(int *)oldHead = 0x20000000;
    *(char **)(g_render_list_head + 4) = g_dma_packet_cursor_l00;
    *(int *)(g_render_list_head + 8) = 0;
    *(int *)(g_render_list_head + 0xC) = 0;
    ComputeTfragTextureUsage();
    chainSize = BuildTfragTextureDma(g_vram_cursor);
    gfx_append_vu1_preset_a();
    if (0x400000 < chainSize) {
        STUB_printf(g_str_render_list_marker);
    }
    if (g_render_list_max_chain_size < chainSize) {
        g_render_list_max_chain_size = chainSize;
    }

    *(int *)g_dma_packet_cursor_l00 = 0x20000000;
    *(char **)(g_dma_packet_cursor_l00 + 4) = g_render_list_head + 16;
    *(int *)(g_dma_packet_cursor_l00 + 8) = 0;
    *(int *)(g_dma_packet_cursor_l00 + 0xC) = 0;
    g_dma_packet_cursor_l00 = g_dma_packet_cursor_l00 + 16;
    *(int *)oldTail = 0x20000000;
    *(char **)(oldTail + 4) = g_dma_packet_cursor_l00;
    *(int *)(oldTail + 8) = 0;
    *(int *)(oldTail + 0xC) = 0;
}
