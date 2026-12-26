#include "common.h"
#include "structs/gs_packet.h"

/* Adapted from rac1-decomp src/game/draw.c (GPL-3.0). */
extern int g_screen_offset_x[] __attribute__((sda));
extern int g_screen_offset_y[] __attribute__((sda));
extern int g_gs_clip_x_value[] __attribute__((sda));
extern int g_gs_clip_y_value[] __attribute__((sda));
extern int g_cutscene_active_flag, g_cutscene_letterbox_progress;
extern unsigned char g_language_settings[] __attribute__((sda));
typedef union { int *words; char *bytes; int address; } PacketCursor;
extern PacketCursor g_dma_packet_cursor_union;
extern char g_rect_header_giftag[], g_rect_vertex_giftag[];
/* Slides black bars in at the top and bottom of the screen, or back out again. */
void DrawLetterboxBars(void) {
    int h;

    if (g_cutscene_active_flag != 0) {
        if (g_cutscene_letterbox_progress < 52) {
            g_cutscene_letterbox_progress++;
        }
    } else {
        if (g_cutscene_letterbox_progress == 0) {
            return;
        }
        g_cutscene_letterbox_progress--;
    }
    h = g_cutscene_letterbox_progress;
    if (h == 0 || g_language_settings[1]) {
        return;
    }
    h <<= 4;
    g_dma_packet_cursor_union.words[0] = DMA_CNT(7);
    g_dma_packet_cursor_union.words[1] = 0;
    g_dma_packet_cursor_union.words[2] = 0;
    g_dma_packet_cursor_union.words[3] = VIF_DIRECT(7);
    {
        int *base = g_dma_packet_cursor_union.words;
        g_dma_packet_cursor_union.words = base + 4;
        qcopy(g_dma_packet_cursor_union.words, g_rect_header_giftag);
        *(short *)(base + 4) = 0x8001;
    }
    {
        int *base = g_dma_packet_cursor_union.words;
        long *p;
        g_dma_packet_cursor_union.words = base + 4;
        p = (long *)g_dma_packet_cursor_union.words;
        p[0] = 0x104;
        p[1] = 0x80000000;
    }
    {
        int *base = g_dma_packet_cursor_union.words;
        g_dma_packet_cursor_union.words = base + 4;
        qcopy(g_dma_packet_cursor_union.words, g_rect_vertex_giftag);
        *(short *)(base + 4) = 0x8008;
    }
    {
        int *base = g_dma_packet_cursor_union.words;
        long *p;
        g_dma_packet_cursor_union.words = base + 4;
        p = (long *)g_dma_packet_cursor_union.words;
        p[0] = g_screen_offset_x[0] | ((long)g_screen_offset_y[0] << 16) | ((long)0xFFFFF3 << 32);
        p[1] = g_screen_offset_x[0] | ((long)(g_screen_offset_y[0] + h) << 16) | ((long)0xFFFFF3 << 32);
        p[2] = g_gs_clip_x_value[0] | ((long)g_screen_offset_y[0] << 16) | ((long)0xFFFFF3 << 32);
        p[3] = g_gs_clip_x_value[0] | ((long)(g_screen_offset_y[0] + h) << 16) | ((long)0xFFFFF3 << 32);
        p[4] = g_gs_clip_x_value[0] | ((long)g_gs_clip_y_value[0] << 16) | ((long)0xFFFFF3 << 32);
        p[5] = g_gs_clip_x_value[0] | ((long)(g_gs_clip_y_value[0] - h) << 16) | ((long)0xFFFFF3 << 32);
        p[6] = g_screen_offset_x[0] | ((long)g_gs_clip_y_value[0] << 16) | ((long)0xFFFFF3 << 32);
        p[7] = g_screen_offset_x[0] | ((long)(g_gs_clip_y_value[0] - h) << 16) | ((long)0xFFFFF3 << 32);
    }
    g_dma_packet_cursor_union.words = (int *)((char *)g_dma_packet_cursor_union.words + 0x40);
}
