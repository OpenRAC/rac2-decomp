#ifndef STRUCTS_MOB_LIST_H
#define STRUCTS_MOB_LIST_H

#include "structs/moby.h"

/* The mobys of a scene, and what the scene does now. */
typedef struct MobList {
    /* 0x000 */ u8 pad_000[0x30];
    /* 0x030 */ s32 mode;
    /* 0x034 */ s32 frame;
    /* 0x038 */ u8 pad_038[0xC];
    /* 0x044 */ s16 count;
    /* 0x046 */ u8 pad_046[0x146];
    /* 0x18C */ Moby *mobs[1]; /* count of them */
} MobList;

#endif /* STRUCTS_MOB_LIST_H */
