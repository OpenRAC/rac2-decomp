#ifndef GLOBALS_R1_D0015B640_H
#define GLOBALS_R1_D0015B640_H
#include "common.h"

/* One entry of r1_D_0015B640. */
typedef struct R1D0015b640 {
    /* 0x000 */ s8 unk_000[4];
    /* 0x004 */ s32 is_linked;
    /* 0x008 */ s32 link_handle;
    /* 0x00C */ char *dma_buffer;
    /* 0x010 */ s8 button_slots[800];
} R1D0015b640;

#endif
