#ifndef PVARS_SPIDER_BOT_H
#define PVARS_SPIDER_BOT_H

#include "common.h"

/*
 * Class 2904 (MOBY_CLASS_SPIDER_BOT).
 * Its update: spider_bot_update.
 */
typedef struct SpiderBotVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ f32 stick_y;
    /* 0x14 */ f32 stick_x;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ u8 pad_1C[0x4];
    /* 0x20 */ s32 spider_bot_state;
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ u8 pad_2C[0x4];
    /* 0x30 */ f32 speed;
    /* 0x34 */ s32 unk_34;
    /* 0x38 */ f32 unk_38;
    /* 0x3C */ u8 pad_3C[0x1C];
    /* 0x58 */ f32 radius;
    /* 0x5C */ u8 pad_5C[0x4];
    /* 0x60 */ s32 unk_60;
} SpiderBotVars;

#endif /* PVARS_SPIDER_BOT_H */
