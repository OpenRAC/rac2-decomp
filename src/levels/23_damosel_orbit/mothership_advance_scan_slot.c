#include "common.h"
#include "structs/moby.h"
#include "pvars/mothership.h"
#include "vector_math.h"
#include "game/collision.h"

/* Small-data unit for mothership_advance_scan_slot: the five-slot table at $gp+0x2668
 * (20 bytes, hence the assembler's -G32) and the current slot right after it,
 * bounded by the count at 0x001B38C0, read through the absolute macro form. */

extern int g_mothership_scan_slot_index __attribute__((sda));
extern int g_mothership_scan_slots __attribute__((sda));
extern int g_mothership_slot_count MACRO_ADDR;
extern int *g_path_lists[];
extern int mothership_check_clear_path(void *, void *, void *);

typedef struct ScanSub {
    char pad[0x230];
    int record_ids[0];
} ScanSub;

/* Reading the slot through an accessor matters: its inlined block stays at
 * the top of the rotated while loop, so cse1 does not merge the loop's table
 * base with the pre-test's and retail's separate loop copy is kept. */
static inline int SlotAt(int i) {
    return (&g_mothership_scan_slots)[i];
}

/* Advances the current slot round-robin to the next one not yet spent (-1),
 * giving up after a full turn. Two point pairs are built from the first and
 * last points of the slot's record, and the slot is marked spent once
 * mothership_check_clear_path accepts both pairs. */
void mothership_advance_scan_slot(Moby *moby) {
    float start_a[4], start_b[4], end_a[4], end_b[4], side_b[4], side_a[4], span[4], start_dir[4], end_dir[4], scratch[4];
    MothershipVars *vars;
    int start_slot = g_mothership_scan_slot_index;
    char *rec;
    vars = moby->pvars;
    while (SlotAt(g_mothership_scan_slot_index = (g_mothership_scan_slot_index + 1) % g_mothership_slot_count) == -1) {
        if (start_slot == g_mothership_scan_slot_index) return;
    }
    rec = (char *)g_path_lists[vars->path_ids[(&g_mothership_scan_slots)[g_mothership_scan_slot_index]]];
    qcopy_nc(start_a, rec + 16);
    qcopy_nc(end_a, rec + *(int *)rec * 16);
    qcopy_nc(start_b, rec + 16);
    qcopy_nc(end_b, rec + *(int *)rec * 16);
    gravity_get_up_direction(start_a, start_dir, 1);
    gravity_get_up_direction(end_a, end_dir, 1);
    vec_scale_to_length(start_dir, start_dir, 1.0f);
    vec_scale_to_length(end_dir, end_dir, 1.0f);
    FastVecSub(span, end_a, start_a);
    FastVecCross(side_b, span, start_dir);
    vec_scale_to_length(side_b, side_b, -1.5f);
    vec_scale_to_length(side_a, side_b, -1.5f);
    FastVecScale(scratch, start_dir, vars->move.clearance + vars->move.radius);
    FastVecAdd(scratch, scratch, side_a);
    FastVecAdd(start_a, start_a, scratch);
    FastVecScale(scratch, end_dir, vars->move.clearance + vars->move.radius);
    FastVecAdd(scratch, scratch, side_a);
    FastVecAdd(end_a, end_a, scratch);
    FastVecScale(scratch, start_dir, vars->move.clearance + vars->move.radius);
    FastVecAdd(scratch, scratch, side_b);
    FastVecAdd(start_b, start_b, scratch);
    FastVecScale(scratch, end_dir, vars->move.clearance + vars->move.radius);
    FastVecAdd(scratch, scratch, side_b);
    FastVecAdd(end_b, end_b, scratch);
    if (mothership_check_clear_path(moby, start_a, end_a) && mothership_check_clear_path(moby, start_b, end_b))
        (&g_mothership_scan_slots)[g_mothership_scan_slot_index] = -1;
}
