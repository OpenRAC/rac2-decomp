#include "common.h"
#include "units.h"
#include "game/camera.h"
#include "vector_math.h"
#include "game/math.h"
/* cam_volume_aim_update_us2, the USA v2.00 copy of UpdateVolumeAimCamera: the same C, with g_level_frame_count_l00 and
   Giant Clank mode (*(unsigned char *)g_hero.vehicle_mode == 2) added to the guard. */
#include "structs/pad.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/camera.h"

extern CameraDef *g_camera_defs_l00 __attribute__((section(".sdata")));
extern CameraSystem g_camera_l00;
extern int cam_test_trigger_volumes(char *);
extern int g_level_frame_count_l00 __attribute__((section(".sdata")));

/* Initializes and updates the aim camera volume (US2 copy of the volume aim camera update), including the follow_block camera offsets. */
void cam_volume_aim_update_us2(Camera *camera)
{
    float position[4] __attribute__((aligned(16)));
    char to_position[16] __attribute__((aligned(16)));
    char gravity_offset[16] __attribute__((aligned(16)));
    char horizontal[16] __attribute__((aligned(16)));
    VolumeCameraInfo *params = g_camera_defs_l00[camera->def_index].info;
    char *camera_position;
    FollowCameraState *rig_state;
    FollowCameraView *reset_block;
    FollowCameraOrbit *tail_block;
    FollowCameraTarget *follow_block;
    FollowCameraCollision *snap_block;
    FollowCameraState *camera_rig;
    float yaw, height, tangent, pitch;
    if (g_level_frame_count_l00>=4 && cam_test_trigger_volumes(camera)) {
        if (cam_claim_request_slot(camera)<=0) {
            if (params->ticks) params->left = 1;
            params->ticks = 0;
            return;
        }
        if (!(g_pad_state.held&PAD_L1) || g_hero.vehicle_mode==HERO_AS_GIANT_CLANK) goto run;
    }
    if (params->ticks) params->left = 1;
    params->ticks = 0;
    cam_release_request_slot(camera);
    return;
run:
    if (params->ticks<2) {
        if (params->pitch==0.0f && params->yaw==0.0f) {
            char *table = (char *)g_camera_defs_l00;
            params->pitch = *(float *)(table + camera->def_index*32 + 0x14);
            params->yaw = *(float *)(table + camera->def_index*32 + 0x18);
        }
        yaw = fast_arc_tan(
            g_hero.motion.pos[0] - g_camera_defs_l00[camera->def_index].position[0],
            g_hero.motion.pos[1] - g_camera_defs_l00[camera->def_index].position[1]);
        if (FastDiffRots(params->yaw, yaw)>DEG(2))
            params->view_offset = fast_subtract_rotations(params->yaw, yaw);
        position[0] = g_camera_defs_l00[camera->def_index].position[0];
        position[1] = g_camera_defs_l00[camera->def_index].position[1];
        position[2] = g_camera_defs_l00[camera->def_index].position[2];
        position[3] = 0.0f;
        FastVecSub(to_position, position, g_hero.motion.pos);
        height = FastVecDot(to_position, g_hero.gravity_dir);
        FastVecScale(gravity_offset, g_hero.gravity_dir, height);
        FastVecSub(horizontal, to_position, gravity_offset);
        params->distance = FastVecLength(horizontal);
        params->height =  - height;
        pitch = params->pitch;
        if (math_fabs(pitch)==DEG(90)) params->look_height = 0.0f;
        else {
            tangent = FastSin(pitch);
            tangent/=FastCos(pitch);
            params->look_height = params->height - params->distance*tangent;
        }
        camera_position = (char *)g_camera_l00.current;
        camera_rig = *(char **)(camera_position + 0x70);
        camera_position+=0x30;
        follow_block = &camera_rig->target;
        tail_block = &camera_rig->orbit;
        snap_block = &camera_rig->collision;
        rig_state = camera_rig;
        reset_block = &rig_state->view;
        qcopy(camera_position, position);
        tail_block->distance = params->distance;
        tail_block->height = params->height;
        reset_block->yaw_offset = params->view_offset;
        follow_block->look_height = params->look_height;
        FastVecScale(gravity_offset, g_hero.gravity_dir,  - tail_block->height);
        FastVecAdd(rig_state->target.origin, g_hero.motion.pos, gravity_offset);
        FastVecSub(tail_block, position, rig_state->target.origin);
        qcopy(rig_state->orbit.eased_offset, tail_block);
        FastVecScale(gravity_offset, g_hero.gravity_dir,  - follow_block->look_height);
        FastVecAdd(rig_state->target.look, g_hero.motion.pos, gravity_offset);
        qcopy(rig_state->target.eased_look, rig_state->target.look);
        qcopy(follow_block, g_hero.motion.pos);
        qcopy(rig_state->target.eased, follow_block);
        qcopy(rig_state, camera_position);
        qcopy(rig_state->collision.eye, camera_position);
        *(int *)&snap_block->pull_in = 0;
        *(int *)&reset_block->tilt = 0;
        reset_block->look_height = follow_block->look_height;
        {
            float zero = reset_block->tilt;
            float distance = tail_block->height;
            reset_block->height = distance;
            reset_block->pitch_down = 0;
            reset_block->tilt_vel = zero;
            reset_block->height_vel = zero;
            reset_block->look_height_vel = zero;
        }
    }
    ++params->ticks;
    if (params->ticks>200) params->ticks = 200;
    if (params->distance!=0.0f) {
        follow_camera_set_distance(0, params->distance, 0.003f);
        follow_camera_no_pull_back();
    }
    if (params->height!=0.0f) follow_camera_set_height(params->height, 0.003f);
    if (params->look_height!=0.0f) follow_camera_set_look_height(0, params->look_height, 0.005f);
    if (params->auto_pitch!=0.0f) follow_camera_set_auto_pitch(params->auto_pitch*DEG(1));
    if (params->orbit_clamp==0) set_follow_camera_orbit_clamp_mode(0);
    if (params->view_offset!=0.0f) follow_camera_set_view_offset(params->view_offset, 60.0f, 60.0f);
}
