#include "include_asm.h"
#include "common.h"
#include "structs/moby.h"

/* Small-data unit for func_L22_003A4938: the five-slot table at $gp+0x3C0
 * (20 bytes, hence the assembler's -G32) and the current slot right after it,
 * bounded by the count at 0x001B2AD4, read through the absolute macro form. */

extern int g_lane_check_index __attribute__((sda));
extern int g_lane_slot_list[5] __attribute__((sda));
extern int g_space_ship_lane_count[] MACRO_ADDR;
extern char *g_ship_path_table[];
extern void func_0032A1C8(void *, void *, int);
extern void func_002F3D60(void *, void *, float);
extern void func_002F3AB0(void *, void *, void *);
extern void func_002F3BB0(void *, void *, void *);
extern void func_002F3AF0(void *, void *, float);
extern void func_002F3A80(void *, void *, void *);
extern int WalkPathIsClear(void *, void *, void *);

typedef struct ScanSub {
    char pad[0x2A0];
    int record_ids[0];
} ScanSub;

/* Reading the slot through an accessor matters: its inlined block stays at
 * the top of the rotated while loop, so cse1 does not merge the loop's table
 * base with the pre-test's and retail's separate loop copy is kept. */
static inline int SlotAt(int i) {
    return g_lane_slot_list[i];
}

/* Advances the current slot round-robin to the next one not yet spent (-1),
 * giving up after a full turn. Two point pairs are built from the first and
 * last points of the slot's record, and the slot is marked spent once
 * func_L22_003A2780 accepts both pairs. */
/* Picks the next flight lane that has not been checked yet and tests whether it is clear to fly along. */
void space_ship_pick_next_lane_to_check(Moby *moby) {
    float left_start[4], right_start[4], left_end[4], right_end[4], right_offset[4], left_offset[4], direction[4], start_up[4], end_up[4], offset[4];
    char *vars;
    int previous_index = g_lane_check_index;
    char *lane_path;
    vars = moby->pvars;
    while (SlotAt(g_lane_check_index = (g_lane_check_index + 1) % g_space_ship_lane_count[0]) == -1) {
        if (previous_index == g_lane_check_index) return;
    }
    lane_path = g_ship_path_table[((ScanSub *)vars)->record_ids[g_lane_slot_list[g_lane_check_index]]];
    qcopy_nc(left_start, lane_path + 16);
    qcopy_nc(left_end, lane_path + *(int *)lane_path * 16);
    qcopy_nc(right_start, lane_path + 16);
    qcopy_nc(right_end, lane_path + *(int *)lane_path * 16);
    func_0032A1C8(left_start, start_up, 1);
    func_0032A1C8(left_end, end_up, 1);
    func_002F3D60(start_up, start_up, 1.0f);
    func_002F3D60(end_up, end_up, 1.0f);
    func_002F3AB0(direction, left_end, left_start);
    func_002F3BB0(right_offset, direction, start_up);
    func_002F3D60(right_offset, right_offset, -1.5f);
    func_002F3D60(left_offset, right_offset, -1.5f);
    func_002F3AF0(offset, start_up, *(float *)(vars + 0x114) + *(float *)(vars + 0x110));
    func_002F3A80(offset, offset, left_offset);
    func_002F3A80(left_start, left_start, offset);
    func_002F3AF0(offset, end_up, *(float *)(vars + 0x114) + *(float *)(vars + 0x110));
    func_002F3A80(offset, offset, left_offset);
    func_002F3A80(left_end, left_end, offset);
    func_002F3AF0(offset, start_up, *(float *)(vars + 0x114) + *(float *)(vars + 0x110));
    func_002F3A80(offset, offset, right_offset);
    func_002F3A80(right_start, right_start, offset);
    func_002F3AF0(offset, end_up, *(float *)(vars + 0x114) + *(float *)(vars + 0x110));
    func_002F3A80(offset, offset, right_offset);
    func_002F3A80(right_end, right_end, offset);
    if (WalkPathIsClear(moby, left_start, left_end) && WalkPathIsClear(moby, right_start, right_end))
        g_lane_slot_list[g_lane_check_index] = -1;
}
