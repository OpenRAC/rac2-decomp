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
#include "structs/impact.h"

extern Impact g_impact_queue[];

/* Gives the hit that waits for a moby when it has one of the flags, or 0. Without keep_hit a hit with none of them is
   forgotten. */
Impact *moby_get_hit(Moby *moby, u32 flag_mask, s32 keep_hit) {
    u8 hit_slot;
    Impact *impact;
    Moby *target;

    hit_slot = moby->hit_slot;
    if (hit_slot == MOBY_NO_HIT) {
        return 0;
    }
    impact = &g_impact_queue[hit_slot];
    target = impact->target;
    /* The place in the queue was used again for another moby. */
    if (target != moby) {
        return 0;
    }
    if (impact->flags & flag_mask) {
        return impact;
    }
    if (keep_hit == 0) {
        target->hit_slot = MOBY_NO_HIT;
    }
    return 0;
}
