#include "names.h"

/* SPDX-License-Identifier: MIT
 * MIT License
 * 
 * Copyright (c) 2026 Forja contributors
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
#include "enums/snd_command.h"

extern void snd_SendIOPCommandNoWait(s32 a, s32 b, void *p, s32 c, s32 d);

/* Plays sound SOUND of BANK with a volume, pan, pitch modifier and pitch bend; CALLBACK gets the handle. */
void snd_play_sound_vol_pan_pmpb(s32 bank, s32 sound, s32 volume, s32 pan, s32 pitch_mod, s32 pitch_bend, s32 callback, s32 data) {
    s32 payload[6];

    payload[0] = bank;
    payload[4] = pitch_mod;
    payload[1] = sound;
    payload[2] = volume;
    payload[3] = pan;
    payload[5] = pitch_bend;
    snd_SendIOPCommandNoWait(SND_CMD_PLAY_SOUND, 0x18, payload, callback, data);
}
