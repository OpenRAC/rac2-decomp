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
#include "pvars/floating_platform.h"
#include "structs/moby.h"
#ifndef NULL
#define NULL 0
#endif

extern void *ref_L01_003D9830_00(void *, s32, s32);
extern void ref_L01_003D9830_01(void *, s32, s32);
extern s32 g_oozla_platform_sink_duration __attribute__((sda));

/* Checks whether a swamp monster has touched the platform, and if so starts the platform sinking. */
void platform_sink_when_hit(Moby *moby) {
    s16 class_id;
    u8 attached_state;
    FloatingPlatformVars *vars;
    void *hit_source;
    void *hit_class_data;
    void *attached;

    vars = (moby->pvars);
    hit_source = ref_L01_003D9830_00(moby, 1, 0);
    if ((hit_source != NULL) && (hit_class_data = (*(void **)((s8 *)(hit_source) + (0x20))), (hit_class_data != NULL))) {
        class_id = (*(s16 *)((s8 *)(hit_class_data) + (0xAA)));
        if ((class_id == 0xB24 /* moby class 2852 */) || (class_id == MOBY_CLASS_SWAMP_MONSTER_II)) {
            attached = (vars->attached);
            if (attached != NULL) {
                attached_state = (*(u8 *)((s8 *)(attached) + (0x20)));
                if ((attached_state != 1) && (attached_state != 4) && (attached_state != 5)) {
                    (vars->sink_delay) = g_oozla_platform_sink_duration;
                    ref_L01_003D9830_01(moby, 2, -1);
                }
            }
        }
    }
    (moby->hit_slot) = 0xFF;
}
