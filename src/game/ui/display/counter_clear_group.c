typedef unsigned int u32;
#include "include_asm.h"
#include "names.h"

/* Measured partial layouts; original type and game roles are unknown. */

extern u32 g_counter_group_word_00;

extern u32 g_counter_group_word_01;

extern u32 g_counter_group_word_04;

extern u32 g_counter_group_word_05;

extern u32 g_counter_group_word_06;

extern u32 g_counter_group_word_07;

extern u32 g_counter_group_word_08;

extern u32 g_counter_group_word_09;

extern u32 g_counter_group_word_10;

extern u32 g_counter_group_word_11;

extern u32 g_counter_group_word_02;

extern u32 g_counter_group_word_03;

extern u32 g_counter_group_word_12 __attribute__((sda));

extern u32 g_counter_group_word_13 __attribute__((sda));

extern u32 g_counter_group_word_14 __attribute__((sda));

extern u32 g_counter_group_word_15;

/* Sets a group of counters and flags to zero. */
void counter_clear_group(void)
{
    g_counter_group_word_00 = 0;
    g_counter_group_word_01 = 0;
    g_counter_group_word_04 = 0;
    g_counter_group_word_05 = 0;
    g_counter_group_word_06 = 0;
    g_counter_group_word_07 = 0;
    g_counter_group_word_08 = 0;
    g_counter_group_word_09 = 0;
    g_counter_group_word_12 = 0;
    g_counter_group_word_13 = 0;
    g_counter_group_word_14 = 0;
    g_counter_group_word_10 = 0;
    g_counter_group_word_11 = 0;
    g_counter_group_word_02 = 0;
    g_counter_group_word_03 = 0;
    g_counter_group_word_15 = 0;
}

extern char *g_dma_packet_cursor __attribute__((sda));
extern char *g_clear_color_packet_cursor;
extern char g_gfx_clear_color_packet[];
extern char g_gs_draw_env_regs[];
extern char g_view_params[];
extern void VU1_addGSregister(unsigned int, unsigned long);

/* Appends two DMA packets to the draw list, the second being the drawing environment registers,
   then sets the GS fog color from the view parameters. */
void gfx_write_clear_color_packets(void)
{
    unsigned long fog_color;
    *(int *)(g_clear_color_packet_cursor + 0) = 0x30000013;
    *(char **)(g_clear_color_packet_cursor + 4) = g_gfx_clear_color_packet;
    *(int *)(g_clear_color_packet_cursor + 8) = 0;
    *(int *)(g_clear_color_packet_cursor + 0xC) = 0x50000013;
    {
        char *cursor = g_clear_color_packet_cursor;
        g_clear_color_packet_cursor = cursor + 16;
        *(int *)(cursor + 0x10) = 0x3000000B;
    }
    *(char **)(g_clear_color_packet_cursor + 4) = g_gs_draw_env_regs;
    *(int *)(g_clear_color_packet_cursor + 8) = 0;
    *(int *)(g_clear_color_packet_cursor + 0xC) = 0x5000000B;
    {
        char *view = g_view_params;
        int red = *(int *)(view + 0x230);
        int green = *(int *)(view + 0x234);
        int blue = *(int *)(view + 0x238);
        fog_color = (unsigned long)red | ((unsigned long)green << 8) | ((unsigned long)blue << 16);
    }
    g_dma_packet_cursor = g_clear_color_packet_cursor + 16;
    VU1_addGSregister(0x3D, fog_color);
}
