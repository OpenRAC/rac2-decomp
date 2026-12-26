#ifndef GLOBALS_EFFECT_PATH_NODE_ENTRY_H
#define GLOBALS_EFFECT_PATH_NODE_ENTRY_H
#include "common.h"

/* One entry of g_effect_path_node_table: node slots with next/used. */
typedef struct EffectPathNodeEntry {
    /* 0x000 */ f32 pos[3];
    /* 0x00C */ s32 used;
    /* 0x010 */ s32 particle;
    /* 0x014 */ u8 links[8];
} EffectPathNodeEntry;

#endif
