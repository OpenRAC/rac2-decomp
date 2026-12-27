#include "common.h"
#include "structs/gs_packet.h"
#include "vector_math.h"
/* SPDX-License-Identifier: MIT
 * MIT License
 *
 * Copyright (c) 2026 RC2 decomp contributions
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in all
 * copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 * SOFTWARE.
 */

extern s32 g_screen_offset_x;
extern s32 g_screen_offset_y;
extern s32 g_hud_z;
extern s8 *volatile g_dma_packet_cursor;

/* Draws a picture on the screen, turned by an angle around its centre. */
void DrawRotatedSprite(s32 tex_width, s32 tex_height, s64 texture_word, f32 center_x, f32 center_y, f32 half_height, f32 half_width, f32 angle) {
    f32 side[4], up[4], center[4], corners[4][4];
    s64 giftag ;
    s64 register_list ;
    s64 rgba ;
    s64 prim ;
    s32 u_max;
    s32 v_max;
    s32 uv_far;
    s8 *old_cursor;
    s8 *packet;
    s64 corner1_xyz;
    s64 corner2_xyz;
    s64 corner3_xyz;
    s64 corner4_xyz;

    center[0] = center_x;
    center[1] = center_y;
    side[0] = half_width * FastSin(angle);
    side[1] = half_width * FastCos(angle);
    up[0] = -half_height * FastCos(angle);
    up[1] = half_height * FastSin(angle);
    FastVecAdd(corners[0], center, side);
    FastVecSub(corners[0], corners[0], up);
    FastVecAdd(corners[1], center, side);
    FastVecAdd(corners[1], corners[1], up);
    FastVecSub(corners[2], center, side);
    FastVecSub(corners[2], corners[2], up);
    FastVecSub(corners[3], center, side);
    FastVecAdd(corners[3], corners[3], up);

    (*(s32 *)((s8 *)g_dma_packet_cursor + 0)) = DMA_CNT(7);
    giftag = ((s64)0xB400 << 48) | 0x8001;
    u_max = tex_width << 4;
    (*(s32 *)((s8 *)g_dma_packet_cursor + 4)) = 0;
    register_list = ((((s64)0xA6A6 << 16) | 0xA6A6) << 11) | 0x106;
    prim = 0x154;
    rgba = ((s64)0x807F << 16) | 0x7F7F;
    v_max = tex_height << 20;
    uv_far = v_max + u_max;
    (*(s32 *)((s8 *)g_dma_packet_cursor + 8)) = 0;
    (*(s32 *)((s8 *)g_dma_packet_cursor + 0xC)) = VIF_DIRECT(7);
    old_cursor = g_dma_packet_cursor;
    packet = old_cursor + 0x10;
    g_dma_packet_cursor = packet;
    GS_VALUE(old_cursor, 2) = giftag;
    GS_VALUE(packet, 2) = texture_word;
    GS_VALUE(packet, 5) = u_max;
    GS_VALUE(packet, 1) = register_list;
    GS_VALUE(packet, 3) = prim;
    GS_VALUE(packet, 4) = rgba;
    corner1_xyz = ((s64)((s32)corners[0][0] + g_screen_offset_x - 8)) | ((s64)((s32)corners[0][1] + g_screen_offset_y - 8) << 16) | ((s64)g_hud_z << 32);
    GS_VALUE(packet, 7) = uv_far;
    GS_VALUE(packet, 6) = corner1_xyz;
    corner2_xyz = ((s64)((s32)corners[1][0] + g_screen_offset_x - 8)) | ((s64)((s32)corners[1][1] + g_screen_offset_y - 8) << 16) | ((s64)g_hud_z << 32);
    GS_VALUE(packet, 9) = 0;
    GS_VALUE(packet, 8) = corner2_xyz;
    corner3_xyz = ((s64)((s32)corners[2][0] + g_screen_offset_x - 8)) | ((s64)((s32)corners[2][1] + g_screen_offset_y - 8) << 16) | ((s64)g_hud_z << 32);
    GS_VALUE(packet, 10) = corner3_xyz;
    GS_VALUE(packet, 11) = v_max;
    corner4_xyz = ((s64)((s32)corners[3][0] + g_screen_offset_x - 8)) | ((s64)((s32)corners[3][1] + g_screen_offset_y - 8) << 16) | ((s64)g_hud_z << 32);
    GS_VALUE(packet, 13) = 0;
    GS_VALUE(packet, 12) = corner4_xyz;
    g_dma_packet_cursor = (s8 *)g_dma_packet_cursor + 0x70;
}
