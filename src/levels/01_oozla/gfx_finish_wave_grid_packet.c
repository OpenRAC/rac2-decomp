#include "common.h"

/* Incomplete views keep absolute macro accesses; the measured 16-byte template
 * uses small data. The packet cursor is reread between packet-field stores. */
extern u8 * volatile g_water_packet_headers[] __attribute__((sda));
extern u8 *D_L01_001B2CC8_gp __asm__("D_L01_001B2CC8") MACRO_ADDR;
extern u8 g_wave_grid_packet_tail[16] __attribute__((sda));
extern float g_water_context_a[] __attribute__((sda));
extern float g_water_context_b[] __attribute__((sda));
extern float g_water_context_c[] __attribute__((sda));
extern float g_water_context_d[] __attribute__((sda));
extern u8 g_render_scales[];
extern void func_002DA4F8(void);
extern void func_002D96D0(void);
extern void func_00371A70(void);

/* Finishes the water wave drawing: appends the tail quadword, puts back the four render settings
   saved before the water was drawn, and appends a packet that sets the GS fog color. */
void gfx_finish_wave_grid_packet(void)
{
    u8 *render_settings;
    u8 *packet = g_water_packet_headers[0];
    qcopy(packet, g_wave_grid_packet_tail);
    packet += 16;
    g_water_packet_headers[0] = packet;
    {
        float saved_setting_a = g_water_context_a[0], saved_setting_b = g_water_context_b[0];
        float saved_setting_c = g_water_context_c[0], saved_setting_d = g_water_context_d[0];
        render_settings = g_render_scales;
        *(float *)(render_settings + 0x218) = saved_setting_a;
        *(float *)(render_settings + 0x21C) = saved_setting_b;
        *(float *)(render_settings + 0x228) = saved_setting_c;
        *(float *)(render_settings + 0x22C) = saved_setting_d;
    }
    func_002DA4F8();
    func_002D96D0();
    *(u32 *)(g_water_packet_headers[0] + 0) = 0x10000002;
    *(u32 *)(g_water_packet_headers[0] + 4) = 0;
    *(u32 *)(g_water_packet_headers[0] + 8) = 0x11000000;
    *(u32 *)(g_water_packet_headers[0] + 12) = 0x50000002;
    {
        u8 *gif_packet = g_water_packet_headers[0];
        g_water_packet_headers[0] = gif_packet + 16;
        {
            u8 *gif_data = gif_packet + 16;
            *(u64 *)(gif_packet + 0x10) = 0x1000000000008001ULL;
            *(u64 *)(gif_data + 8) = 14;
            *(u64 *)(gif_data + 0x10) = (u64)*(s32 *)(render_settings + 0x230) |
                ((u64)*(s32 *)(render_settings + 0x234) << 8) |
                ((u64)*(s32 *)(render_settings + 0x238) << 16);
            *(u64 *)(gif_data + 0x18) = 0x3D;
            D_L01_001B2CC8_gp = gif_packet + 48;
        }
    }
    func_00371A70();
}
