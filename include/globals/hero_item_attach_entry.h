#ifndef GLOBALS_HERO_ITEM_ATTACH_ENTRY_H
#define GLOBALS_HERO_ITEM_ATTACH_ENTRY_H
#include "common.h"
#include "structs/vector.h"

/* One entry of g_hero_joint_eases: Record[] attached rot pos. */
typedef struct HeroItemAttachEntry {
    /* 0x000 */ u8 pad_000[0x1];
    /* 0x001 */ u8 attached;
    /* 0x002 */ u8 pad_002[0x3E];
    /* 0x040 */ Vec4 rot;
    /* 0x050 */ Vec4 rot_vel;
    /* 0x060 */ Vec4 rot_target;
    /* 0x070 */ Vec4 pos;
    /* 0x080 */ Vec4 pos_vel;
    /* 0x090 */ Vec4 pos_target;
    /* 0x0A0 */ u8 pad_0A0[0x4];
    /* 0x0A4 */ f32 first;
    /* 0x0A8 */ f32 second;
    /* 0x0AC */ u8 pad_0AC[0x4];
} HeroItemAttachEntry;

#endif
