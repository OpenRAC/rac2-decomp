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

/* The private data of the object, as far as this file uses it. */
typedef struct MuseumScheduleVars {
    /* 0x00 */ u8 pad_00[0xF8];
    /* 0xF8 */ s32 unk_F8;
    /* 0xFC */ u8 pad_FC[0x28];
    /* 0x124 */ s32 unk_124;
    /* 0x128 */ u8 pad_128[0x1C];
    /* 0x144 */ s32 slot;
} MuseumScheduleVars;

extern s32 g_museum_played_exhibit_kinds __attribute__((sda));
extern s32 g_museum_exhibit_slot_kinds[];
extern MusicStreamState g_music_state;

/* Picks the next time value for the chosen entry and stores it in the game state; returns 1 if it did, 0 if not. */
s32 museum_schedule_next_exhibit_entry(Moby *moby) {
    MuseumScheduleVars *vars;
    MusicStreamState *game_state;
    MusicStreamState *state;
    s32 kind;
    s32 slot;
    s32 pending;
    s32 value;
    s32 first_offset;
    s32 second_offset;

    game_state = &g_music_state;
    vars = moby->pvars;
    slot = vars->slot;
    kind = g_museum_exhibit_slot_kinds[slot];
    if (game_state->secondary.handle == 0) {
        pending = (s32)game_state->queued_secondary_track;
        if ((pending == -1) && (slot != pending)) {
            if (kind != 6) {
                if ((((s32) g_museum_played_exhibit_kinds >> kind) ^ 1) & 1) {
                    first_offset = kind * 4;
                    value = *(s32 *)((s8 *)vars + first_offset + 0xE0);
                    g_museum_played_exhibit_kinds |= 1 << kind;
                } else {
                    first_offset = kind * 4;
                    second_offset = kind * 4;
                    value = *(s32 *)((s8 *)vars + second_offset + 0x10C);
                }
            } else if (slot == 1) {
                value = vars->unk_F8;
            } else {
                value = vars->unk_124;
            }
            state = &g_music_state;
            state->queued_secondary_track = (value & 0x3FFF) + 0xBB8;
            state->queued_volume = 0;
            return 1;
        }
    }
    return 0;
}
