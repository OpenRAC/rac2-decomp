#ifndef MUSIC_H
#define MUSIC_H

/* The music streamer: three streams (music, speech, and the bridge between two tracks) and what they wait for.
 *
 * rac1-decomp's include/structs/music.h with the changes of RAC2: callbacks for a read, a queued volume, and tracks
 * of 16 bits. */

#include "common.h"

/* MusicStreamChannel.state. The sound engine never frees a channel at once: STREAM_STOP asks for it. */
enum StreamState {
    STREAM_NONE = 0,
    STREAM_STARTING = 1,
    STREAM_BUFFERING = 2,
    STREAM_READY = 3, /* loaded and paused: speech waits for continue_audio_stream_if_ready, music for the bridge */
    STREAM_PLAYING = 4,
    STREAM_STOP = 5,
    STREAM_STOPPING = 6,
    STREAM_ENDED = 7,
    STREAM_IN_START = 8, /* the start of a music track plays */
    STREAM_TO_BODY = 9 /* the main part of the track is asked for, to follow the start */
};

/* MusicStreamChannel.handle while the sound driver has not answered. */
#define STREAM_PENDING 0xFFFFFFFF

/* MusicStreamChannel.flags */
#define TRACK_REPEATS 1

/* MusicStreamChannel.pause_flags. The state has the same bit while the stream stands still. */
#define STREAM_PAUSED -0x8000
#define STREAM_PAUSED_BIT 0x8000 /* to test it */
#define STREAM_UNPAUSED 4

/* MusicStreamState.crossfade_state: the change from one music track to another. */
enum CrossfadeState {
    CROSSFADE_NONE = 0,
    CROSSFADE_BRIDGE_STARTS = 1, /* set by the answer of the sound driver */
    CROSSFADE_FADE_OUT = 2,
    CROSSFADE_LOAD = 3,
    CROSSFADE_WAIT = 4,
    CROSSFADE_END = 5,
    CROSSFADE_FADE_ALONE = 6 /* there is no bridge: the old track fades out in 15 frames */
};

/* MusicStreamState.read_state */
enum CdReadState { CD_READ_IDLE = 0, CD_READ_BUSY = 1, CD_READ_AGAIN = 2 /* it failed */ };

typedef struct MusicStreamChannel {
    u32 handle; /* 0x00: the number that the sound driver gave the stream; STREAM_PENDING; 0: free */
    s16 track; /* 0x04 */
    s16 volume; /* 0x06 */
    s16 flags; /* 0x08: TRACK_... */
    s16 state; /* 0x0A: enum StreamState */
    s16 pause_flags; /* 0x0C: STREAM_PAUSED or STREAM_UNPAUSED */
    s16 pause_timer; /* 0x0E: frames until it goes on by itself */
    s16 crossfade_enabled; /* 0x10: the answer about the remaining time starts the crossfade */
    s16 pad_12;
    s32 poll_interval; /* 0x14 */
    s32 remaining_time; /* 0x18: set by the answer of the sound driver */
    void *object; /* 0x1C: the moby that speaks */
    s32 slot; /* 0x20: its voice in SoundVoices.voices */
} MusicStreamChannel;

/* g_music_state */
typedef struct MusicStreamState {
    s32 unk_00;
    s16 read_state; /* 0x04: enum CdReadState */
    u8 break_requested; /* 0x06 */
    u8 updates_suspended; /* 0x07: set around the change to another level */
    s32 read_sector; /* 0x08 */
    s32 unk_0C;
    s32 read_sector_count; /* 0x10 */
    s32 read_dst; /* 0x14 */
    void (*callback)(s32, s32); /* 0x18: runs when the read is done */
    s32 callback_data; /* 0x1C */
    s32 unk_20;
    s32 queued_secondary_track; /* 0x24: speech to load, -1 = none */
    s32 queued_volume; /* 0x28: for that speech */
    s16 crossfade_state; /* 0x2C: enum CrossfadeState */
    s16 pad_2E;
    s32 crossfade_remaining_time; /* 0x30: of the bridge, when the fade began */
    s32 crossfade_interval; /* 0x34: how long the old track fades */
    s32 retry_timer; /* 0x38: frames; no other track starts to replace the music before that */
    s16 requested_track; /* 0x3C: -1 = none */
    s16 requested_transition_track; /* 0x3E: the bridge to it, -1 = none */
    s32 unk_40; /* how the disc is read (assumed) */
    MusicStreamChannel primary; /* 0x44: the music */
    MusicStreamChannel secondary; /* 0x68: speech */
    MusicStreamChannel transition; /* 0x8C: the bridge */
} MusicStreamState; /* 0xB0 */

extern MusicStreamState g_music_state;

#endif /* MUSIC_H */
