#include "common.h"
#include "structs/camera.h"
#include "structs/gs_packet.h"
#include "game/gameplay.h"
#include "vector_math.h"
#include "game/render.h"
#include "game/math.h"

/* Adapted from OpenRAC/rac1-decomp (GPL-3.0),
 * src/overlays/shared/water_pool_and_sand_mouse.c:
 * build_water_render_setup_packet. */

typedef float Vec4[4];
extern union PacketCursor g_dma_packet_cursor_l04 MACRO_ADDR;
extern void gfx_append_fixed_dma_block_tags(void);
extern CameraSystem g_camera_l04;
extern int g_level_l04_mode_word MACRO_ADDR;
extern unsigned short g_font_vu_state_size NOT_SDA;
extern char g_font_vu_program[];
extern char g_view_params_l04[];
extern char g_water_camera_tag_data[];
extern unsigned g_water_alpha_index __attribute__((sda));
extern unsigned g_water_texture_id __attribute__((sda));
extern unsigned g_water_second_texture_id __attribute__((sda));
extern unsigned g_water_l04_second_alpha __attribute__((sda));

typedef struct WaterCamera {
    u8 pad000[0x190];
    Vec4 v190;                 /* 0x190 */
    Vec4 v1A0;                 /* 0x1A0 */
    u8 pad1B0[0x60];
    f32 f210;                  /* 0x210 */
    u8 pad214[0x14];
    f32 f228;                  /* 0x228 */
    f32 f22C;                  /* 0x22C */
} WaterCamera;

/* Builds the VU1 setup packet used to render the water. */
void BuildWaterRenderSetupPacket(void)
{
    f32 scaled_translation_matrix[4][4];
    struct DmaTag *base;
    DmaTag *packet_write_cursor;
    WaterCamera *camera;

    set_scale_matrix(scaled_translation_matrix, 1024.0f);
    FastVecScale(scaled_translation_matrix[3], g_camera_l04.pos, -1024.0f);
    scaled_translation_matrix[3][3] = 1.0f;
    if (g_level_l04_mode_word != 8) {
        VU1_addDataRef(g_font_vu_program, g_font_vu_state_size);
        g_level_l04_mode_word = 8;
    }
    g_dma_packet_cursor_l04.tag->tag = DMA_CNT(0);
    g_dma_packet_cursor_l04.tag->addr = 0;
    g_dma_packet_cursor_l04.tag->vif0 = 0x11000000;
    g_dma_packet_cursor_l04.tag->vif1 = 0x1000404;
    base = g_dma_packet_cursor_l04.tag;
    base[1].tag = 0;
    base[1].addr = 0;
    base[1].vif0 = 0;
    base[1].vif1 = VIF_UNPACK_V4_32(12, 0x3a4);
    multiply_matrix(base + 2, g_camera_l04.view_matrix[0], scaled_translation_matrix);
    multiply_matrix(base + 6, g_camera_l04.clip_matrix[0], scaled_translation_matrix);
    base[10].tag = 0x8000;
    base[10].addr = 0x303EC000;
    base[10].vif0 = 0x412;
    camera = (WaterCamera *)g_view_params_l04;
    *(f32 *)&base[10].vif1 = camera->f210;
    packet_write_cursor = (u8 *)(base + 11);
    qcopy(packet_write_cursor, &camera->v190);
    packet_write_cursor = (u8 *)(base + 12);
    qcopy(packet_write_cursor, &camera->v1A0);
    *(f32 *)&base[13].tag = camera->f22C;
    *(f32 *)&base[13].addr = camera->f228;
    base[13].vif0 = 0;
    base[13].vif1 = 0;
    base[14].addr = 0x20001D2;
    base[14].vif0 = 0x15000000;
    base[14].tag = 0x3000000;
    base[14].vif1 = 0;
    packet_write_cursor = (u8 *)(base + 15);
    g_dma_packet_cursor_l04.tag->tag |= ((((unsigned char *)packet_write_cursor) - (u8 *)g_dma_packet_cursor_l04.tag) >> 4) - 1;
    g_dma_packet_cursor_l04.bytes = (unsigned char *)packet_write_cursor;
    gfx_append_fixed_dma_block_tags();
    g_dma_packet_cursor_l04.tag->tag = DMA_REF(7);
    g_dma_packet_cursor_l04.tag->addr = (u32)g_water_camera_tag_data;
    g_dma_packet_cursor_l04.tag->vif0 = 0;
    g_dma_packet_cursor_l04.tag->vif1 = VIF_DIRECT(7);
    g_water_texture_id = 0xFFFFFFFF;
    g_water_second_texture_id = 0xFFFFFFFF;
    g_water_l04_second_alpha = 0xFFFFFFFF;
    g_water_alpha_index = 0xFFFFFFFF;
    g_dma_packet_cursor_l04.tag++;
}
