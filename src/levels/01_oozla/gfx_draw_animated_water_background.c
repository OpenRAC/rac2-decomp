#include "common.h"
#include "structs/gs_packet.h"
#include "globals/view_params.h"
#include "game/render.h"
#include "game/gameplay.h"
#include "vector_math.h"
#include "game/math.h"
/* gfx_draw_animated_water_background needs -G16 small data, quadword copies and -g line labels
 * (the nop pairs before both div.s); -frac2-hazard-labels keeps the second
 * division guard's label on its padding.  The frame entries are block-local,
 * so local allocation ties them to their index chains. */
#include "structs/camera.h"
#include "structs/vector.h"

extern ViewParams g_view_params_l01;
typedef struct { u8 prefix[8]; u16 first, second; u32 other; } FrameEntry;
extern FrameEntry g_water_frame_entries[];
extern unsigned char g_water_packet_header[], g_water_packet_template[], g_water_background_data[];
extern unsigned char g_water_background_template[];
extern unsigned char g_water_bg_gif_tag_data_b[] SDATA(D_L01_001B0270);
extern unsigned char g_water_bg_gif_tag_data_a[] SDATA(D_L01_001B0240);
/* The camera position follows its view matrix by 0x100, as in RAC1 CameraSystem. */
extern CameraSystem g_camera_l01;
extern unsigned char *g_effect_texture_data_l01;
extern unsigned char *g_dma_packet_cursor_l01[] __attribute__((sda));
extern int g_water_mode_table[] __attribute__((sda));
extern int g_level_frame_count_l01, g_water_draw_mode;
extern float g_water_context_a, g_water_context_b, g_water_context_c;
extern float g_water_context_d __attribute__((sda));
extern float g_water_bg_context_float_a __attribute__((sda)), g_water_bg_context_float_b __attribute__((sda));
extern float g_water_bg_context_float_c __attribute__((sda)), g_water_bg_context_float_d __attribute__((sda));
extern int g_water_bg_color_red __attribute__((sda)), g_water_bg_color_green __attribute__((sda)), g_water_bg_color_blue __attribute__((sda));
extern int g_water_bg_packet_value __attribute__((sda)), g_water_bg_interval_a __attribute__((sda)), g_water_bg_frame_base_a __attribute__((sda));
extern int g_water_bg_frame_count_a __attribute__((sda)), g_water_bg_interval_b __attribute__((sda)), g_water_bg_frame_base_b __attribute__((sda));
extern int g_water_bg_frame_count_b __attribute__((sda));
extern unsigned char *g_water_bg_packet_ptr __attribute__((sda)), *g_water_bg_palette_ptr __attribute__((sda));
extern VecQuad g_water_bg_header_a __attribute__((sda)), g_water_bg_header_b __attribute__((sda));
extern unsigned char g_water_bg_packet_data[] SDATA(D_L01_001B0300);
extern int g_vram_cursor;
extern unsigned short g_moby_vu_program_size[];
extern unsigned char g_moby_vu_program[];
extern void oozla_run_asm_routine(unsigned char *, unsigned char *, unsigned char *, unsigned char *, unsigned char *, int, float);
/* Builds the draw commands for the animated background water: it blends between two animation frames and adds the camera matrix. */
void gfx_draw_animated_water_background(void)
{
    float matrix[16] __attribute__((aligned(16)));
    unsigned char *packet;
    ViewParams *context = &g_view_params_l01;
    int mode = g_water_mode_table[0];
    g_water_context_a = context->fog_near;
    g_water_context_b = context->fog_far;
    g_water_context_c = context->fog_near_value;
    g_water_context_d = context->fog_far_value;
    if (mode != 1) {
        context->fog_near = g_water_bg_context_float_a;
        context->fog_far = g_water_bg_context_float_b;
        context->fog_near_value = g_water_bg_context_float_c;
        context->fog_far_value = g_water_bg_context_float_d;
    }
    UpdateViewContext();
    update_camera_view_matrices();
    {
        u8 *header = g_dma_packet_cursor_l01[0];
        qcopy(header, &g_water_bg_header_a);
        packet = header + 0x10;
    }
    g_dma_packet_cursor_l01[0] = packet;
    mem_copy_aligned(packet, g_water_packet_header, 0xa0);
    g_dma_packet_cursor_l01[0] += 0xa0;
    GS_VALUE(packet, 4) = ((u64)g_water_bg_packet_value << 32) | 100;
    GS_VALUE(packet, 6) = (u64)((g_vram_cursor >> 8) | 0x18100000) | 0x580000000UL;
    GS_VALUE(packet, 8) = (s32)((u32)g_water_bg_color_red | ((u32)g_water_bg_color_green << 8) | ((u32)g_water_bg_color_blue << 16));
    if (g_water_mode_table[0] == 1)
        GS_VALUE(packet, 8) = (s32)((u32)context->fog_r | ((u32)context->fog_g << 8) | ((u32)context->fog_b << 16));
    GS_VALUE(packet, 10) = ((u64)((long)g_vram_cursor >> 8) << 32) | 0x1000000000000UL;
    GS_VALUE(packet, 18) = 0x5360a;
    if (g_water_bg_packet_value < 97) GS_VALUE(packet, 18) = 0x5370b;
    {
        FrameEntry *entry0, *entry1;
        int frame;
        float fraction;
        int ticks = g_level_frame_count_l01;
        int interval = g_water_bg_interval_a;
        fraction = (float)ticks / (float)interval;
        frame = ticks / interval;
        fraction -= (float)frame;
        entry0 = g_water_frame_entries + (g_water_bg_frame_base_a + frame % g_water_bg_frame_count_a);
        entry1 = g_water_frame_entries + (g_water_bg_frame_base_a + (frame + 1) % g_water_bg_frame_count_a);
        {
            /* Each entry's second index is read before its first. */
            u16 idx1 = entry0->second;
            u16 idx0 = entry0->first;
            u16 idx3 = entry1->second;
            u16 idx2 = entry1->first;
            u8 *src0 = g_effect_texture_data_l01 + idx0 * 16;
            u8 *src1 = g_effect_texture_data_l01 + idx1 * 16;
            u8 *src2 = g_effect_texture_data_l01 + idx2 * 16;
            u8 *src3 = g_effect_texture_data_l01 + idx3 * 16;
            GS_VALUE(g_water_bg_packet_ptr, 0) = 0x800000000000400UL;
            GS_VALUE(g_water_bg_packet_ptr, 1) = 0;
            oozla_run_asm_routine(g_water_bg_packet_ptr + 0x10, src0, src1, src2, src3, 4096, fraction);
        }
    }
    {
        FrameEntry *entry0, *entry1;
        int frame;
        float fraction;
        int ticks = g_level_frame_count_l01;
        int interval = g_water_bg_interval_b;
        g_vram_cursor += 0x4000;
        fraction = (float)ticks / (float)interval;
        frame = ticks / interval;
        fraction -= (float)frame;
        entry0 = g_water_frame_entries + (g_water_bg_frame_base_b + frame % g_water_bg_frame_count_b);
        entry1 = g_water_frame_entries + (g_water_bg_frame_base_b + (frame + 1) % g_water_bg_frame_count_b);
        {
            /* Each entry's second index is read before its first. */
            u16 idx1 = entry0->second;
            u16 idx0 = entry0->first;
            u16 idx3 = entry1->second;
            u16 idx2 = entry1->first;
            u8 *src0 = g_effect_texture_data_l01 + idx0 * 16;
            u8 *src1 = g_effect_texture_data_l01 + idx1 * 16;
            u8 *src2 = g_effect_texture_data_l01 + idx2 * 16;
            u8 *src3 = g_effect_texture_data_l01 + idx3 * 16;
            GS_VALUE(g_water_bg_packet_ptr, 0) = 0x800000000000400UL;
            GS_VALUE(g_water_bg_packet_ptr, 1) = 0;
            oozla_run_asm_routine(g_water_bg_palette_ptr, src0, src1, src2, src3, 4096, fraction);
        }
    }
    {
        u8 *header = g_dma_packet_cursor_l01[0];
        qcopy(header, &g_water_bg_header_b);
        *(unsigned char **)(header + 4) = g_water_bg_packet_ptr;
    }
    g_dma_packet_cursor_l01[0] += 0x10;
    FastMemCopy(g_dma_packet_cursor_l01[0], g_water_bg_packet_data, 0x30);
    g_dma_packet_cursor_l01[0] += 0x30;
    if (g_water_draw_mode != 6) {
        VU1_addDataRef((unsigned int)g_moby_vu_program, g_moby_vu_program_size[0]);
        g_water_draw_mode = 6;
    }
    packet = g_dma_packet_cursor_l01[0];
    {
        unsigned char *tmpl = g_water_packet_template;
        *(unsigned char **)(tmpl + 4) = g_water_background_data;
        FastMemCopy(packet, tmpl, 0x50);
    }
    g_dma_packet_cursor_l01[0] += 0x50;
    *(unsigned char **)(packet + 0x24) = g_dma_packet_cursor_l01[0];
    *(unsigned char **)(packet + 0x34) = g_dma_packet_cursor_l01[0];
    *(unsigned char **)(packet + 0x44) = g_dma_packet_cursor_l01[0] + 0x60;
    FastMemCopy(g_dma_packet_cursor_l01[0], context, 0x60);
    g_dma_packet_cursor_l01[0] += 0x60;
    set_identity_matrix(matrix);
    FastVecScale(matrix + 12, g_camera_l01.pos, -1024.0f);
    matrix[15] = 1.0f;
    multiply_matrix(matrix, (g_camera_l01.view_matrix[0]), matrix);
    FastMemCopy(g_dma_packet_cursor_l01[0], g_water_background_template, 0x20);
    *(unsigned char **)(g_dma_packet_cursor_l01[0] + 4) = g_dma_packet_cursor_l01[0] + 0x20;
    FastMemCopy(g_dma_packet_cursor_l01[0] + 0x20, matrix, 0x40);
    g_dma_packet_cursor_l01[0] += 0x60;
    mem_copy_aligned(g_dma_packet_cursor_l01[0], g_water_bg_gif_tag_data_b, 0x20);
    g_dma_packet_cursor_l01[0] += 0x20;
    mem_copy_aligned(g_dma_packet_cursor_l01[0], g_water_bg_gif_tag_data_a, 0x20);
    g_dma_packet_cursor_l01[0] += 0x20;
}
