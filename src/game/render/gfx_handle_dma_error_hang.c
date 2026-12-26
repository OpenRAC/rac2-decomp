#include "common.h"
#include "structs/dma_regs.h"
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

extern void STUB_printf();

extern s8 g_str_dma_error_a[];
extern s8 g_str_dma_error_b[];
extern s8 g_str_dma_error_c[];
/* The registers of the DMA channel to VU1. */
#define DMA_VIF1_CONTROL 0x10009000
#define DMA_VIF1_TAG 0x10009030

/* Error handler that reads the DMA registers, reports them and then hangs forever. */
/* rac1-decomp src/game/render/vuchain.c: print_register_values_and_halt() */
void gfx_handle_dma_error_hang(void) {
    int control = HW_REG(DMA_VIF1_CONTROL);
    int tag_address = HW_REG(DMA_VIF1_TAG);

    STUB_printf(g_str_dma_error_a);
    STUB_printf(g_str_dma_error_b, control, tag_address);
    STUB_printf(g_str_dma_error_c);
    while (1) {
        ;
    }
}
