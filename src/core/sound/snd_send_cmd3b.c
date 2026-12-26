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

extern s32 snd_SendCommandSync();

/* Sets up the movie sound; returns what the IOP answers (the IOP buffer). */
s32 snd_init_movie_sound(s32 block_size, s32 iop_size, s32 block_size_2, s32 unk_3, s32 unk_4, s32 unk_5) {
    s32 payload[6];
    payload[0] = block_size;
    payload[1] = iop_size;
    payload[2] = block_size_2;
    payload[3] = unk_3;
    payload[4] = unk_4;
    payload[5] = unk_5;
    return snd_SendCommandSync(SND_CMD_INIT_MOVIE_SOUND, 0x18, payload);
}
