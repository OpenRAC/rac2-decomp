/* func_PAL_L06_0047FE00, the PAL copy of func_L06_0047A408: the same C. */
/* Follow camera swing volume update, shared by levels 06, 12 and 13.
 * A unit of its own because it needs -cam_base and hazard labels, and flags are per file. */
#include "common.h"
#include "structs/hero.h"
#include "structs/pad.h"
typedef struct {
    f32 swing; u8 pad04[4]; s32 volume_25faf0; s32 clip_volume; s32 volume_25fa38; s32 path; u8 pad18[8];
    f32 pitch; f32 distance; f32 height; s16 type; s16 timer; f32 offset_scale; s16 keep_unk10; s16 check_yaw;
    f32 lateral_stiffness; f32 lateral_damping; f32 start_lateral_stiffness; f32 start_lateral_damping;
    s16 l_buttons_end; s16 done; s32 clip_volume2; f32 unk50; s16 set_flag1; s16 set_flag0;
} SwingCameraParams;
typedef struct { u8 pad0[0x18]; f32 yaw; SwingCameraParams *params; } CamDesc;
typedef struct { u8 pad0[0x100]; f32 analog[4]; } PadSt;

/* Adapted from OpenRAC/rac1-decomp camera_modes_and_scripts.c (GPL-3.0), volume_camera_swing.
 * hero_pos holds a constant across calls, so it gets no register and every use rebuilds it.
 * The copies escape cse through qcopy's asm inputs: state must stay separate from rig, and
 * follow_copy gives follow its two extra references.
 */
typedef float CameraVec[4];
typedef struct { float f[4]; } Vec4f;
typedef struct {
 float focus[4], velocity[4]; u8 pad80[0x20]; float look_target[4], eye[4], offset[4], lateral_ease[4], up_ease[4], unkD0[4]; u8 pad100[0x10]; float look_height; u8 pad114[0x28]; float lateral_stiffness, lateral_damping; u8 pad144[0x1c];
} FollowCamBlock;
typedef struct { u8 pad[0x10]; s32 flags; } FollowCamFlags;
typedef struct { u8 pad[0x20]; float unk1F0[4]; float unk200; u8 pad224[0x2c]; } FollowCamSnap;
typedef struct { float unk130[4], unk140[4]; u8 pad180[0xc]; float unk15C, distance; u8 pad194[0x2c]; FollowCamFlags ctl; u8 pad1d4[0x1c]; FollowCamSnap snap; s32 mode; } FollowCamTail;
typedef struct { u8 pad[4]; float look_height, distance, unk2C, unk30, unk34, unk38; u8 pad3c[4]; } FollowCamReset;
typedef struct { float position[4]; u8 pad10[0x10]; FollowCamReset reset; u8 pad40[0x20]; FollowCamBlock follow; FollowCamTail tail; } FollowCamState;
typedef struct UpdateCam { u8 pad0[0x30]; Vec4f pos; u8 pad40[0x30]; void *saved_state; u8 pad74[0x10]; s16 descriptor_index; } UpdateCam;
#define FOLLOW_CAM_STATE(cam) ((FollowCamState *)(cam)->saved_state)
extern char *g_swing_camera_def_table MACRO_ADDR;
extern char *g_swing_follow_camera_ptr;
extern char g_swing_camera_state_block[];
extern float g_swing_camera_yaw, ref_L06_0047A408_04;
extern char g_hero_state_block[];
extern s32 g_pad_pressed_flags[];
extern PadState g_pad_state;
extern int cam_claim_request_slot(void *);
extern int cam_release_request_slot(void *);
extern f32 FastDiffRots(f32, f32);
extern void vec_scale_to_length(void *, void *, f32);
extern void FastVecScale(void *, void *, f32);
extern void FastVecAdd(void *, void *, void *);
extern f32 FastVecLength(void *);
extern f32 IntToFloat(int);
extern f32 FastCos(f32);
extern f32 FastSin(f32);
extern void follow_camera_turn_to_direction_at(void *, f32, f32);
extern void follow_camera_lock_stick(void);
extern void follow_camera_no_pull_back(void);
extern void follow_camera_start_slide(void);
extern void follow_camera_set_distance(s32, f32, f32);
extern void cam_set_follow_distance(f32);
extern void follow_camera_set_height(f32, f32);
extern void follow_camera_set_look_height(s32, f32, f32);
extern void follow_camera_set_auto_pitch(f32);
extern void set_follow_camera_orbit_clamp_mode(int);
extern void follow_camera_set_lateral_spring(f32, f32);
extern void follow_camera_set_up_spring(f32, f32);

extern int cam_is_hero_in_volume(void *);
/* Swings the follow camera while the hero is inside a camera volume, easing its distance, height and sideways settings. */
void volume_camera_swing_pal(char *volume) {
    UpdateCam *cam = (UpdateCam *)volume;
    CameraVec dir;
    SwingCameraParams *params;
    UpdateCam *rec;
    Vec4f *pos;
    FollowCamState *rig;
    FollowCamState *state;
    FollowCamBlock *follow;
    FollowCamTail *tail;
    FollowCamSnap *snap;
    FollowCamReset *reset;
    FollowCamBlock *follow_copy;
    char *hero_pos;
    f32 zero;
    s32 at_end;
    f32 total;
    f32 swing;
    f32 blend;

    params = ((CamDesc *)g_swing_camera_def_table)[cam->descriptor_index].params;
    if (params->type == 8 && FOLLOW_CAM_STATE(((UpdateCam *)g_swing_follow_camera_ptr))->tail.mode == 0) {
        return;
    }
    if (params->type == 6 && FOLLOW_CAM_STATE(((UpdateCam *)g_swing_follow_camera_ptr))->tail.mode != 0) {
        return;
    }
    if (cam_is_hero_in_volume((void *)cam) == 0) {
        goto stop;
    }
    if (cam_claim_request_slot(cam) <= 0) {
        if (params->timer != 0) {
            params->done = 1;
        }
        params->timer = 0;
        return;
    }
    if (params->check_yaw != 0
        && FastDiffRots(((CamDesc *)g_swing_camera_def_table)[cam->descriptor_index].yaw, g_swing_camera_yaw) >= 1.396263599395752f) {
        goto stop;
    }
    if (params->l_buttons_end != 0 && params->type == 5 && (g_pad_pressed_flags[0] & 4)) {
stop:
        if (params->timer != 0) {
            params->done = 1;
        }
        params->timer = 0;
        cam_release_request_slot(cam);
        return;
    }
    if (params->timer == 0) {
        u8 *cam_base = (u8 *)&g_swing_camera_state_block;
        params->start_lateral_stiffness = FOLLOW_CAM_STATE(*(UpdateCam **)(cam_base + 0x190))->follow.lateral_stiffness;
        params->start_lateral_damping = FOLLOW_CAM_STATE(*(UpdateCam **)(cam_base + 0x190))->follow.lateral_damping;
    }
    if (*(s32 *)&params->type == 5) {
        *(s32 *)&params->swing = 0;
        hero_pos = &g_hero.motion;
        rec = ((UpdateCam *)g_swing_follow_camera_ptr);
        rig = FOLLOW_CAM_STATE(rec);
        follow = &rig->follow;
        tail = &rig->tail;
        snap = &rig->tail.snap;
        state = rig;
        reset = &state->reset;
        vec_scale_to_length(tail->unk130, tail->unk130, params->distance);
        follow_copy = follow;
        tail->unk15C = params->distance;
        tail->distance = params->height;
        follow_copy->look_height = params->offset_scale;
        qcopy(state->tail.unk140, tail->unk130);
        FastVecScale(dir, g_hero_state_block, -tail->distance);
        pos = &rec->pos;
        FastVecAdd(state->follow.eye, hero_pos, dir);
        FastVecAdd(pos, state->follow.eye, tail->unk130);
        FastVecScale(dir, g_hero_state_block, -follow_copy->look_height);
        FastVecAdd(state->follow.look_target, hero_pos, dir);
        qcopy(state->follow.unkD0, state->follow.look_target);
        qcopy(follow_copy->focus, hero_pos);
        qcopy(state->follow.offset, follow_copy->focus);
        qcopy(state->position, pos);
        qcopy(state->tail.snap.unk1F0, pos);
        snap->unk200 = tail->unk15C - FastVecLength(tail->unk130);
        *(s32 *)&reset->unk34 = 0;
        reset->look_height = follow_copy->look_height;
        reset->distance = tail->distance;
        zero = reset->unk34;
        reset->unk2C = reset->unk30 = reset->unk38 = reset->unk34 = zero;
    }
    at_end = 0;
    total = IntToFloat(167);
    params->timer++;
    if (params->type == 10) {
        follow_camera_lock_stick();
        FOLLOW_CAM_STATE(((UpdateCam *)g_swing_follow_camera_ptr))->tail.mode = 0x14D;
    }
    if (params->type == 11) {
        follow_camera_lock_stick();
        FOLLOW_CAM_STATE(((UpdateCam *)g_swing_follow_camera_ptr))->tail.mode = 2;
    }
    if (params->type == 2 || params->type == 4) {
        { FollowCamFlags *ctl = &FOLLOW_CAM_STATE(((UpdateCam *)g_swing_follow_camera_ptr))->tail.ctl; ctl->flags |= 3; }
        if (params->timer > 167) {
            at_end = 1;
            params->timer = 167;
        }
        follow_camera_no_pull_back();
    } else if (params->type == 1 || params->type == 7 || params->type == 10 || params->type == 9) {
        PadSt *pad = (PadSt *)&g_pad_state;
        if (pad->analog[0] != 0.0f || pad->analog[1] != 0.0f) {
            params->timer = 167;
        }
        if (params->timer >= 167) {
            at_end = 1;
            if (ref_L06_0047A408_04 > 0.0f) {
                params->timer = 167;
            }
        }
        if (params->timer >= 333) {
            at_end = 0;
            params->timer = 1;
        }
    } else if (params->type == 3) {
        total = IntToFloat(1);
        if (params->timer > 1) {
            params->timer = 1;
            at_end = 1;
        }
    } else {
        if (params->timer > 167) {
            at_end = 1;
            params->timer = 167;
        }
    }
    dir[0] = FastCos(((CamDesc *)g_swing_camera_def_table)[cam->descriptor_index].yaw);
    dir[1] = FastSin(((CamDesc *)g_swing_camera_def_table)[cam->descriptor_index].yaw);
    *(s32 *)&dir[2] = 0;
    swing = params->swing * ((params->timer / total) * 0.01745329424738884f);
    if ((params->type != 1 && params->type != 7 && params->type != 9) || at_end == 0) {
        follow_camera_turn_to_direction_at(dir, swing, params->pitch * 0.01745329424738884f);
    }
    if (params->distance != 0.0f) {
        if (params->type == 6 || params->type == 8) {
            follow_camera_set_distance(0, params->distance, 0.002f);
            cam_set_follow_distance(params->distance + 1.36f);
        } else {
            follow_camera_set_distance(0, params->distance, 0.003f);
            follow_camera_no_pull_back();
        }
    }
    if (params->height != 0.0f) {
        if (params->type == 6 || params->type == 8) {
            follow_camera_set_height(params->height, 0.002f);
        } else {
            follow_camera_set_height(params->height, 0.003f);
        }
    }
    if (params->offset_scale != 0.0f) {
        if (params->type == 6 || params->type == 8) {
            follow_camera_set_look_height(0, params->offset_scale, 0.002f);
        } else {
            follow_camera_set_look_height(0, params->offset_scale, 0.005f);
        }
    }
    if (params->unk50 != 0.0f) {
        follow_camera_set_auto_pitch(params->unk50 * 0.01745329424738884f);
    }
    if (params->set_flag1 != 0) {
        { FollowCamFlags *ctl = &FOLLOW_CAM_STATE(((UpdateCam *)g_swing_follow_camera_ptr))->tail.ctl; ctl->flags |= 2; }
    }
    if (params->set_flag0 != 0) {
        { FollowCamFlags *ctl = &FOLLOW_CAM_STATE(((UpdateCam *)g_swing_follow_camera_ptr))->tail.ctl; ctl->flags |= 1; }
    }
    if (params->keep_unk10 == 0) {
        set_follow_camera_orbit_clamp_mode(0);
    }
    if (params->lateral_stiffness != 0.0f || params->lateral_damping != 0.0f) {
        if (params->timer >= 100) {
            follow_camera_set_lateral_spring(params->lateral_stiffness, params->lateral_damping);
        } else {
            blend = params->timer / IntToFloat(100);
            follow_camera_set_lateral_spring(
                params->start_lateral_stiffness + (params->lateral_stiffness - params->start_lateral_stiffness) * blend,
                params->start_lateral_damping + (params->lateral_damping - params->start_lateral_damping) * blend);
        }
    }
    if (params->type == 1 || params->type == 7 || params->type == 10) {
        follow_camera_no_pull_back();
        follow_camera_start_slide();
        follow_camera_set_up_spring(0.01f, 0.2f);
    }
}
