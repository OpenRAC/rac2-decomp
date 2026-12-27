#include "common.h"
#include "structs/camera.h"
#include "game/math.h"
#include "game/gameplay.h"
#include "vector_math.h"
/* Adapted from RAC1 update_camera_view_matrices (GPL-3.0). */
extern CameraSystem g_camera;
extern char g_view_state_buffer[];
extern char g_view_matrix_buffer[];
/* Builds the camera view matrices and the clip data from the current camera. */
void update_camera_view_matrices(void) {
    float m[4][4];
    CameraSystem *view_matrix;
    char *view_state;
    float *view_floats;
    float off_x;
    float off_y;
    float off_z;

    qcopy(m[0], g_camera.matrix[0]);
    qcopy(m[1], g_camera.matrix[1]);
    qcopy(m[2], g_camera.matrix[2]);
    view_matrix = &g_camera;
    view_state = g_view_state_buffer;
    view_floats = (float *)(view_state - 0xC0);
    view_matrix->to_view[0][0] = -m[1][0];
    view_matrix->to_view[3][0] = 0;
    view_matrix->to_view[1][0] = -m[1][1];
    view_matrix->to_view[2][0] = -m[1][2];
    view_matrix->to_view[0][1] = -m[2][0];
    view_matrix->to_view[1][1] = -m[2][1];
    view_matrix->to_view[2][1] = -m[2][2];
    view_matrix->to_view[0][2] = m[0][0];
    view_matrix->to_view[1][2] = m[0][1];
    view_matrix->to_view[2][2] = m[0][2];
    view_matrix->to_view[3][3] = 1.0f;
    view_matrix->to_view[3][1] = 0;
    view_matrix->to_view[3][2] = 0;
    view_matrix->to_view[0][3] = 0;
    view_matrix->to_view[1][3] = 0;
    view_matrix->to_view[2][3] = 0;
    multiply_matrix(view_matrix->view_matrix[0], view_state, view_matrix);
    multiply_matrix(view_matrix->offset_matrix[0], view_state + 0x40, view_matrix);
    off_x = view_floats[0x1A0 / 4];
    off_y = view_floats[0x1A4 / 4];
    off_z = view_floats[0x1A8 / 4];
    view_matrix->offset_matrix[0][0] += view_matrix->offset_matrix[0][3] * off_x;
    view_matrix->offset_matrix[0][1] += view_matrix->offset_matrix[0][3] * off_y;
    view_matrix->offset_matrix[0][2] += view_matrix->offset_matrix[0][3] * off_z;
    view_matrix->offset_matrix[1][0] += view_matrix->offset_matrix[1][3] * off_x;
    view_matrix->offset_matrix[1][1] += view_matrix->offset_matrix[1][3] * off_y;
    view_matrix->offset_matrix[1][2] += view_matrix->offset_matrix[1][3] * off_z;
    view_matrix->offset_matrix[2][0] += view_matrix->offset_matrix[2][3] * off_x;
    view_matrix->offset_matrix[2][1] += view_matrix->offset_matrix[2][3] * off_y;
    view_matrix->offset_matrix[2][2] += view_matrix->offset_matrix[2][3] * off_z;
    view_matrix->offset_matrix[3][0] += view_matrix->offset_matrix[3][3] * off_x;
    view_matrix->offset_matrix[3][1] += view_matrix->offset_matrix[3][3] * off_y;
    view_matrix->offset_matrix[3][2] += view_matrix->offset_matrix[3][3] * off_z;
    multiply_matrix(view_matrix->clip_matrix[0], view_state + 0x80, view_matrix);
    scale_vector(view_matrix->screen_matrix[0], view_state + 0x80, view_floats[0x1C0 / 4]);
    scale_vector(view_matrix->screen_matrix[1], view_state + 0x90, view_floats[0x1C0 / 4]);
    qcopy(view_matrix->screen_matrix[2], view_state + 0xA0);
    qcopy(view_matrix->screen_matrix[3], view_state + 0xB0);
    multiply_matrix(view_matrix->screen_matrix[0], view_matrix->screen_matrix[0], view_matrix);
    qcopy(g_view_matrix_buffer, view_matrix);
    qcopy(g_view_matrix_buffer + 0x10, view_matrix->to_view[1]);
    qcopy(g_view_matrix_buffer + 0x20, view_matrix->to_view[2]);
    FastVecScale(g_view_matrix_buffer + 0x30, view_matrix->pos, 1024.0f);
    *(float *)(g_view_matrix_buffer + 0x3C) = 1024.0f;
}
