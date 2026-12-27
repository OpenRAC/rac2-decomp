#include "common.h"
#include "structs/draw.h"
#include "structs/gs_packet.h"
#include "game/render.h"

/* Fade sequence follows rac1-decomp src/game/draw.c (GPL-3.0). */
typedef union { int *words; char *bytes; int address; } PacketCursor;

extern int sceGsSyncV(int);
extern int g_play_frame_count;
extern int g_frame_counter_3_gp SDATA(D_001B1598);
extern PacketCursor g_dma_packet_cursor;
extern char g_gfx_clear_packet_b[];

/* Fades the screen to black over the given number of frames. */
void FadeToBlack(int frames)
{
    int i;

    VU1_syncChain(CHAIN_END);
    sceGsSyncV(0);
    g_frame_counter_3_gp = g_play_frame_count + 1;
    VU1_initChain();
    i = frames - 1;
    if (i >= 0) {
        do {
            int q;

            gfx_append_draw_list_header();
            clear_large_picture(1);
            PutDrawBufferSmall();
            VU1_addGSregister(GS_REG_ALPHA, GS_BLEND_MIX | GS_BLEND_FIXED(128));
            q = (i << 7) / (i + 1);
            i--;
            VU1_addGSregister(GS_REG_RGBAQ, (unsigned long)(128 - q) << 24);
            g_dma_packet_cursor.words[0] = DMA_REF(20);
            g_dma_packet_cursor.words[1] = (int)g_gfx_clear_packet_b;
            g_dma_packet_cursor.words[2] = 0;
            g_dma_packet_cursor.words[3] = VIF_DIRECT(20);
            g_dma_packet_cursor.words += 4;
            VU1_syncChain(CHAIN_END);
            sceGsSyncV(0);
            g_frame_counter_3_gp = g_play_frame_count + 1;
            VU1_sendChain();
            VU1_swapChain();
        } while (i >= 0);
    }
    VU1_syncChain(CHAIN_END);
    sceGsSyncV(0);
    g_frame_counter_3_gp = g_play_frame_count + 1;
    VU1_initChain();
    gfx_append_draw_list_header();
    clear_large_picture(1);
}
