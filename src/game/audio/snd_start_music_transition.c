#include "common.h"
#include "structs/music.h"
#include "structs/disc_table.h"

extern int g_disc_table[];

extern void snd_PlayVAGStreamByLocEx_CB(int, int, int, int, int, int, int, int, int, int,
                         void (*)(int, long), unsigned long);

extern void request_store_result_move_to_done(int, long);

/* If the third stream channel is idle (handle 0) and table entry index is present, claim
   it (handle -1, state 1, crossfade 1, track, mode, 10 / 48000, volume) and start the
   entry (offset plus the table base) on it with flag 0x20; return 1 if it was started.
   The nested if/else with `return 1` after the join is RAC1's music_Transition: the
   success path ends in the call, so the call stays at the end of its block and the
   scheduler keeps retail's order. */
/* Starts a music track on the third stream channel if it is free and returns 1 when it started. */
int snd_start_music_transition(int track, int index, int mode, int volume)
{
    MusicStreamState *s = &g_music_state;
    DiscTable *d;
    long first;
    int offset;

    if (s->transition.handle == 0) {
        d = (DiscTable *)g_disc_table;
        offset = d->level_sounds[index].sector;
        if (offset) {
            s->transition.flags = mode;
            s->transition.handle = STREAM_PENDING;
            s->transition.track = track;
            s->transition.poll_interval = 10;
            s->transition.remaining_time = 48000;
            s->transition.state = STREAM_STARTING;
            s->transition.crossfade_enabled = 1;
            s->transition.volume = volume;
            first = offset + d->level_sound_base;
            snd_PlayVAGStreamByLocEx_CB(first, 0, 0, 0, (short)volume, 0, 1, 0, 0, 32,
                          request_store_result_move_to_done, (unsigned int)&s->transition);
        } else {
            return 0;
        }
    } else {
        return 0;
    }
    return 1;
}
