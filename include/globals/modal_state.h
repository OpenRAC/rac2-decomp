#ifndef GLOBALS_MODAL_STATE_H
#define GLOBALS_MODAL_STATE_H
#include "common.h"

struct MenuPage;

/* The record of g_modal_state: modal dialog state blob. */
typedef struct ModalState {
    /* 0x000 */ f32 camera_position[4];
    /* 0x010 */ f32 camera_angles[4];
    /* 0x020 */ f32 return_position[4];
    /* 0x030 */ f32 return_angles[4];
    /* 0x040 */ s32 mode;
    /* 0x044 */ s32 countdown;
    /* 0x048 */ u8 pad_048[0xC];
    /* 0x054 */ struct MenuPage *selection;
    /* 0x058 */ s32 phase;
    /* 0x05C */ s32 elapsed;
    /* 0x060 */ s32 input_delay;
    /* 0x064 */ u8 pad_064[0x4];
    /* 0x068 */ s32 pending;
    /* 0x06C */ f32 fraction;
    /* 0x070 */ f32 angle;
    /* 0x074 */ u8 pad_074[0x8];
    /* 0x07C */ s16 timer;
    /* 0x07E */ s16 camera_active;
    /* 0x080 */ s32 saved_value;
    /* 0x084 */ s16 result;
    /* 0x086 */ s16 unk_086;
    /* 0x088 */ s32 enabled;
    /* 0x08C */ u32 accept_mask;
    /* 0x090 */ u32 cancel_mask;
    /* 0x094 */ s32 game_state;
} ModalState;

#endif
