#include "common.h"
#include "structs/camera.h"
#include "structs/vector.h"
#include "game/math.h"

/* Copies the xyz of the first vector of the object's 32-byte entry in the g_camera_defs_l05
   table (index at +0x84) to its record's +0x20 with w cleared and on into +0x30, then
   hands the entry's second vector, w cleared, to euler_rotation_basis. */

#define MACRO_ADDR __attribute__((section(".sdata")))


extern CameraDef *g_camera_defs_l05 MACRO_ADDR;

typedef struct {
    float x;
    float y;
    float z;
    unsigned int w;
} CamEntryVectorsVec;

/* Sets the camera's record+0x20 and its position to the first vector of its 32-byte path entry
   (index at +0x84), then builds its rotation basis from the entry's second vector, read as Euler
   angles. */
void cam_load_entry_vectors(char *object)
{
    char angle_buffer[16];
    int table = (int)g_camera_defs_l05;
    char *record = *(char **)(object + 0x70);
    CamEntryVectorsVec *start = (CamEntryVectorsVec *)(record + 0x20);
    CamEntryVectorsVec *entry_position = (CamEntryVectorsVec *)(*(short *)(object + 0x84) * 32 + table);
    CamEntryVectorsVec *entry_angles;
    CamEntryVectorsVec *angles = (CamEntryVectorsVec *)angle_buffer;

    start->x = entry_position->x;
    start->y = entry_position->y;
    start->z = entry_position->z;
    start->w = 0;
    vec_copy(object + 0x30, start);
    entry_angles = (CamEntryVectorsVec *)(*(short *)(object + 0x84) * 32 + table);
    entry_angles++;
    angles->x = entry_angles->x;
    angles->y = entry_angles->y;
    angles->z = entry_angles->z;
    angles->w = 0;
    euler_rotation_basis(object, angle_buffer);
}
