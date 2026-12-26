#include "common.h"
#include "structs/camera_view.h"
#include "vector_math.h"
#include "game/gameplay.h"
#include "game/math.h"

typedef struct {
    float unk0;
    float unk4;
    float unk8;
} ScreenPoint;
typedef struct {
    char pad_0[0x30];
    float v30;
    float v34;
    float v38;
    char pad_3C[4];
    float v40;
    char pad_44[0x3C];
    char blk80[0x0C];
    float v8C;
    float v90;
    float v94;
    float v98;
    float v9C;
} Locals;
extern CameraShake g_active_camera;
extern float g_projection_scale[];

/* Converts a point in the world into a screen position and depth. */
void gfx_project_world_point_to_screen(ScreenPoint *screen_out, void *world_pos)
{
    Locals L;
    float scale;
    float y;
    float x;

    set_identity_matrix(&L);
    L.v30 = -g_active_camera.position[0] * 1024.0f;
    L.v34 = -g_active_camera.position[1] * 1024.0f;
    L.v38 = -g_active_camera.position[2] * 1024.0f;
    multiply_matrix(&L.v40, (char *)&g_active_camera + 0x40, &L);
    FastVecScale(&L.blk80, world_pos, 1024.0f);
    L.v8C = 1.0f;
    transform_vector(&L.v90, &L.blk80, &L.v40);
    scale = g_projection_scale[0] / L.v9C;
    screen_out->unk8 = L.v98 * 0.0009765625f;
    x = L.v90 * scale + 2048.0f;
    y = L.v94 * scale + 2048.0f;
    L.v90 = x;
    L.v94 = y;
    screen_out->unk0 = x * 16.0f;
    screen_out->unk4 = y * 16.0f;
}
