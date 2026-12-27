#include "common.h"


/* A list of the occlusion grid: the first cell it has, how many, and one entry for each: in the first list the place of
   the list for that z, in the second of the list for that y, both in words from the start of the grid (0 none), in the
   third the number of the record (OCCLUSION_NONE none). */
#define LIST_START 0
#define LIST_COUNT 1
#define LIST_ENTRIES 2
#define OCCLUSION_NONE 65535
#define OCCLUSION_RECORD_BYTES 128
extern char *g_occlusion_grid_l06 MACRO_ADDR;

/* The nested lookup table is bound independently in each program. */
/* Finds the visibility data for a grid cell using three nested lookups. Returns 0 if the cell has none. */
/* rac1-decomp src/overlays/shared/debug_menu_and_text.c: OcclGrid_Lookup() */
int vis_find_cell_data(int x, int y, int z) {
    char *grid = g_occlusion_grid_l06;
    char *records = grid + *(int *)grid;
    unsigned short *list = (unsigned short *)(grid + 4);
    int row_z, row_y, row_x;

    row_z = z - list[LIST_START];
    if (row_z < 0)
        return 0;
    if (row_z >= list[LIST_COUNT])
        return 0;
    if (list[row_z + LIST_ENTRIES] == 0)
        return 0;
    list = (unsigned short *)(grid + list[row_z + LIST_ENTRIES] * 4);
    row_y = y - list[LIST_START];
    if (row_y < 0)
        return 0;
    if (row_y >= list[LIST_COUNT])
        return 0;
    if (list[row_y + LIST_ENTRIES] == 0)
        return 0;
    list = (unsigned short *)(grid + list[row_y + LIST_ENTRIES] * 4);
    row_x = x - list[LIST_START];
    if (row_x < 0 || row_x >= list[LIST_COUNT])
        return 0;
    if (list[row_x + LIST_ENTRIES] == OCCLUSION_NONE)
        return 0;
    return (int)(records + list[row_x + LIST_ENTRIES] * OCCLUSION_RECORD_BYTES);
}
