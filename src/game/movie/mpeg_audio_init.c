#include "common.h"
#include "game/math.h"
#include "structs/movie.h"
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

extern s32 snd_init_movie_sound(s32 decoder, s32 a1, s32 a2, s32 a3, s32 t0, s32 t1);
extern s32 g_movie_audio_buffer;

struct S0 {
    s32 state;
    s32 stream_state;
    s8 p08[0x28];
    s32 header_bytes;
    s32 buffer;
    s32 put_position;
    s32 buffered_bytes;
    s32 buffer_size;
    s32 total_bytes;
    s32 spu_address;
    s32 w4C;
    s32 spu_bytes_sent;
    s32 p54;
    s32 w58;
    s32 w5C;
    s32 spu_position;
};


/* Sets up the movie sound player and reserves sound memory. Returns 1 on success. */
/* rac1-decomp src/game/movie/audiodec.c: audioDecCreate() */
int mpeg_audio_init(char *audio, void *data, int size, char *staging) {
    AudioDec *dec = (AudioDec *)audio;

    FastMemZero16(&dec->header, 32);
    dec->data = data;
    dec->size = size;
    dec->mode = 3;
    dec->state = AUDIO_WAITS_FOR_HEADER;
    dec->header_bytes = 0;
    dec->put = 0;
    dec->count = 0;
    dec->total_bytes = 0;
    dec->sent_bytes = 0;
    dec->unk_58 = 0;
    dec->unk_5C = 0;
    dec->iop_put = 0;
    g_movie_audio_buffer = staging;
    dec->iop_size = AUDIO_BLOCK;
    dec->iop_data = snd_init_movie_sound(AUDIO_BLOCK, AUDIO_IOP_SIZE, AUDIO_BLOCK, 0, 5, 3);
    if (dec->iop_data < 0)
        return 0;
    return 1;
}
