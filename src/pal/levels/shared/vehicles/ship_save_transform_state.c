#include "common.h"
#include "structs/camera.h"
#include "structs/moby.h"
#include "globals/path_entry_entry_data.h"

#include "structs/vector.h"
extern CameraSystem g_camera_l05;
extern CameraDef *g_camera_defs_l05 MACRO_ADDR;
extern Moby *g_moby_pool_start_l05 MACRO_ADDR;
extern VecQuad g_ship_saved_position MACRO_ADDR;
extern VecQuad g_ship_saved_matrix_row0 MACRO_ADDR;
extern VecQuad g_ship_saved_matrix_row1 MACRO_ADDR;
extern VecQuad g_ship_saved_matrix_row2 MACRO_ADDR;
extern void ship_camera_init_pal(char *);

typedef struct {
    /* 0x00 */ VecQuad unk_00;
    /* 0x10 */ VecQuad unk_10;
    /* 0x20 */ VecQuad unk_20;
    /* 0x30 */ VecQuad g_ship_saved_position;
    /* 0x40 */ u8 pad_40[0x44];
    /* 0x84 */ s16 unk_84;
    /* 0x86 */ s16 unk_86;
} ShipSaveTransformState;

/* Saves the four 16-byte blocks of the state record and hands its bound block on. */
void ship_save_transform_state_pal(void)
{
    ShipSaveTransformState *state = (char *)g_camera_l05.current;

    if (((Camera *)state)->id != 0x19)
        return;
    ship_camera_init_pal(state);
    g_ship_saved_position = *(VecQuad *)(&state->g_ship_saved_position);
    g_ship_saved_matrix_row0 = *(VecQuad *)((Camera *)state)->basis[0];
    g_ship_saved_matrix_row1 = *(VecQuad *)((Camera *)state)->basis[1];
    g_ship_saved_matrix_row2 = *(VecQuad *)((Camera *)state)->basis[2];
    {
        ShipCameraInfo *sub = g_camera_defs_l05[((Camera *)state)->def_index].info;
        char *dst = g_moby_pool_start_l05[sub->ship_moby].position;

        vec_copy(dst, &state->g_ship_saved_position);
    }
}
