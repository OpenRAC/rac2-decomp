#include "ps2_hw.h"


/*
MIT License

Copyright (c) 2026 Mateusz Kłysz

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.

*/
typedef signed int s32;

typedef unsigned int u32;

struct IpuContext {
    s32 in_address; s32 in_tag_address; s32 in_qwords; s32 in_control;
    s32 out_address; s32 out_qwords; s32 out_control; s32 bit_position;
};

extern s32 SetD3Chcr();

extern s32 SetD4Chcr();

/* Restarts the video decoder's input and output DMA from a saved state. The input transfer is
   wound back over the data the decoder had already taken in but not used, and the saved bit
   position is restored. */
void sceIpuRestartDMA(struct IpuContext *ctx) {
    u32 saved_position;
    u32 bit_position;
    u32 buffered_qwords;
    s32 qwords;
    s32 address;

    saved_position = (u32)ctx->bit_position;
    bit_position = saved_position & 0x7F;
    buffered_qwords = ((saved_position >> 16) & 3) + ((saved_position >> 8) & 0xF);
    address = ctx->in_address - buffered_qwords * 0x10;
    qwords = ctx->in_qwords + buffered_qwords;
    if (ctx->out_address != 0) {
        if (ctx->out_qwords != 0) {
            D3_MADR = ctx->out_address;
            D3_QWC = ctx->out_qwords;
            SetD3Chcr(ctx->out_control | 0x100);
        }
    }
    while (((s32)IPU_CTRL) < 0) {
    }
    IPU_CMD = bit_position;
    while (((s32)IPU_CTRL) < 0) {
    }
    if (address != 0) {
        if (qwords != 0) {
            D4_MADR = address;
            D4_TADR = ctx->in_tag_address;
            D4_QWC = qwords;
            SetD4Chcr(ctx->in_control | 0x100);
        }
    }
}
