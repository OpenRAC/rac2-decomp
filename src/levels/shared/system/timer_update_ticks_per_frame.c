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

extern f32 ref_L02_00332900_00(s32);
extern s32 g_timer_sample_frame __attribute__((sda));
extern s32 g_timer_read_count __attribute__((sda));
extern f32 g_timer_sample_total __attribute__((sda));
extern f32 g_timer_sample_average __attribute__((sda));
extern volatile s32 g_timer_frame_counter;

/* Reads the hardware timer once per frame and works out how many timer ticks a frame takes. Then it restarts the timer. */
void timer_update_ticks_per_frame(void) {
    if (g_timer_sample_frame != g_timer_frame_counter) {
        if (g_timer_read_count != 0) {
            g_timer_sample_average = g_timer_sample_total / ref_L02_00332900_00(g_timer_read_count);
        } else {
            g_timer_sample_average = 0.0f;
        }
        g_timer_read_count = 0;
        g_timer_sample_frame = g_timer_frame_counter;
        g_timer_sample_total = 0.0f;
    }
    T0_MODE = 0x81;
    T0_COUNT = 0;
}
