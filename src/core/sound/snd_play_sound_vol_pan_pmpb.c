#include "common.h"
#include "game/audio.h"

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
#include "enums/snd_command.h"


/* Plays sound SOUND of BANK with a volume, pan, pitch modifier and pitch bend; CALLBACK gets the handle. */
/* rac1-decomp src/core/sound/989snd.c: snd_play_sound_vol_pan_pmpb() */
void snd_play_sound_vol_pan_pmpb(int bank, int sound, int volume, int pan, int pitch_mod, int pitch_bend, int callback,
                                 int data) {
    int local[6];
    local[0] = bank;
    local[1] = sound;
    local[2] = volume;
    local[3] = pan;
    local[4] = pitch_mod;
    local[5] = pitch_bend;
    snd_SendIOPCommandNoWait(SND_CMD_PLAY_SOUND, 24, local, callback, data);
}
