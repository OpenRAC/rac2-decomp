#include "names.h"
/* Copies the xyz of the first vector of the object's 32-byte entry in the D_L05_001B1EC4
   table (index at +0x84) to its record's +0x20 with w cleared and on into +0x30, then
   hands the entry's second vector, w cleared, to func_002833F0. */
#include "include_asm.h"
#include "names.h"

#define MACRO_ADDR __attribute__((section(".sdata")))

typedef int TI128 __attribute__((mode(TI)));

extern char *g_path_l05_entry_table MACRO_ADDR;
extern void euler_rotation_basis(void *, void *);

typedef struct {
    float x;
    float y;
    float z;
    unsigned int w;
} V4;

/* Sets the camera's record+0x20 and its position to the first vector of its 32-byte path entry
   (index at +0x84), then builds its rotation basis from the entry's second vector, read as Euler
   angles. */
void cam_load_entry_vectors(char *object)
{
    char angle_buffer[16];
    int table = (int)g_path_l05_entry_table;
    char *record = *(char **)(object + 0x70);
    V4 *start = (V4 *)(record + 0x20);
    V4 *entry_position = (V4 *)(*(short *)(object + 0x84) * 32 + table);
    V4 *entry_angles;
    V4 *angles = (V4 *)angle_buffer;

    start->x = entry_position->x;
    start->y = entry_position->y;
    start->z = entry_position->z;
    start->w = 0;
    *(TI128 *)(object + 0x30) = *(TI128 *)start;
    entry_angles = (V4 *)(*(short *)(object + 0x84) * 32 + table);
    entry_angles++;
    angles->x = entry_angles->x;
    angles->y = entry_angles->y;
    angles->z = entry_angles->z;
    angles->w = 0;
    euler_rotation_basis(object, angle_buffer);
}
