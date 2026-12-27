#ifndef GLOBALS_HERO_MOBY_DEFAULT_H
#define GLOBALS_HERO_MOBY_DEFAULT_H
#include "common.h"

/* The scene that runs while a level loads, and the mobys it needs (g_hero_moby_default). */
typedef struct HeroMobyDefault {
    /* 0x000 */ struct Moby *object;
    /* 0x004 */ u8 pad_004[0x4];
    /* 0x008 */ s32 unk_008;
    /* 0x00C */ s16 pad0_c[2];
    /* 0x010 */ struct Moby *hero;
    /* 0x014 */ struct Moby *companion;
    /* 0x018 */ s32 format;
    /* 0x01C */ s32 ship_class_slot; /* the slot of the class of the ship, the last one that is loaded */
    /* 0x020 */ s16 mode;
    /* 0x022 */ s16 frame;
    /* 0x024 */ s16 unk_024;
    /* 0x026 */ s16 skip;
    /* 0x028 */ s16 reset;
    /* 0x02A */ s16 active;
    /* 0x02C */ s16 flag;
    /* 0x02E */ s16 disc_file; /* row of the disc files that is loaded */
    /* 0x030 */ s32 audio;
    /* 0x034 */ u8 pad_034[0x4];
    /* 0x038 */ u64 draw_packet; /* goes to the first entry of g_tex_draw_packets */
    /* 0x040 */ s32 ship_path; /* this and the next two come from the settings of the level */
    /* 0x044 */ s32 ship_camera_start_cuboid;
    /* 0x048 */ s32 ship_camera_end_cuboid;
    /* 0x04C */ u8 pad_04C[0x18];
    /* 0x064 */ s32 scene; /* one of 0 to 3 at random; 4: the last one */
    /* 0x068 */ s32 phase;
} HeroMobyDefault;

#endif
