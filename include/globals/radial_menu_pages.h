#ifndef GLOBALS_RADIAL_MENU_PAGES_H
#define GLOBALS_RADIAL_MENU_PAGES_H
#include "common.h"

/* One entry of g_radial_menu_pages: slot tables indexed by page (was gRadialMenuPages). */
typedef struct RadialMenuPages {
    /* 0x000 */ s32 icon;
    /* 0x004 */ s32 frame;
    /* 0x008 */ s32 unk_008;
    /* 0x00C */ s32 f_c;
    /* 0x010 */ s32 unk_010;
    /* 0x014 */ s32 unk_014;
    /* 0x018 */ s32 item;
} RadialMenuPages;

#endif
