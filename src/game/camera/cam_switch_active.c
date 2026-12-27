#include "common.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/math.h"
#include "structs/camera.h"
#include "game/render.h"

extern CameraSystem g_camera;
extern char g_camera_buffer[];
extern CameraDef *g_camera_defs __attribute__((sda));

/* Selects the new camera, configures its transition and swaps the state buffers. */
void cam_switch_active(Camera *camera)
{
    Camera *next = camera;
    Camera *prev;
    CameraInfo *info;
    int kind = 0;
    int state;
    float *pos;
    float *prev_pos;
    info = g_camera_defs[next->def_index].info;
    prev = g_camera.current;
    state = prev->transition_state;
    if (info)
        kind = info->blend_kind;
    if (state == CAMERA_TRANSITION_CUT) {
        next->hard_cut = 1;
    } else if (state == CAMERA_TRANSITION_BLEND || kind == CAMERA_SWITCH_LERP || kind == CAMERA_SWITCH_ORBIT) {
        if (kind == CAMERA_SWITCH_LERP) {
            float duration = next->blend_time;
            g_camera.blend.next_kind = CAM_BLEND_LERP;
            if (duration > 0.0f) {
                g_camera.blend.lerp.pos_rate_cfg = duration;
                g_camera.blend.lerp.rot_rate_cfg = duration;
            } else {
                g_camera.blend.lerp.pos_rate_cfg = 0.018f;
                g_camera.blend.lerp.rot_rate_cfg = 0.018f;
            }
        } else if (kind == CAMERA_SWITCH_ORBIT) {
            float duration = next->blend_time;
            g_camera.blend.next_kind = CAM_BLEND_ORBIT_HERO;
            if (duration > 0.0f)
                g_camera.blend.orbit.frames = FloatToInt(duration);
            else
                g_camera.blend.orbit.frames = 40;
        }
        if (g_camera.blend.phase == CAM_BLEND_NONE)
            g_camera.blend.phase = CAM_BLEND_START;
        else
            g_camera.blend.phase = CAM_BLEND_RESTART;
    } else if (state == CAMERA_TRANSITION_HANDOFF || state == CAMERA_TRANSITION_HANDOFF_LERP || kind == CAMERA_SWITCH_HANDOFF || kind == CAMERA_SWITCH_HANDOFF_LERP) {
        qcopy(next->pos, prev->pos);
        qcopy(next->basis, prev->basis);
        qcopy(next->basis[1], prev->basis[1]);
        qcopy(next->basis[2], prev->basis[2]);
        next->handoff_state = CAMERA_HANDED_OFF;
        if (prev->transition_state == CAMERA_TRANSITION_HANDOFF_LERP || kind == CAMERA_SWITCH_HANDOFF_LERP) {
            float duration = next->blend_time;
            g_camera.blend.next_kind = CAM_BLEND_LERP;
            if (duration > 0.0f) {
                g_camera.blend.lerp.pos_rate_cfg = duration;
                g_camera.blend.lerp.rot_rate_cfg = duration;
            } else {
                g_camera.blend.lerp.pos_rate_cfg = 0.018f;
                g_camera.blend.lerp.rot_rate_cfg = 0.018f;
            }
        }
    } else {
        next->hard_cut = 1;
    }
    prev->transition_state = CAMERA_TRANSITION_NONE;
    prev->handoff_state = CAMERA_NOT_HANDED_OFF;
    prev->hard_cut = 0;
    g_camera.previous = prev;
    FastMemCopy(g_camera_buffer, g_camera_buffer - 0x280, 0x280);
    g_camera.previous->state_buf = g_camera_buffer;
    g_camera.current = next;
    next->state_buf = g_camera_buffer - 0x280;
    prev = next;
    g_camera.water_frames = 0;
    cam_call_type_activate(prev);
    cam_copy_working_data();
    pos = prev->pos;
    qcopy(g_camera.pos, pos);
    prev_pos = prev->prev_pos;
    prev_pos[0] = prev->pos[0];
    prev_pos[1] = pos[1];
    prev_pos[2] = pos[2];
}
