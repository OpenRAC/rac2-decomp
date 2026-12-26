#include "common.h"
#include "structs/music.h"

extern MusicStreamState g_music_state;
extern int fast_dec_word_timer(void *);
extern void snd_start_music_stream_no_loop(int,int,int),snd_queue_music_transition_stream(int,int,int),snd_start_music_stream(int,int,int);
extern int snd_start_music_transition(int,int,int,int);
extern void snd_play_stream_by_id(int,int,int,int);
extern void snd_set_sound_params_cb(int,int,int,int,int,int,void (*)(int,long),long);
extern void request_store_result_once(int,long),snd_ContinueVAGStream(int),snd_update_music_channel(void *);
extern int snd_CheckLoadInProgress(int),load_start_disc_read(int,int,int);
extern void STUB_printf(void *);
extern char g_str_music_update_message_a[],g_str_music_update_message_b[],g_str_music_callback_message[];

/* Updates the music system each frame: starts, queues and cross-fades the primary, transition and secondary streams and starts or finishes the pending disc read (PAL). */
void snd_update_music_system_pal(void) {
    short requested_track;
    int fade_volume;
    int handle;
    short pending_state;

    if (g_music_state.updates_suspended != 0) {
        return;
    }
    if (!(g_music_state.primary.pause_flags & 0x8000) && !(g_music_state.primary.state & 0x8000)) {
        if (g_music_state.primary.handle == 0 && (g_music_state.primary.flags & 1) &&
            g_music_state.requested_track == -1) {
            snd_start_music_stream_no_loop(g_music_state.primary.track, (short)g_music_state.primary.flags,
                              g_music_state.primary.volume);
        } else if (g_music_state.primary.handle != 0) {
            if (g_music_state.primary.handle != STREAM_PENDING && g_music_state.primary.state == STREAM_IN_START) {
                snd_queue_music_transition_stream(g_music_state.primary.track, g_music_state.primary.flags,
                                       g_music_state.primary.volume);
            }
        }
    }
    if (fast_dec_word_timer(&g_music_state.retry_timer) != 0) {
        requested_track = g_music_state.requested_track;
        if (requested_track != -1 && g_music_state.crossfade_state == CROSSFADE_NONE) {
            if (g_music_state.primary.track != requested_track) {
                if (g_music_state.requested_transition_track == -1) {
                    if (g_music_state.primary.state & 0x8000) {
                        g_music_state.crossfade_state=CROSSFADE_LOAD;
                        g_music_state.primary.state=STREAM_STOP;
                    } else {
                        g_music_state.crossfade_interval=12;
                        g_music_state.transition.remaining_time=12;
                        g_music_state.crossfade_state=CROSSFADE_FADE_ALONE;
                    }
                    g_music_state.retry_timer=250;
                } else if (snd_start_music_transition(requested_track,g_music_state.requested_transition_track,g_music_state.primary.flags,g_music_state.primary.volume)) {
                    g_music_state.retry_timer=350;
                }
            } else {
                g_music_state.requested_track = -1;
            }
        }
    }
    if (g_music_state.queued_secondary_track >= 0) {
        if (g_music_state.secondary.handle != 0) {
            if ((unsigned short)g_music_state.secondary.state - 6 >= 2U) {
                g_music_state.secondary.state = STREAM_STOP;
            }
        } else {
            snd_play_stream_by_id(g_music_state.queued_secondary_track, 0, g_music_state.queued_volume, 0x400);
            g_music_state.queued_volume=0;
            g_music_state.queued_secondary_track = -1;
        }
    }
    if (g_music_state.primary.state != STREAM_TO_BODY && g_music_state.primary.handle != STREAM_PENDING &&
        !(g_music_state.primary.pause_flags & 0x8000) && !(g_music_state.primary.state & 0x8000) &&
        (g_music_state.requested_transition_track == -1 || (!(g_music_state.transition.pause_flags & 0x8000) && !(g_music_state.transition.state & 0x8000)))) {
        switch (g_music_state.crossfade_state) {
        case CROSSFADE_FADE_ALONE:
            fade_volume=g_music_state.primary.volume*g_music_state.transition.remaining_time/g_music_state.crossfade_interval;
            handle=g_music_state.primary.handle;
            g_music_state.primary.handle=STREAM_PENDING;
            snd_set_sound_params_cb(handle,5,fade_volume,0,0,0,request_store_result_once,(long)&g_music_state.primary.handle);
            if(fast_dec_word_timer(&g_music_state.transition.remaining_time)) { g_music_state.crossfade_state=CROSSFADE_LOAD; g_music_state.primary.state=STREAM_STOP; }
            break;
        case CROSSFADE_FADE_OUT:
            /* Fade the primary stream against the transition's remaining time. */
            fade_volume =
                g_music_state.primary.volume *
                (g_music_state.crossfade_interval -
                 (g_music_state.crossfade_remaining_time - g_music_state.transition.remaining_time)) /
                g_music_state.crossfade_interval;
            if (fade_volume <= 0 ||
                ((g_music_state.transition.state != STREAM_PLAYING ||
                  g_music_state.transition.crossfade_enabled == 0) &&
                 g_music_state.transition.handle == 0) ||
                (handle = g_music_state.primary.handle) == 0) {
                g_music_state.crossfade_state = CROSSFADE_LOAD;
                g_music_state.primary.state = STREAM_STOP;
            } else if (g_music_state.primary.state != STREAM_TO_BODY) {
                /* The callback receives the old handle; mark its slot pending before submission. */
                g_music_state.primary.handle = STREAM_PENDING;
                snd_set_sound_params_cb(handle, 5, fade_volume, 0, 0, 0, request_store_result_once,
                                        (long)&g_music_state.primary.handle);
            }
            break;
        case CROSSFADE_LOAD:
            if (g_music_state.primary.state == STREAM_NONE && (g_music_state.transition.crossfade_enabled != 0 ||
                                                   g_music_state.transition.handle == 0)) {
                snd_start_music_stream(g_music_state.requested_track, g_music_state.primary.flags,
                                    g_music_state.primary.volume);
                g_music_state.requested_track = -1;
                g_music_state.crossfade_state = CROSSFADE_WAIT;
            }
            break;
        case CROSSFADE_WAIT:
            if (g_music_state.primary.state == STREAM_READY) {
                if (g_music_state.transition.remaining_time < g_music_state.crossfade_interval ||
                    g_music_state.transition.state != STREAM_PLAYING ||
                    (g_music_state.transition.crossfade_enabled == 0 &&
                     g_music_state.transition.handle == 0)) {
                    snd_ContinueVAGStream(g_music_state.primary.handle);
                    g_music_state.primary.state = STREAM_IN_START;
                    g_music_state.crossfade_state = CROSSFADE_END;
                }
            }
            break;
        case CROSSFADE_END:
            if (g_music_state.transition.state != STREAM_PLAYING ||
                g_music_state.transition.crossfade_enabled == 0) {
                g_music_state.crossfade_state = CROSSFADE_NONE;
            }
            break;
        }
    }
    snd_update_music_channel(&g_music_state.primary.handle);
    snd_update_music_channel(&g_music_state.transition.handle);
    snd_update_music_channel(&g_music_state.secondary.handle);
    if (g_music_state.break_requested != 0) {
        STUB_printf(g_str_music_update_message_a);
        if (snd_CheckLoadInProgress(1) == 0) {
            g_music_state.read_state = CD_READ_IDLE;
            g_music_state.break_requested = 0;
            STUB_printf(g_str_music_update_message_b);
            if((void (*)(int, int))g_music_state.callback) { void (*cb)(int,int)=(void (*)(int, int))g_music_state.callback; int data=g_music_state.callback_data; g_music_state.callback=0; g_music_state.callback_data=0; STUB_printf(g_str_music_callback_message); cb(data,0); }
        }
    } else {
        pending_state = g_music_state.read_state;
        if (pending_state == 2) {
            g_music_state.read_state = CD_READ_IDLE;
            load_start_disc_read(g_music_state.read_dst, g_music_state.read_sector,
                                    g_music_state.read_sector_count);
            if (g_music_state.read_state == CD_READ_IDLE) {
                g_music_state.read_state = pending_state;
            }
        }
    }
}
