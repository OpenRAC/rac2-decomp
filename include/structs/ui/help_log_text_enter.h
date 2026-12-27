#ifndef STRUCTS_UI_HELP_LOG_TEXT_ENTER_H
#define STRUCTS_UI_HELP_LOG_TEXT_ENTER_H

#include "common.h"

typedef struct {
    MenuScreen screen;
    u8 pad_30[8];
    s32 saved_count; /* 0x38 */
    u8 pad_3C[0x14];
    s32 state; /* 0x50: 0 = wait for the disc, 1 = reading, 3 = no read */
    s32 saved_base; /* 0x54: 0 = nothing was replaced */
} HelpLogText;

/* The loader object of help_log_text_enter_pal: its flags, the entry table it replaced and its state. */
typedef struct {
    char pad00[0x10];
    int flags;
    char pad14[0x38 - 0x14];
    int saved_count;
    char pad3C[0x50 - 0x3C];
    int state;
    int saved_base;
} Loader;

/* Menu list draw: one text row per entry with selection colours, check boxes and an
   optional second line. */
typedef struct {
    short fields[12];
} MenuTextRectangle;

#endif
