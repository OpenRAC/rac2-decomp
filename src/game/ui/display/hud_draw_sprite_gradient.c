#include "common.h"
#include "structs/hud.h"
#include "structs/gs_packet.h"
extern HudFrame *g_hud_frames;
extern HudTexture *g_hud_images;
extern union PacketCursor g_dma_packet_cursor;
extern char g_hud_gradient_packet[];
extern char *g_hud_gradient_packet_body MACRO_ADDR;
extern int g_screen_offset_x, g_screen_offset_y, g_hud_z;
extern u64 GetFrameTexture(int);
/* Draws a picture on the screen with a different colour at each corner. */
void hud_draw_sprite_gradient(int texture, int x, int y, int width, int height, int *colors)
{
    HudFrame *frame = (HudFrame *)((texture << 2) + (u32)g_hud_frames);
    HudTexture *image = &g_hud_images[frame->image];
    int tex_width = 1 << image->width_log2;
    int tex_height = 1 << image->height_log2;
    char *old_cursor, *packet;
    u64 texture_word;
    g_dma_packet_cursor.tag->tag = DMA_CNT(8);
    g_dma_packet_cursor.tag->addr = 0;
    g_dma_packet_cursor.tag->vif0 = 0;
    g_dma_packet_cursor.tag->vif1 = VIF_DIRECT(8);
    old_cursor = g_dma_packet_cursor.bytes;
    g_dma_packet_cursor.bytes = old_cursor + 16;
    qcopy(g_dma_packet_cursor.bytes, g_hud_gradient_packet);
    packet = old_cursor + 32;
    g_hud_gradient_packet_body = packet;
    texture_word = GetFrameTexture(texture);
    GS_VALUE(packet, 0) = texture_word;
    GS_VALUE(packet, 1) = GS_PRIM_TRIANGLE_STRIP | GS_PRIM_SMOOTH | GS_PRIM_TEXTURE | GS_PRIM_BLEND | GS_PRIM_UV;
    GS_VALUE(packet, 2) = colors[0];
    GS_VALUE(packet, 3) = 0;
    GS_VALUE(packet, 4) = GS_XYZ((x << 4) + g_screen_offset_x - 8, (y << 4) + g_screen_offset_y - 8, g_hud_z);
    GS_VALUE(packet, 5) = colors[1];
    GS_VALUE(packet, 6) = tex_width << 4;
    GS_VALUE(packet, 7) = GS_XYZ(((x + width) << 4) + g_screen_offset_x - 8, (y << 4) + g_screen_offset_y - 8, g_hud_z);
    GS_VALUE(packet, 8) = colors[2];
    GS_VALUE(packet, 9) = tex_height << 20;
    GS_VALUE(packet, 10) = GS_XYZ((x << 4) + g_screen_offset_x - 8, ((y + height) << 4) + g_screen_offset_y - 8, g_hud_z);
    GS_VALUE(packet, 11) = colors[3];
    GS_VALUE(packet, 12) = (tex_height << 20) + (tex_width << 4);
    GS_VALUE(packet, 13) = GS_XYZ(((x + width) << 4) + g_screen_offset_x - 8, ((y + height) << 4) + g_screen_offset_y - 8, g_hud_z);
    g_dma_packet_cursor.addr += 0x70;
}
