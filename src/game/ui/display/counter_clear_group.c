#include "common.h"
#include "globals/view_params.h"
#include "structs/gs_packet.h"
#include "game/render.h"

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
extern union PacketCursor g_clear_color_packet_cursor;
extern char g_gfx_clear_color_packet[];
extern char g_gs_draw_env_regs[];
extern ViewParams g_view_params;

/* Appends two DMA packets to the draw list, the second being the drawing environment registers,
   then sets the GS fog color from the view parameters. */
void ResetGsRegisters(void)
{
    unsigned long fog_color;
    g_clear_color_packet_cursor.tag->tag = DMA_REF(19);
    *(char **)(g_clear_color_packet_cursor.bytes + 4) = g_gfx_clear_color_packet;
    g_clear_color_packet_cursor.tag->vif0 = 0;
    g_clear_color_packet_cursor.tag->vif1 = VIF_DIRECT(19);
    {
        char *cursor = g_clear_color_packet_cursor.bytes;
        g_clear_color_packet_cursor.bytes = cursor + 16;
        *(int *)(cursor + 0x10) = DMA_REF(11);
    }
    *(char **)(g_clear_color_packet_cursor.bytes + 4) = g_gs_draw_env_regs;
    g_clear_color_packet_cursor.tag->vif0 = 0;
    g_clear_color_packet_cursor.tag->vif1 = VIF_DIRECT(11);
    {
        ViewParams *view = &g_view_params;
        int red = view->fog_r;
        int green = view->fog_g;
        int blue = view->fog_b;
        fog_color = (unsigned long)red | ((unsigned long)green << 8) | ((unsigned long)blue << 16);
    }
    g_dma_packet_cursor = g_clear_color_packet_cursor.bytes + 16;
    VU1_addGSregister(GS_REG_FOGCOL, fog_color);
}
