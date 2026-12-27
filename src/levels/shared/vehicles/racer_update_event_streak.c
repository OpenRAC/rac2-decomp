#include "common.h"
#include "structs/moby.h"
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

extern s8 *g_racer_streak_moby __attribute__((sda));
extern s32 g_racer_streak_event_seen __attribute__((sda));
extern s32 g_racer_streak_reached __attribute__((sda));
extern s32 g_racer_streak_count __attribute__((sda));

typedef struct {
    /* 0x000 */ u8 pad_000[0x724];
    /* 0x724 */ s32 event_flag;
    /* 0x728 */ u8 pad_728[0x1C];
    /* 0x744 */ s32 unk_744;
} RacerUpdateEventStreakVars;

/* Counts how often a player event happens in a row. Three times in a row sets a flag, and a long gap resets the count. */
void racer_update_event_streak(void) {
    RacerUpdateEventStreakVars *vars;
    s32 new_count;
    s32 event_flag;

    vars = ((Moby *)g_racer_streak_moby)->pvars;
    if (vars->unk_744 < 5) {
        event_flag = vars->event_flag;
        g_racer_streak_event_seen = 1;
        if (event_flag != 0) {
            new_count = g_racer_streak_count + 1;
            g_racer_streak_count = new_count;
            if (new_count == 3) {
                g_racer_streak_reached = 1;
            }
        }
    } else if (g_racer_streak_count < 4) {
        g_racer_streak_count = 0;
    }
    vars->event_flag = 0;
    vars->unk_744 = 0;
}
