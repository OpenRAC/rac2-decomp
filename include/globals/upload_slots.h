#ifndef GLOBALS_UPLOAD_SLOTS_H
#define GLOBALS_UPLOAD_SLOTS_H
#include "common.h"

/* One entry of g_upload_slots: Upload array by slot index. */
typedef struct UploadSlots {
    /* 0x000 */ u32 palette;
    /* 0x004 */ u16 zero;
    /* 0x006 */ u16 palette_address;
    /* 0x008 */ u32 image;
    /* 0x00C */ u8 width;
    /* 0x00D */ u8 height;
    /* 0x00E */ u16 image_address;
} UploadSlots;

#endif
