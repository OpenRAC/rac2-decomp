#ifndef GLOBALS_REQUEST_QUEUE_DATA_H
#define GLOBALS_REQUEST_QUEUE_DATA_H
#include "common.h"

/* The record of g_request_queue_l16: req push queue. */
typedef struct RequestQueueData {
    /* 0x000 */ u8 pad_000[0x30];
    /* 0x030 */ s32 unk_030;
    /* 0x034 */ s32 unk_034;
    /* 0x038 */ s32 unk_038;
    /* 0x03C */ s32 unk_03C;
    /* 0x040 */ s32 unk_040;
    /* 0x044 */ s32 unk_044;
} RequestQueueData;

#endif
