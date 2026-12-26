#include "names.h"
/* Carried from rac1-decomp (src/game/pause.c, reset_active_camera_position_and_basis,
   func_00219C08): the same instructions; rac2's camera block is larger, so the matrix sits
   at +0x370 instead of +0x350. Puts the active camera at (256, 256, 64) with an identity
   basis. */

#include "common.h"
#include "structs/camera.h"



extern CameraSystem g_active_camera;
extern s32 g_sway_vector;
extern s32 g_camera_reset_word;

/* Puts the active camera at (256, 256, 64) with an identity orientation and clears the sway
   vector and the camera reset word. */
void cam_reset_active_position(void) {
    g_active_camera.pos[0] = 256.0f;
    g_active_camera.pos[2] = 64.0f;
    g_active_camera.pos[1] = 256.0f;
    qzero_nc(g_active_camera.matrix[0]);
    qzero_nc(&g_sway_vector);
    qzero_nc(&g_camera_reset_word);
    g_active_camera.matrix[0][0] = 1.0f;
    g_active_camera.matrix[1][1] = 1.0f;
    g_active_camera.matrix[2][2] = 1.0f;
    g_active_camera.matrix[2][3] = 1.0f;
}
