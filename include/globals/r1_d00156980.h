#ifndef GLOBALS_R1_D00156980_H
#define GLOBALS_R1_D00156980_H
#include "common.h"

/* The record of fs_rpc_send_buffer. */
typedef struct R1D00156980 {
    /* 0x000 */ s32 sema;
    /* 0x004 */ s32 result;
    /* 0x008 */ s32 size;
    /* 0x00C */ s32 handle;
    /* 0x010 */ s32 unk_010;
} R1D00156980;

#endif
