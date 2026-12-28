#include "common.h"
#include "structs/draw.h"
#include "structs/gs_packet.h"
#include "game/gameplay.h"
#include "vector_math.h"
#include "game/render.h"
#include "game/math.h"

/* -G8 sibling of src/game/text/measure_text_width.c.
 * Adapted from RAC1 draw.c, font_queue_vu_state (GPL-3.0). Build the VU1 setup packet; the DMA
 * tag's qword count is patched in at the end. The casted cursor stores are what make each one
 * reload the cursor, and the packet stores stay ordered ahead of its final read. */
extern int g_loaded_vu1_program;
extern unsigned short g_font_vu_program_size __attribute__((section(".data")));
extern char g_font_vu_program[], g_camera_eye[], g_view_params[];
extern union PacketCursor g_dma_packet_cursor;
extern float g_font_vu_offset __attribute__((sda));

typedef struct {
    /* 0x000 */ u8 pad_000[0x210];
    /* 0x210 */ f32 unk_210;
    /* 0x214 */ u8 pad_214[0x14];
    /* 0x228 */ f32 unk_228;
    /* 0x22C */ f32 unk_22C;
} FontQueueVuStateViewParams;

/* Builds the setup packet that gets the graphics chip ready to draw text. */
void font_queue_vu_state(void) {
    float matrix[16];
    char *camera_eye;
    FontQueueVuStateViewParams *view_params;
    char *packet;
    int *write_ptr;

    set_scale_matrix(matrix, 1024.0f);
    camera_eye = g_camera_eye;
    FastVecScale(&matrix[12], camera_eye, -1024.0f);
    matrix[15] = 1.0f;
    if (g_loaded_vu1_program != VU_PROGRAM_TEXT) {
        VU1_addDataRef(g_font_vu_program, g_font_vu_program_size);
        g_loaded_vu1_program = VU_PROGRAM_TEXT;
    }
    g_dma_packet_cursor.tag->tag = DMA_CNT(0);
    g_dma_packet_cursor.tag->addr = 0;
    g_dma_packet_cursor.tag->vif0 = VIF_FLUSH;
    g_dma_packet_cursor.tag->vif1 = 0x01000404;
    packet = (char *)g_dma_packet_cursor.words;
    *(int *)(packet + 0x10) = 0;
    *(int *)(packet + 0x14) = 0;
    *(int *)(packet + 0x18) = 0;
    *(int *)(packet + 0x1C) = VIF_UNPACK_V4_32(12, 0x3a4);
    write_ptr = (int *)(packet + 0x20);
    multiply_matrix(write_ptr, camera_eye - 0x100, matrix);
    *(float *)(write_ptr + 0xE) += g_font_vu_offset;
    write_ptr = (int *)(packet + 0x60);
    multiply_matrix(write_ptr, camera_eye - 0x80, matrix);
    *(float *)(write_ptr + 0xE) += g_font_vu_offset;
    view_params = g_view_params;
    *(int *)(packet + 0xA0) = 0x8000;
    *(int *)(packet + 0xA4) = 0x303EC000;
    *(int *)(packet + 0xA8) = 0x412;
    *(float *)(packet + 0xAC) = view_params->unk_210;
    write_ptr = (int *)(packet + 0xB0);
    qcopy(write_ptr, (u8 *)view_params + 0x190);
    write_ptr = (int *)(packet + 0xC0);
    qcopy(write_ptr, (u8 *)view_params + 0x1A0);
    *(float *)(packet + 0xD0) = view_params->unk_22C;
    *(float *)(packet + 0xD4) = view_params->unk_228;
    *(int *)(packet + 0xD8) = 0;
    *(int *)(packet + 0xDC) = 0;
    *(int *)(packet + 0xE0) = 0x03000000;
    *(int *)(packet + 0xE4) = 0x020001D2;
    *(int *)(packet + 0xE8) = 0x15000000;
    *(int *)(packet + 0xEC) = 0;
    write_ptr = (int *)(packet + 0xF0);
    g_dma_packet_cursor.words[0] |= ((char *)write_ptr - (char *)g_dma_packet_cursor.words >> 4) - 1;
    g_dma_packet_cursor.words = write_ptr;
    gfx_append_fixed_dma_block_tags();
}
