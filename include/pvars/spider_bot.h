#ifndef PVARS_SPIDER_BOT_H
#define PVARS_SPIDER_BOT_H

#include "common.h"

/* Moby.state */
enum SpiderBotState {
    SPIDER_BOT_IS_THROWN = 1, /* and grows */
    SPIDER_BOT_LANDS = 2,
    SPIDER_BOT_WALKS = 3, /* the hero steers it */
    SPIDER_BOT_FALLS = 4,
    SPIDER_BOT_EXPLODES = 5,
    SPIDER_BOT_HAS_EXPLODED = 6, /* the camera stays for a moment */
    SPIDER_BOT_IS_STOPPED = 7,
    SPIDER_BOT_IS_REMOVED = 8,
    SPIDER_BOT_STARTS_TO_EXPLODE = 9
};

/*
 * Class 2904 (MOBY_CLASS_SPIDER_BOT).
 * Its update: spider_bot_update.
 */
typedef struct SpiderBotVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ f32 stick_y;
    /* 0x14 */ f32 stick_x;
    /* 0x18 */ f32 step_length;
    /* 0x1C */ u8 pad_1C[0x4];
    /* 0x20 */ s32 spider_bot_state;
    /* 0x24 */ f32 body_radius;
    /* 0x28 */ s32 is_silent;
    /* 0x2C */ u8 pad_2C[0x4];
    /* 0x30 */ f32 speed;
    /* 0x34 */ s32 can_move;
    /* 0x38 */ f32 turn_step;
    /* 0x3C */ u8 pad_3C[0x1C];
    /* 0x58 */ f32 radius;
    /* 0x5C */ u8 pad_5C[0x4];
    /* 0x60 */ s32 unk_60;
} SpiderBotVars;

#endif /* PVARS_SPIDER_BOT_H */
