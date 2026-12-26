#ifndef GLOBALS_BOLT_COLLECTION_CHECKPOINT_H
#define GLOBALS_BOLT_COLLECTION_CHECKPOINT_H
#include "common.h"

/* The record of g_bolt_collection_checkpoint, g_bolt_collection_table: checkpoint copy of table. */
typedef struct BoltCollectionCheckpoint {
    /* 0x000 */ s32 active;
    /* 0x004 */ u8 pad_004[0xC];
    /* 0x010 */ f32 unk_010[4];
    /* 0x020 */ f32 unk_020[4];
    /* 0x030 */ s32 obj_a;
    /* 0x034 */ s32 obj_b;
    /* 0x038 */ s32 unk_038;
    /* 0x03C */ u8 unk_03C[6];
    /* 0x042 */ u8 pad_042[0x2];
    /* 0x044 */ f32 values[4];
    /* 0x054 */ s32 mode;
    /* 0x058 */ void *object;
    /* 0x05C */ s32 count;
    /* 0x060 */ u8 pad_060[0xC04];
    /* 0xC64 */ s32 other_count;
    /* 0xC68 */ s32 other_word;
} BoltCollectionCheckpoint;

#endif
