#include "common.h"
#include "structs/camera.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "globals/path_entry_entry_data.h"

extern CameraSystem g_camera_l05;
extern CameraDef *g_camera_defs_l05 MACRO_ADDR;
extern Moby *g_moby_pool_start_l05 MACRO_ADDR;
extern VecQuad g_ship_saved_position MACRO_ADDR;
extern VecQuad g_ship_saved_matrix_row0 MACRO_ADDR;
extern VecQuad g_ship_saved_matrix_row1 MACRO_ADDR;
extern VecQuad g_ship_saved_matrix_row2 MACRO_ADDR;
extern void ship_camera_init(char *);

/* Saves the four 16-byte blocks of the state record and hands its bound block on. */
/* Saves the ship's position and direction when the camera is in ship mode, and copies its position to the linked record. */
void ship_save_transform_state(void)
{
    char *state = (char *)g_camera_l05.current;

    if (((Camera *)state)->id != 0x19)
        return;
    ship_camera_init(state);
    g_ship_saved_position = *(VecQuad *)((Camera *)state)->pos;
    g_ship_saved_matrix_row0 = *(VecQuad *)((Camera *)state)->basis[0];
    g_ship_saved_matrix_row1 = *(VecQuad *)((Camera *)state)->basis[1];
    g_ship_saved_matrix_row2 = *(VecQuad *)((Camera *)state)->basis[2];
    {
        ShipCameraInfo *sub = g_camera_defs_l05[((Camera *)state)->def_index].info;
        char *dst = g_moby_pool_start_l05[sub->ship_moby].position;

        vec_copy(dst, state + 0x30);
    }
}
