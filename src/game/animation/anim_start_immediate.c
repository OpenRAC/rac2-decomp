#include "common.h"
#include "structs/moby.h"
#include "game/ui.h"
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


/* Starts an animation on an object right away, with no blending. */
void anim_start_immediate(Moby *moby, s32 animation, s32 frame) {
    s32 anim_offset;
    s8 *anim_entry;
    s8 *anim_ptr;
    s8 *anim_data;
    s32 start_frame;
    s32 last_frame;
    s32 next_frame;
    u8 frame_count;
    f32 rate;

    anim_offset = animation * 4;
    anim_entry = ((s8 *)moby->pclass);
    anim_entry = anim_entry + 0x48;
    anim_entry = anim_entry + anim_offset;
    frame_count = (*(u8 *)((s8 *)(*(s8 **)anim_entry) + 0x10));
    ((s8)moby->seq) = animation;
    start_frame = (frame < (s32) frame_count) ? frame : (frame_count - 1);
    next_frame = start_frame + 1;
    ((s8)moby->frame) = start_frame;
    ((s8)moby->next_frame) = next_frame;
    anim_ptr = *(s8 **)anim_entry;
    last_frame = (*(u8 *)((s8 *)anim_ptr + 0x10)) - 1;
    if (last_frame < (s32) (u8) ((s8)moby->next_frame)) {
        ((s8)moby->next_frame) = last_frame;
    }
    ((s8)moby->next_seq) = animation;
    anim_data = *(s8 **)(((s8 *)moby->pclass) + anim_offset + 0x48);
    frame_count = (*(u8 *)((s8 *)anim_data + 0x10));
    if ((u8) (moby->next_frame) >= frame_count) {
        ((s8)moby->next_frame) = 0;
    }
    update_moby_animation_state(moby);
    rate = *((f32 *)moby->cur_frame_data);
    (moby->blend_rate) = rate;
    (moby->anim_flags) = (moby->anim_flags) & 0xFD;
    ((s8)moby->loop_sound) = (*(u8 *)((s8 *)(*(s8 **)(((s8 *)moby->pclass) + anim_offset + 0x48)) + 0x11));
}
