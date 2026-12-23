#include "include_asm.h"
#include "names.h"

extern unsigned char g_vis_cell_data[];

/* The nested lookup table is bound independently in each program. */
/* Finds the visibility data for a grid cell using three nested lookups. Returns 0 if the cell has none. */
int vis_find_cell_data(int cell_x, int cell_y, int cell_z)
{
    unsigned char *base = *(unsigned char **)g_vis_cell_data;
    unsigned char *end = base + *(int *)base;
    unsigned short *node = (unsigned short *)(base + 4);
    int z_index;
    int y_index;
    int x_index;

    z_index = cell_z - node[0];
    if (z_index < 0) return 0;
    if (!(z_index < node[1])) return 0;
    if (!node[z_index + 2]) return 0;
    node = (unsigned short *)(base + node[z_index + 2] * 4);
    y_index = cell_y - node[0];
    if (y_index < 0) return 0;
    if (!(y_index < node[1])) return 0;
    if (!node[y_index + 2]) return 0;
    node = (unsigned short *)(base + node[y_index + 2] * 4);
    x_index = cell_x - node[0];
    if (x_index < 0 || !(x_index < node[1])) return 0;
    if (node[x_index + 2] == 0xFFFF) return 0;
    return (int)(end + node[x_index + 2] * 128);
}
