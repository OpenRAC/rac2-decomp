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

extern void FastMemZero16(void *decoder, s32 a1);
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
s32 mpeg_audio_init(struct S0 *decoder, s32 buffer, s32 buffer_size, s32 send_buffer) {
    s32 spu_address;
    s32 failed;

    FastMemZero16(decoder->p08, 0x20);
    decoder->buffer = buffer;
    decoder->buffer_size = buffer_size;
    decoder->stream_state = 3;
    decoder->state = 0;
    decoder->header_bytes = 0;
    decoder->put_position = 0;
    decoder->buffered_bytes = 0;
    decoder->total_bytes = 0;
    decoder->spu_bytes_sent = 0;
    decoder->w58 = 0;
    decoder->w5C = 0;
    decoder->spu_position = 0;
    g_movie_audio_buffer = send_buffer;
    decoder->w4C = 0x400;
    spu_address = snd_init_movie_sound(0x400, 0x1000, 0x400, 0, 5, 3);
    decoder->spu_address = spu_address;
    if (spu_address < 0) {
        failed = 1;
    } else {
        failed = 0;
    }
    return failed ^ 1;
}
