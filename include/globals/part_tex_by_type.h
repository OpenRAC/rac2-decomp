#ifndef GLOBALS_PART_TEX_BY_TYPE_H
#define GLOBALS_PART_TEX_BY_TYPE_H
#include "common.h"

/* The record of g_part_tex_l00_by_type: the pictures of each PARTICLE_* type (was g_effect_definitions). */
typedef struct PartTexByType {
    /* 0x000 */ u8 unk_000[92];
    /* 0x05C */ u8 *texture;
    /* 0x060 */ u8 pad_060[0x4];
    /* 0x064 */ u8 *owner;
    /* 0x068 */ u8 pad_068[0x6C];
    /* 0x0D4 */ u8 *spark_colors;
    /* 0x0D8 */ u8 pad_0D8[0x20];
    /* 0x0F8 */ u8 *unk_0F8;
    /* 0x0FC */ u8 pad_0FC[0x70];
    /* 0x16C */ u8 *burst_colors;
    /* 0x170 */ u8 *fire_colors;
} PartTexByType;

#endif
