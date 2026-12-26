#ifndef GLOBALS_PART_TEX_BY_TYPE_DATA_H
#define GLOBALS_PART_TEX_BY_TYPE_DATA_H
#include "common.h"

/* The record of g_part_tex_l16_by_type: the pictures of each PARTICLE_* type (was g_scene_effect_material). */
typedef struct PartTexByTypeData {
    /* 0x000 */ u8 pad_000[0xD4];
    /* 0x0D4 */ u8 *material;
    /* 0x0D8 */ u8 pad_0D8[0x98];
    /* 0x170 */ u8 *fire_colors;
} PartTexByTypeData;

#endif
