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


/* Sets up the movie sound; returns what the IOP answers (the IOP buffer). */
/* rac1-decomp src/core/sound/989snd.c: snd_init_movie_sound() */
int snd_init_movie_sound(int block_size, int iop_size, int block_size_2, int word_3, int word_4, int word_5) {
    int local[6];
    local[0] = block_size;
    local[1] = iop_size;
    local[2] = block_size_2;
    local[3] = word_3;
    local[4] = word_4;
    local[5] = word_5;
    return snd_SendCommandSync(SND_CMD_INIT_MOVIE_SOUND, 24, local);
}
