#ifndef PVARS_LIGHT_CONTROLLER_H
#define PVARS_LIGHT_CONTROLLER_H

#include "common.h"

/*
 * Class 4407.
 * Its update: light_controller_update.
 */
typedef struct LightControllerVars {
    /* 0x00 */ s32 group; /* 0x00: index of the id list in g_instance_groups_l04 */
    /* 0x04 */ s32 flags; /* 0x04 */
    /* 0x08 */ s32 mode; /* 0x08 */
    /* 0x0C */ u8 pad_0C[0x4];
    /* 0x10 */ f32 band[4]; /* 0x10 */
    /* 0x20 */ f32 scale; /* 0x20 */
    /* 0x24 */ f32 dir_in[3]; /* 0x24 */
    /* 0x30 */ f32 gain; /* 0x30 */
    /* 0x34 */ s32 rgba_a[4]; /* 0x34 */
    /* 0x44 */ s32 rgba_b[4]; /* 0x44 */
    /* 0x54 */ f32 off_in[3]; /* 0x54 */
    /* 0x60 */ f32 radius; /* 0x60 */
    /* 0x64 */ f32 fade_start; /* 0x64 */
    /* 0x68 */ f32 fade_end; /* 0x68 */
    /* 0x6C */ f32 off2_in[3]; /* 0x6C */
    /* 0x78 */ f32 reach; /* 0x78 */
    /* 0x7C */ u8 pad_7C[0x4];
    /* 0x80 */ s32 trigger; /* 0x80 */
    /* 0x84 */ u8 alpha; /* 0x84 */
    /* 0x85 */ u8 pad_85[0xB];
    /* 0x90 */ f32 dir[4]; /* 0x90 */
    /* 0xA0 */ f32 off[4]; /* 0xA0 */
    /* 0xB0 */ f32 off2[4]; /* 0xB0 */
    /* 0xC0 */ s32 color_a; /* 0xC0 */
    /* 0xC4 */ s32 color_b; /* 0xC4 */
    /* 0xC8 */ u8 pad_C8[0x18];
    /* 0xE0 */ f32 time; /* 0xE0 */
    /* 0xE4 */ f32 period; /* 0xE4 */
    /* 0xE8 */ f32 step; /* 0xE8 */
} LightControllerVars;

#endif /* PVARS_LIGHT_CONTROLLER_H */
