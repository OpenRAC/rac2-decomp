#include "common.h"
#include "structs/movie.h"
#include "globals/view_params.h"
#include "structs/gs_packet.h"
#include "structs/ui.h"
#include "game/gameplay.h"
#include "game/moby.h"
#include "game/render.h"
#include "game/text.h"
#include "globals/player_bolts.h"
#include "structs/hud_element.h"

typedef long long ll;

extern int g_vram_display_address;
extern int g_movie_buffer_base;
extern void BuildFrameDmaChain_jp(void *, int);

/* FMV GS packet builder: one 0x40-byte header record, then a 0x60-byte record per
   (row, column), then the closing A_B word pair at the end of the run. */
void mpeg_build_frame_packet_jp(void *packet, int textureAddress, int height, int width, int bufferIndex)
{
    u8 *cursor = (u8 *)packet;
    int rows = height >> 4;
    int cols = width >> 4;
    int i, j;
    u64 dma_tag, gif_tag, gif_regs, trxpos_reg, trxdir_reg, image_tag;
    u32 off, addr;

    GS_VALUE(cursor, 0) = DMA_CNT(3);
    GS_VALUE(cursor, 1) = 0;
    GS_VALUE(cursor, 2) = 0x1000000000000002ULL;
    GS_VALUE(cursor, 3) = 0xE;
    GS_VALUE(cursor, 4) = ((ll)g_vram_display_address >> 8) << 32 | 0x8000000000000LL;
    GS_VALUE(cursor, 5) = 0x50;
    GS_VALUE(cursor, 6) = 0x1000000010ULL;
    GS_VALUE(cursor, 7) = 0x52;

    cursor += 0x40;
    for (i = 0; i < rows; i++) {
        for (j = 0; j < cols; j++) {
            dma_tag = DMA_CNT(4);
            gif_tag = 0x1000000000000002ULL;
            gif_regs = 0xE;
            trxpos_reg = 0x51;
            trxdir_reg = 0x53;
            image_tag = 0x0800000000000040ULL;
            GS_VALUE(cursor, 0) = dma_tag;
            GS_VALUE(cursor, 1) = 0;
            GS_VALUE(cursor, 2) = gif_tag;
            GS_VALUE(cursor, 3) = gif_regs;
            GS_VALUE(cursor, 4) = (((u64)(i << 4)) << 32) | (((u64)(j << 4)) << 48);
            GS_VALUE(cursor, 5) = trxpos_reg;
            GS_VALUE(cursor, 6) = 0;
            GS_VALUE(cursor, 7) = trxdir_reg;
            GS_VALUE(cursor, 8) = image_tag;
            GS_VALUE(cursor, 9) = 0;
            *(u32 *)(cursor + 0x50) = DMA_REF(64);
            *(u32 *)(cursor + 0x54) = textureAddress & 0x0FFFFFFF;
            GS_VALUE(cursor, 11) = 0;
            textureAddress += 0x400;
            cursor += 0x60;
        }
    }

    *(u32 *)(cursor + 0x00) = 0x20000000;
    off = (bufferIndex << 14) + 0x1C81C0;
    addr = g_movie_buffer_base + off;
    *(u32 *)(cursor + 0x0C) = 0;
    *(u32 *)(cursor + 0x08) = 0;
    *(u32 *)(cursor + 0x04) = addr;
    BuildFrameDmaChain_jp((void *)(u32)(g_movie_buffer_base + off), 1);
}
