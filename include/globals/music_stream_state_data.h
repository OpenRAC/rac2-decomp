#ifndef GLOBALS_MUSIC_STREAM_STATE_DATA_H
#define GLOBALS_MUSIC_STREAM_STATE_DATA_H
#include "common.h"

/* One entry of g_music_stream_state. */
typedef struct MusicStreamStateData {
    /* 0x000 */ u8 pad_000[0x6C];
    /* 0x06C */ s16 time;
    /* 0x06E */ s16 unk_06E;
    /* 0x070 */ s16 unk_070;
    /* 0x072 */ s16 mode;
} MusicStreamStateData;

#endif
