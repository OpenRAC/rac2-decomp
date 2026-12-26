#include "common.h"
#include "pvars/space_ship.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/collision.h"
#include "game/gameplay.h"

/* Small-data unit for space_ship_pick_next_lane_to_check: the five-slot table at $gp+0x3C0
 * (20 bytes, hence the assembler's -G32) and the current slot right after it,
 * bounded by the count at 0x001B2AD4, read through the absolute macro form. */

extern int g_lane_check_index __attribute__((sda));
extern int g_lane_slot_list[5] __attribute__((sda));
extern int g_space_ship_lane_count[] MACRO_ADDR;
extern char *g_ship_path_table[];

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
 * WalkPathIsClear accepts both pairs. */
/* Picks the next flight lane that has not been checked yet and tests whether it is clear to fly along. */
void space_ship_pick_next_lane_to_check(Moby *moby) {
    float left_start[4], right_start[4], left_end[4], right_end[4], right_offset[4], left_offset[4], direction[4], start_up[4], end_up[4], offset[4];
    SpaceShipVars *vars;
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
    gravity_get_up_direction(left_start, start_up, 1);
    gravity_get_up_direction(left_end, end_up, 1);
    vec_scale_to_length(start_up, start_up, 1.0f);
    vec_scale_to_length(end_up, end_up, 1.0f);
    FastVecSub(direction, left_end, left_start);
    FastVecCross(right_offset, direction, start_up);
    vec_scale_to_length(right_offset, right_offset, -1.5f);
    vec_scale_to_length(left_offset, right_offset, -1.5f);
    FastVecScale(offset, start_up, vars->move.clearance + vars->move.radius);
    FastVecAdd(offset, offset, left_offset);
    FastVecAdd(left_start, left_start, offset);
    FastVecScale(offset, end_up, vars->move.clearance + vars->move.radius);
    FastVecAdd(offset, offset, left_offset);
    FastVecAdd(left_end, left_end, offset);
    FastVecScale(offset, start_up, vars->move.clearance + vars->move.radius);
    FastVecAdd(offset, offset, right_offset);
    FastVecAdd(right_start, right_start, offset);
    FastVecScale(offset, end_up, vars->move.clearance + vars->move.radius);
    FastVecAdd(offset, offset, right_offset);
    FastVecAdd(right_end, right_end, offset);
    if (WalkPathIsClear(moby, left_start, left_end) && WalkPathIsClear(moby, right_start, right_end))
        g_lane_slot_list[g_lane_check_index] = -1;
}
