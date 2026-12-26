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
#include "structs/music.h"
#include "structs/moby.h"

extern MusicStreamState g_music_state;

/* Tries to claim the single attack turn: if nobody has it, records this enemy and starts a delay taken from its table. Returns 1 on success. */
s32 enemy_claim_attack_turn(Moby *moby, u32 slot) {
    MusicStreamState *turn_state;
    s8 *vars;
    s32 delay;

    turn_state = &g_music_state;
    if ((turn_state->secondary.handle == 0) && (turn_state->queued_secondary_track == -1)) {
        vars = moby->pvars;
        if (slot >= 10) {
            return 0;
        }
        delay = *(s32 *)(vars + (slot << 2) + 0x230);
        *(Moby * *)&turn_state->queued_volume = moby;
        turn_state->queued_secondary_track = delay + 0x7D0;
        return 1;
    }
    return 0;
}
