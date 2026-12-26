#include "include_asm.h"

#include "common.h"
extern void UpdateViewContext(void);
#include "common.h"
#include "structs/camera.h"
typedef struct { u8 pad00[0xC]; u8 kind; u8 pad0D[3]; f32 w0[4]; } CamRec;
typedef struct { u8 pad00[0x38]; s32 index; u8 pad3C[0x68 - 0x3C]; CamRec *recs; } CamList;
typedef struct { u8 pad[0xB0]; f32 scale; } CamView;
extern CamList g_scene_playback_state;
extern CamView g_view_params;
extern CameraSystem g_active_camera;
extern u8 g_unlocked_item_flags;
extern f32 g_cutscene_camera_scale;
extern f32 g_cutscene_camera_blend;
extern f32 g_camera_shake_states[12];
extern void UpdateViewContext(void);
extern void func_00129178(f32 *);
extern void pad_vib_routine_f(f32 *, f32 *, f32);
extern void pad_vib_routine_g(f32 *, f32 *, f32);
extern void pad_vib_routine_e(f32 *, f32 *, f32);
extern void vec_scale_to_length(f32 *, f32 *, f32);
extern void FastVecSub(f32 *, f32 *, f32 *);
extern void cam_update_shake_pal(f32 *, int);

u8 cutscene_apply_camera_key_pal(void)
{
    f32 rot_matrix[16] __attribute__((aligned(16)));
    f32 back_offset[4] __attribute__((aligned(16)));
    CamRec *rec;
    f32 *angles;
    f32 scale;
    f32 blend;
    u8 kind;

    rec = &g_scene_playback_state.recs[g_scene_playback_state.index];
    angles = rec->w0;
    kind = rec->kind;
    scale = angles[3];
    g_view_params.scale = scale;
    if (g_unlocked_item_flags != 0)
        g_view_params.scale = scale * g_cutscene_camera_scale;
    UpdateViewContext();
    qcopy(g_active_camera.pos, rec);
    func_00129178(rot_matrix);
    pad_vib_routine_f(rot_matrix, rot_matrix, angles[0]);
    pad_vib_routine_g(rot_matrix, rot_matrix, angles[1]);
    pad_vib_routine_e(rot_matrix, rot_matrix, angles[2]);
    g_active_camera.matrix[0][0] = -rot_matrix[8];
    g_active_camera.matrix[1][0] = -rot_matrix[0];
    g_active_camera.matrix[2][0] = rot_matrix[4];
    g_active_camera.matrix[0][1] = -rot_matrix[9];
    g_active_camera.matrix[1][1] = -rot_matrix[1];
    g_active_camera.matrix[2][1] = rot_matrix[5];
    g_active_camera.matrix[0][2] = -rot_matrix[10];
    g_active_camera.matrix[1][2] = -rot_matrix[2];
    g_active_camera.matrix[2][2] = rot_matrix[6];
    if (g_unlocked_item_flags != 0 && (blend = g_cutscene_camera_blend) != 0.0f) {
        qcopy(back_offset, ((float *)g_active_camera.matrix[0]));
        vec_scale_to_length(back_offset, back_offset, blend);
        FastVecSub(g_active_camera.pos, g_active_camera.pos, back_offset);
    }
    cam_update_shake_pal(g_camera_shake_states, 0);
    cam_update_shake_pal(&g_camera_shake_states[4], 1);
    cam_update_shake_pal(&g_camera_shake_states[8], 2);
    return kind;
}
