#ifndef GLOBALS_DISC_PLAYER_SEQ_STATE_H
#define GLOBALS_DISC_PLAYER_SEQ_STATE_H
#include "common.h"

/* The record of g_disc_player_seq_state: SeqState row frame ready. */
typedef struct DiscPlayerSeqState {
    /* 0x000 */ s32 buffers[7];
    /* 0x01C */ s16 buffer_index;
    /* 0x01E */ s16 frame;
    /* 0x020 */ s16 row;
    /* 0x022 */ s16 subrow;
    /* 0x024 */ s16 ready;
    /* 0x026 */ s16 state;
    /* 0x028 */ s32 timer;
    /* 0x02C */ u8 pad_02C[0x340];
    /* 0x36C */ s32 step;
    /* 0x370 */ s32 base;
    /* 0x374 */ f32 duration;
    /* 0x378 */ f32 rate;
    /* 0x37C */ s32 repeats;
    /* 0x380 */ f32 speed;
    /* 0x384 */ s32 limit;
} DiscPlayerSeqState;

#endif
