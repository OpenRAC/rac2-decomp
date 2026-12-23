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

extern void snd_queue_command(s32 a, s32 b, void *p, s32 c, s32 d);

/* Asks the sound driver to change a playing sound (command 0x21). parameter_mask probably
   selects which of the volume, pan and pitch values apply; the callback receives the reply. */
void snd_send_cmd21_callback(s32 handle, s32 parameter_mask, s32 volume, s32 pan, s32 pitch_modifier, s32 pitch_bend, s32 callback, s32 callback_data) {
    s32 payload[6];

    payload[0] = handle;
    payload[4] = pitch_modifier;
    payload[1] = parameter_mask;
    payload[2] = volume;
    payload[3] = pan;
    payload[5] = pitch_bend;
    snd_queue_command(0x21, 0x18, payload, callback, callback_data);
}
