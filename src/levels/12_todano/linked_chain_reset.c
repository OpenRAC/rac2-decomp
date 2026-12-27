#include "common.h"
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
#ifndef NULL
#define NULL 0
#endif

extern s32 g_current_game_mode;
extern struct { s32 w0; s32 w1; s32 w2; } g_linked_chain_reset_values;
extern void *g_todano_reset_chain_head __attribute__((sda));

typedef struct {
    /* 0x00 */ u8 pad_00[0x28];
    /* 0x28 */ s8 *unk_28;
    /* 0x2C */ u8 pad_2C[0x8];
    /* 0x34 */ u16 unk_34;
    /* 0x36 */ u8 pad_36[0x62];
    /* 0x98 */ s32 unk_98;
} LinkedChainResetP;

/* Moby class 3871 update. Resets and re-flags every object in a linked chain, but only in the
   one level state where that is wanted. */
void linked_chain_reset(void) {
    LinkedChainResetP *p ;

    if (g_current_game_mode == 2) {
        s32 five  = 5;
        s32 val  = g_linked_chain_reset_values.w0;

        if (val == five) {
            p = g_todano_reset_chain_head;
            if (p != NULL) {
                do {
                    p->unk_98 = 0;
                    p->unk_34 = (u16) ((p->unk_34 | 0x41) & 0xEFFF);
                    p = p->unk_28;
                } while (p != NULL);
            }
        }
    }
}
