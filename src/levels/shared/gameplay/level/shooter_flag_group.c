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
#include "moby_classes.h"
#include "structs/moby.h"

extern Moby *g_shooter_group_moby_table;
extern u16 *g_shooter_group_target_lists[];

/* Marks every live shooter in the given group so it will start firing (sets a flag in its state). */
void shooter_flag_group(struct Moby *unused_arg, s32 group) {
    u16 *entry;
    u16 *list;
    Moby *target;
    s32 entry_value;

    if (group != 0xFF) {
        list = g_shooter_group_target_lists[group];
        if (list != 0) {
            entry = list;
            do {
                target = &g_shooter_group_moby_table[*entry & 0x7FFF];
                if (target != 0) {
                    if (target->oclass == MOBY_CLASS_RECEIVER_BOT_2) {
                        s32 state_id = target->state;
                        if (state_id != MOBY_FREE) {
                            if (state_id != MOBY_DELETED) {
                                *(s8 *)(target->pvars + 0x39A) = 1;
                            }
                        }
                    }
                }
                entry_value = *(s16 *)entry;
                entry += 1;
            } while (entry_value >= 0);
        }
    }
}
