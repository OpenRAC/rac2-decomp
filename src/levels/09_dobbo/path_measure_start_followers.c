#include "names.h"
/* Measures the two path lists' segment lengths and restarts both followers on the first list when the speed is set. */
typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

extern u32 g_path_l09_table[];
extern f32 func_002EA630(u8 *a0, u8 *a1);
extern void func_0033EB48(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, f32 f12);

/* Stores each segment's length in two paths and sums each total, without the closing segment. If
   the start value at pvars+0x430 is nonzero, places two followers that fraction of the way
   along, else resets them to the start. */
void path_measure_start_followers(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 *points;
    s32 i;
    f32 segment_length;

    points = (u8 *)g_path_l09_table[*(u32 *)(pvars + 0x318)];
    *(f32 *)(pvars + 0x38C) = 0.0f;
    for (i = 0; i < *(s32 *)points; i++) {
        segment_length = func_002EA630(points + (i * 0x10 + 0x10),
                          points + (((i + 1) % *(s32 *)points) * 0x10 + 0x10));
        *(f32 *)(points + (i * 0x10 + 0x10) + 0xC) = segment_length;
        if (i != *(s32 *)points - 1)
            *(f32 *)(pvars + 0x38C) = *(f32 *)(pvars + 0x38C) + segment_length;
    }
    points = (u8 *)g_path_l09_table[*(u32 *)(pvars + 0x314)];
    *(f32 *)(pvars + 0x3B0) = 0.0f;
    for (i = 0; i < *(s32 *)points; i++) {
        segment_length = func_002EA630(points + (i * 0x10 + 0x10),
                          points + (((i + 1) % *(s32 *)points) * 0x10 + 0x10));
        *(f32 *)(points + (i * 0x10 + 0x10) + 0xC) = segment_length;
        if (i != *(s32 *)points - 1)
            *(f32 *)(pvars + 0x3B0) = *(f32 *)(pvars + 0x3B0) + segment_length;
    }
    if (*(f32 *)(pvars + 0x430) != 0.0f) {
        u8 *path = (u8 *)g_path_l09_table[*(u32 *)(pvars + 0x318)];
        *(u32 *)(pvars + 0x324) = 0;
        *(f32 *)(pvars + 0x3EC) = 0.0f;
        func_0033EB48((s32)path, (s32)(moby + 0x10), (s32)(pvars + 0x324), (s32)(pvars + 0x3EC),
                      *(short *)(pvars + 0x32A), *(f32 *)(pvars + 0x430) * *(f32 *)(pvars + 0x38C));
        *(f32 *)(pvars + 0x32C) = 0.0f;
        *(u32 *)(pvars + 0x320) = 0;
        /* Both followers are placed on the first path, the second one using the other path's
           total length. */
        func_0033EB48((s32)path, (s32)(moby + 0x10), (s32)(pvars + 0x320), (s32)(pvars + 0x32C),
                      *(short *)(pvars + 0x32A), *(f32 *)(pvars + 0x430) * *(f32 *)(pvars + 0x3B0));
    } else {
        *(u32 *)(pvars + 0x320) = 0;
        *(u32 *)(pvars + 0x324) = 0;
        *(f32 *)(pvars + 0x32C) = 0.0f;
        *(f32 *)(pvars + 0x3EC) = 0.0f;
    }
}
