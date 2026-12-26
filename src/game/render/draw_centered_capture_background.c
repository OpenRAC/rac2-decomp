#include "common.h"
#include "structs/gs_packet.h"
#include "game/render.h"

extern int *g_dma_packet_cursor;
extern void vu1_add_vif_code(int);

/* Adapted from RAC1 framebuf.c, draw_centered_capture_background (GPL-3.0).
 * Append a centered background as 32-pixel sprite strips. */
/* Draws a background for the centered capture picture, as a row of narrow strips sized to the picture width. */
void DrawCenteredCaptureBackground(int w, int h) {
    int *dmaTag;
    long *packet;
    long *stripCursor;
    int stripCount;
    int i;
    int zero;
    int step;
    int x;
    int y;
    long lo;
    long hi;

    stripCount = w / 32;
    VU1_addGSregister(GS_REG_ALPHA, GS_BLEND_KEEP | GS_BLEND_FIXED(128));
    *(int *)((char *)g_dma_packet_cursor + 0) = (stripCount + 5) | 0x10000000;
    *(int *)((char *)g_dma_packet_cursor + 4) = 0;
    *(int *)((char *)g_dma_packet_cursor + 8) = 0;
    *(int *)((char *)g_dma_packet_cursor + 0xC) = (stripCount + 5) | 0x50000000;
    dmaTag = g_dma_packet_cursor;
    packet = (long *)(dmaTag + 4);
    g_dma_packet_cursor = dmaTag + 4;
    zero = 0;
    packet[zero] = 0x1000000000000001L;
    packet[1] = 0xE;
    packet[2] = 0x32003;
    packet[3] = 0x47;
    packet[4] = 0x2400000000000001L;
    packet[5] = 0x10;
    packet[6] = 0x146;
    packet[7] = 0x80008080L;
    packet[8] = (long)(stripCount | 0x8000) | 0x2400000000000000L;
    packet[9] = 0x44;
    i = zero;
    if (stripCount > zero) {
        lo = (long)(0x8000 - h * 8) << 16;
        x = 0x8000 + -(w * 8);
        stripCursor = (long *)((char *)dmaTag + 0x60);
        y = 0x8200 + -(w * 8);
        hi = (long)(h * 8 + 0x7FF0) << 16;
        do {
            step = 0x200;
            *stripCursor++ = x | lo;
            *stripCursor++ = y | hi;
            y += step;
            x += step;
            i++;
        } while (i < stripCount);
    }
    g_dma_packet_cursor = g_dma_packet_cursor + (stripCount * 4 + 20);
}


/* Adapted from RAC1 framebuf.c, draw_framebuffer_rect (GPL-3.0).
 * Append an alpha-blended rectangle in the centered 12.4 coordinate space. */
/* Draws a see-through colored rectangle on screen at the given corners. */
void DrawFramebufferRect(int x0, int y0, int x1, int y1, int screen_width, int screen_height, unsigned int rgba) {
    long *packet;
    int left_fixed, top_fixed, right_fixed, bottom_fixed;
    int half_width, half_height;

    vu1_add_vif_code(0x13000000);
    VU1_addGSregister(GS_REG_ALPHA, GS_BLEND_MIX_FIXED);
    *(int *)((char *)g_dma_packet_cursor + 0) = DMA_CNT(6);
    *(int *)((char *)g_dma_packet_cursor + 4) = 0;
    *(int *)((char *)g_dma_packet_cursor + 8) = 0;
    *(int *)((char *)g_dma_packet_cursor + 0xC) = VIF_DIRECT(6);
    left_fixed = (x0 << 4) + 0x8000;
    top_fixed = (y0 << 4) + 0x8000;
    right_fixed = (x1 << 4) + 0x8000;
    bottom_fixed = (y1 << 4) + 0x8000;
    half_width = screen_width << 3;
    half_height = screen_height << 3;
    g_dma_packet_cursor += 4;
    packet = (long *)g_dma_packet_cursor;
    *(long *)((char *)packet + 0) = 0x1000000000000001L;
    *(long *)((char *)packet + 8) = 0xE;
    *(long *)((char *)packet + 0x10) = 0x33003;
    *(long *)((char *)packet + 0x18) = 0x47;
    *(long *)((char *)packet + 0x20) = 0x2400000000000001L;
    *(long *)((char *)packet + 0x28) = 0x10;
    *(long *)((char *)packet + 0x30) = 0x106;
    *(long *)((char *)packet + 0x38) = rgba;
    *(long *)((char *)packet + 0x40) = 0x2400000000008001L;
    *(long *)((char *)packet + 0x48) = 0x44;
    {
        long gs_right = right_fixed - half_width;
        long gs_left = left_fixed - half_width;
        long gs_top = top_fixed - half_height;
        long gs_bottom = bottom_fixed - half_height;

        *(long *)((char *)packet + 0x50) = gs_left | (gs_top << 16);
        *(long *)((char *)packet + 0x58) = gs_right | (gs_bottom << 16);
    }
    g_dma_packet_cursor += 0x18;
    VU1_addGSregister(GS_REG_ALPHA, GS_BLEND_MIX | GS_BLEND_FIXED(128));
    vu1_add_vif_code(0x13000000);
}
