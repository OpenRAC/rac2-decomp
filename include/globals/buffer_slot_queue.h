#ifndef GLOBALS_BUFFER_SLOT_QUEUE_H
#define GLOBALS_BUFFER_SLOT_QUEUE_H
#include "common.h"

/* The record of g_buffer_slot_queue: cursor start count queue. */
typedef struct BufferSlotQueue {
    /* 0x000 */ s32 start;
    /* 0x004 */ s32 end;
    /* 0x008 */ s32 rpc_client[10];
    /* 0x030 */ s32 cursor;
    /* 0x034 */ s32 count;
    /* 0x038 */ s32 extra;
} BufferSlotQueue;

#endif
