#include "names.h"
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
#include "common.h"
#include "structs/moby.h"
#ifndef NULL
#define NULL 0
#endif

extern s32 ref_L22_003A4490_00(void *, void *, void *);
extern s32 ref_L22_003A4490_01(void *, s32 *, void *);
extern s32 ref_L22_003A4490_02(void *, s32, void *);
extern s32 ref_L22_003A4490_03(void *, void *, s32, s32);
extern s32 g_space_ship_third_part_local_offset __attribute__((sda));


/* Keeps the three parts attached to the ship lined up with it while it is being shown at the end. */
void space_ship_align_parts_at_end(Moby *obj) {
    Moby *part ;
    u8 stack_buffer[0x10];
    u8 state1;
    u8 state2;
    u8 state3;
    void *rotated;
    void *vars;

    vars = (obj->pvars);
    part = (*(void **)((s8 *)(vars) + (0x440)));
    if ((part != NULL) && ((part->oclass) == 0xE0A /* moby class 3594 */)) {
        state1 = (part->state);
        if (state1 != 0xFE) {
            if (state1 != 0xFD) {
                if (((u32)((part->next_seq) - 1) < 3U) ||
                    ((*(s16 *)((s8 *)(vars) + (0x460))) != 0)) {
                    ref_L22_003A4490_02(obj, 1, part->position);
                } else {
                    ref_L22_003A4490_03(obj, part, 1, 0);
                }
                (*(f32 *)((s8 *)((*(void **)((s8 *)(vars) + (0x440)))) + (0x48))) =
                    (f32)(obj->anim_speed);
            }
        }
    }

    part = (*(void **)((s8 *)(vars) + (0x444)));
    if ((part != NULL) && ((part->oclass) == 0xE0C /* moby class 3596 */)) {
        state2 = (part->state);
        if (state2 != 0xFE) {
            if (state2 != 0xFD) {
                ref_L22_003A4490_03((*(void **)((s8 *)(vars) + (0x440))), part, 5, 0);
            }
        }
    }

    part = (*(void **)((s8 *)(vars) + (0x448)));
    if ((part != NULL) && ((part->oclass) == 0xF8F /* moby class 3983 */)) {
        state3 = (part->state);
        if (state3 != 0xFE) {
            if (state3 != 0xFD) {
                if (((obj->flags) ^ 1) & 1) {
                    ref_L22_003A4490_03((*(void **)((s8 *)(vars) + (0x440))), part, 5, 0);
                    ref_L22_003A4490_01(stack_buffer, &g_space_ship_third_part_local_offset,
                                  (*(void **)((s8 *)(vars) + (0x448))) + 0xC0);
                    rotated = (*(void **)((s8 *)(vars) + (0x448))) + 0x10;
                    ref_L22_003A4490_00(rotated, rotated, stack_buffer);
                }
            }
        }
    }
}
