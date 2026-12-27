#include "common.h"
#include "game/gameplay.h"
#include "vector_math.h"
#include "game/math.h"
#include "globals/view_params.h"

#include "structs/camera.h"
#include "globals/scene_playback_state.h"
typedef struct { u8 pad00[0xC]; u8 kind; u8 pad0D[3]; f32 w0[4]; } CamRec;
typedef struct { u8 pad00[0x38]; s32 index; u8 pad3C[0x68 - 0x3C]; CamRec *recs; } CamList;
extern ScenePlaybackState g_scene_playback_state;
extern ViewParams g_view_params;
extern CameraSystem g_camera;
extern u8 g_cheats;
extern f32 g_cutscene_camera_scale;
extern f32 g_cutscene_camera_blend;
extern void cam_update_shake_pal(f32 *, int);

u8 cutscene_apply_camera_key_pal(void)
{
    f32 basis[16] __attribute__((aligned(16)));
    f32 offset[4] __attribute__((aligned(16)));
    CamRec *key;
    f32 *key_values;
    f32 scale;
    f32 blend;
    u8 kind;

    key = &((CamList *)&g_scene_playback_state)->recs[g_scene_playback_state.tick];
    key_values = key->w0;
    kind = key->kind;
    scale = key_values[3];
    g_view_params.fov = scale;
    if (g_cheats != 0)
        g_view_params.fov = scale * g_cutscene_camera_scale;
    UpdateViewContext();
    qcopy(g_camera.pos, key);
    sceVu0UnitMatrix(basis);
    pad_vib_routine_f(basis, basis, key_values[0]);
    pad_vib_routine_g(basis, basis, key_values[1]);
    pad_vib_routine_e(basis, basis, key_values[2]);
    g_camera.matrix[0][0] = -basis[8];
    g_camera.matrix[1][0] = -basis[0];
    g_camera.matrix[2][0] = basis[4];
    g_camera.matrix[0][1] = -basis[9];
    g_camera.matrix[1][1] = -basis[1];
    g_camera.matrix[2][1] = basis[5];
    g_camera.matrix[0][2] = -basis[10];
    g_camera.matrix[1][2] = -basis[2];
    g_camera.matrix[2][2] = basis[6];
    if (g_cheats != 0 && (blend = g_cutscene_camera_blend) != 0.0f) {
        qcopy(offset, (g_camera.matrix[0]));
        vec_scale_to_length(offset, offset, blend);
        FastVecSub(g_camera.pos, g_camera.pos, offset);
    }
    cam_update_shake_pal(&g_camera.shake[0].amplitude, 0);
    cam_update_shake_pal(&g_camera.shake[1].amplitude, 1);
    cam_update_shake_pal(&g_camera.shake[2].amplitude, 2);
    return kind;
}
