#include "common.h"
#include "moby_classes.h"
#include "pal_frames.h"
#include "structs/impact.h"
#include "game/moby.h"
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
#include "pvars/floating_platform.h"
#include "structs/moby.h"
#ifndef NULL
#define NULL 0
#endif

extern s32 g_oozla_platform_sink_duration __attribute__((sda));

/* Sinks the platform when it is hit by an effect from a hit-class object, as long as its attached moby is idle (PAL: 50 Hz timer). */
void platform_sink_when_hit_pal(Moby *moby) {
    s16 class_id;
    u8 attached_state;
    FloatingPlatformVars *vars;
    Impact *hit_source;
    Moby *hit_class_data;
    Moby *attached;

    vars = moby->pvars;
    hit_source = moby_get_hit(moby, 1, 0);
    if ((hit_source != NULL) && (hit_class_data = hit_source->source, ((void *)hit_class_data != NULL))) {
        class_id = (hit_class_data->oclass);
        if ((class_id == MOBY_CLASS_FALLING_OBJECT_2) || (class_id == MOBY_CLASS_SWAMP_MONSTER_II)) {
            attached = vars->attached;
            if (attached != NULL) {
                attached_state = (attached->state);
                if ((attached_state != 1) && (attached_state != 4) && (attached_state != 5)) {
                    vars->sink_delay = PAL_FRAMES(g_oozla_platform_sink_duration);
                    moby_set_state(moby, 2, -1);
                }
            }
        }
    }
    moby->hit_slot = 0xFF;
}
