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

extern s32 ref_L18_003F9EF0_00 __attribute__((sda));
extern s32 ref_L18_003F9EF0_01 __attribute__((sda));
extern s32 g_timed_sequence_intro_frames __attribute__((sda));
extern s32 g_timed_sequence_hold_frames __attribute__((sda));
extern void ref_L18_003F9EF0_04(s32);
extern void ref_L18_003F9EF0_05(void *);
extern void ref_L18_003F9EF0_06(void *);
extern void ref_L18_003F9EF0_07(s32, s32);
extern void ref_L18_003F9EF0_08(s32, s16);

/* Advances the timed effect sequence by one frame and stops it when its time is up. */
void part_update_timed_sequence(void *moby) {
    s16 frame;
    s32 entry_offset;
    s32 phase_length;
    s32 unused_value;
    s32 phase_start;
    void *vars;

    vars = (*(void **)((s8 *)(moby) + (0x68)));
    frame = (*(s16 *)((s8 *)(vars) + (0xAC)));
    entry_offset = (s32)(*(s16 *)((s8 *)(vars) + (0xAE))) * 4;
    phase_start = *(s32 *)((s8 *)&g_timed_sequence_intro_frames + entry_offset);
    phase_length = *(s32 *)((s8 *)&g_timed_sequence_hold_frames + entry_offset);

    if ((phase_start + phase_length) < frame) {
        (*(s16 *)((s8 *)(vars) + (0xAC))) = 0;
        ref_L18_003F9EF0_08(0, frame);
        ref_L18_003F9EF0_04(0);
        (*(s16 *)((s8 *)(vars) + (0xAE))) = -1;
        return;
    }
    if (phase_start < frame) {
        ref_L18_003F9EF0_07(1, 0);
    }
    ref_L18_003F9EF0_05((s8 *)&ref_L18_003F9EF0_00 + (s32)(*(s16 *)((s8 *)(vars) + (0xAE))) * 16);
    ref_L18_003F9EF0_06((s8 *)&ref_L18_003F9EF0_01 + (s32)(*(s16 *)((s8 *)(vars) + (0xAE))) * 16);
    (*(s16 *)((s8 *)(vars) + (0xAC))) = (s16)((u16)(*(s16 *)((s8 *)(vars) + (0xAC))) + 1);
}
