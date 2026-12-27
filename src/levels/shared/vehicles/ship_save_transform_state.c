#include "common.h"
#include "structs/camera.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "globals/path_entry_entry_data.h"

extern CameraSystem g_camera_l05;
extern PathEntryEntryData *g_camera_defs_l05 MACRO_ADDR;
extern Moby *g_moby_pool_start_l05 MACRO_ADDR;
extern VecQuad g_ship_saved_position MACRO_ADDR;
extern VecQuad g_ship_saved_matrix_row0 MACRO_ADDR;
extern VecQuad g_ship_saved_matrix_row1 MACRO_ADDR;
extern VecQuad g_ship_saved_matrix_row2 MACRO_ADDR;
extern void cam_init_state(char *);

/* Saves the four 16-byte blocks of the state record and hands its bound block on. */
/* Saves the ship's position and direction when the camera is in ship mode, and copies its position to the linked record. */
void ship_save_transform_state(void)
{
    char *state = (char *)g_camera_l05.current;

    if (*(short *)(state + 0x86) != 0x19)
        return;
    cam_init_state(state);
    g_ship_saved_position = *(VecQuad *)(state + 0x30);
    g_ship_saved_matrix_row0 = *(VecQuad *)(state + 0x00);
    g_ship_saved_matrix_row1 = *(VecQuad *)(state + 0x10);
    g_ship_saved_matrix_row2 = *(VecQuad *)(state + 0x20);
    {
        char *sub = g_camera_defs_l05[*(short *)(state + 0x84)].entry;
        char *dst = g_moby_pool_start_l05[*(int *)(sub + 0x20)].position;

        vec_copy(dst, state + 0x30);
    }
}
