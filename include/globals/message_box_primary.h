#ifndef GLOBALS_MESSAGE_BOX_PRIMARY_H
#define GLOBALS_MESSAGE_BOX_PRIMARY_H
#include "common.h"

/* The record of g_message_box_primary, g_message_box_secondary: MenuBox copy. */
typedef struct MessageBoxPrimary {
    /* 0x000 */ s16 unk_000;
    /* 0x002 */ u16 unk_002;
    /* 0x004 */ s16 unk_004;
    /* 0x006 */ s16 unk_006;
    /* 0x008 */ s16 unk_008;
    /* 0x00A */ s16 f0_a;
    /* 0x00C */ s16 f0_c;
    /* 0x00E */ s16 unk_00E;
    /* 0x010 */ s16 unk_010;
    /* 0x012 */ u16 flags;
    /* 0x014 */ s16 unk_014;
    /* 0x016 */ s16 unk_016;
} MessageBoxPrimary;

#endif
