#ifndef GLOBALS_CAMERA_DEF_ENTRY_H
#define GLOBALS_CAMERA_DEF_ENTRY_H
#include "common.h"

/* One entry of g_camera_def_table: camera def array. */
typedef struct CameraDefEntry {
    /* 0x000 */ f32 unk_000;
    /* 0x004 */ f32 unk_004;
    /* 0x008 */ f32 unk_008;
    /* 0x00C */ s32 i_c;
    /* 0x010 */ f32 unk_010;
    /* 0x014 */ f32 unk_014;
    /* 0x018 */ f32 unk_018;
    /* 0x01C */ void *ent;
} CameraDefEntry;

#endif
