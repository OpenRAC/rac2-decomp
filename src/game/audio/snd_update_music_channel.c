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

extern void snd_stop_sound(int);
extern void snd_SoundIsStillPlaying_CB(int, s8 *, long);
extern void snd_PauseVAGStream(int);
extern void snd_ContinueVAGStream(int);
extern void snd_GetVAGStreamTimeRemaining_CB(int, s8 *, long);
extern void snd_IsVAGStreamBuffered_CB(int, s8 *, long);
extern int FastDecTimer(s16 *);
extern s8 music_channel_ready_callback[], request_store_result_once[], music_remaining_time_callback[];

/* Looks after one channel: stops it, pauses it or lets it go on, and asks the driver whether it is loaded, how much is
   left of it and whether it still plays. */
void snd_update_music_channel(MusicStreamChannel *channel) {
    int stream;

    if (channel->state != STREAM_TO_BODY && channel->handle != 0 && channel->handle != STREAM_PENDING) {
        if (channel->state == STREAM_STOP) {
            if (channel->handle != 0) {
                snd_stop_sound(channel->handle);
                channel->state = STREAM_STOPPING;
            } else {
                channel->state = STREAM_NONE;
            }
        } else if (channel->state == STREAM_STOPPING) {
            if (channel->handle == 0) {
                channel->state = STREAM_NONE;
            }
        }
        if (channel->handle == 0) {
            goto done;
        }
        if (channel->pause_flags & STREAM_PAUSED_BIT) {
            if (!(channel->state & STREAM_PAUSED_BIT)) {
                snd_PauseVAGStream(channel->handle);
                channel->state |= STREAM_PAUSED_BIT;
            }
            if (FastDecTimer(&channel->pause_timer) == 2) {
                channel->pause_flags = STREAM_UNPAUSED;
            }
        } else if (channel->state & STREAM_PAUSED_BIT) {
            snd_ContinueVAGStream(channel->handle);
            channel->state ^= STREAM_PAUSED_BIT;
        }
        if (channel->state & STREAM_PAUSED_BIT) {
            goto done;
        }
        if (channel->state == STREAM_STARTING || channel->state == STREAM_IN_START ||
            channel->state == STREAM_TO_BODY) {
            goto done;
        }
        if (channel->state != STREAM_BUFFERING && channel->state != STREAM_READY) {
            /* The answer puts the number back, or 0 when it is over. */
            stream = channel->handle;
            channel->handle = STREAM_PENDING;
            snd_GetVAGStreamTimeRemaining_CB(stream, music_remaining_time_callback, (long)(unsigned int)channel);
            snd_SoundIsStillPlaying_CB(stream, request_store_result_once, (long)(unsigned int)channel);
            goto done;
        }
        if (channel->handle != STREAM_PENDING && channel->state == STREAM_BUFFERING) {
            snd_IsVAGStreamBuffered_CB(channel->handle, music_channel_ready_callback, (long)(unsigned int)channel);
        }
    } else if (channel->state == STREAM_ENDED || channel->handle == 0) {
        channel->state = STREAM_NONE;
    }
done:
    if (channel->state == STREAM_NONE) {
        channel->track = -1;
    }
}
