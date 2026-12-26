#include "common.h"
#include "pvars/patrol_drone.h"
#include "structs/moby.h"

/* Measures the two path lists' segment lengths and restarts both followers on the first list when the speed is set. */

extern u32 g_path_l09_table[];
extern f32 func_002EA630(u8 *a0, u8 *a1);
extern void func_0033EB48(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, f32 f12);

/* Stores each segment's length in two paths and sums each total, without the closing segment. If
   the start value at pvars+0x430 is nonzero, places two followers that fraction of the way
   along, else resets them to the start. */
void path_measure_start_followers(Moby *moby) {
    PatrolDroneVars *pvars = moby->pvars;
    u8 *points;
    s32 i;
    f32 segment_length;

    points = (u8 *)g_path_l09_table[(u32)pvars->path];
    pvars->path_distance = 0.0f;
    for (i = 0; i < *(s32 *)points; i++) {
        segment_length = func_002EA630(points + (i * 0x10 + 0x10),
                          points + (((i + 1) % *(s32 *)points) * 0x10 + 0x10));
        *(f32 *)(points + (i * 0x10 + 0x10) + 0xC) = segment_length;
        if (i != *(s32 *)points - 1)
            pvars->path_distance = pvars->path_distance + segment_length;
    }
    points = (u8 *)g_path_l09_table[(u32)pvars->start_path];
    pvars->goal_distance = 0.0f;
    for (i = 0; i < *(s32 *)points; i++) {
        segment_length = func_002EA630(points + (i * 0x10 + 0x10),
                          points + (((i + 1) % *(s32 *)points) * 0x10 + 0x10));
        *(f32 *)(points + (i * 0x10 + 0x10) + 0xC) = segment_length;
        if (i != *(s32 *)points - 1)
            pvars->goal_distance = pvars->goal_distance + segment_length;
    }
    if (pvars->path_side != 0.0f) {
        u8 *path = (u8 *)g_path_l09_table[(u32)pvars->path];
        pvars->save = 0;
        pvars->keep = 0.0f;
        func_0033EB48((s32)path, (s32)moby->position, (s32)&pvars->save, (s32)&pvars->keep,
                      pvars->wrap, pvars->path_side * pvars->path_distance);
        pvars->point_fraction = 0.0f;
        pvars->point_index = 0;
        /* Both followers are placed on the first path, the second one using the other path's
           total length. */
        func_0033EB48((s32)path, (s32)moby->position, (s32)&pvars->point_index, (s32)&pvars->point_fraction,
                      pvars->wrap, pvars->path_side * pvars->goal_distance);
    } else {
        pvars->point_index = 0;
        pvars->save = 0;
        pvars->point_fraction = 0.0f;
        pvars->keep = 0.0f;
    }
}
