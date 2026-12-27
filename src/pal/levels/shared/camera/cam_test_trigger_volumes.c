#include "common.h"
#include "pal_units.h"
#include "structs/pad.h"
#include "enums/game_mode.h"
#include "game/camera.h"
#include "game/collision.h"
#include "game/math.h"
#include "vector_math.h"

#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/camera.h"
extern CameraDef *g_camera_defs_l00 __attribute__((section(".sdata")));
extern CameraSystem g_camera_l00;
typedef struct { char pad[0x30]; char pos[16]; char rest[0x40]; } Entry_b0898;
extern Entry_b0898 *g_cuboids_l00 __attribute__((section(".sdata")));

/* Tests whether the hero is inside any of the trigger's volumes (cuboid, record volume, sphere), after
   checking the camera is free and the hero is slow enough; returns 1 when it is. */
int cam_test_trigger_volumes_pal(Camera *camera)
{
    Camera *follow_camera = g_camera_l00.current;
    FollowCameraState *follow_vars = follow_camera->state_buf;
    FollowCameraOrbit *move = &follow_vars->orbit;
    FollowCameraTurn *rot = &follow_vars->turn;
    VolumeCameraInfo *settings = g_camera_defs_l00[camera->def_index].info;
    unsigned int in_hero_mode_1_or_2;
    if (follow_camera->id != 0) return 0;
    in_hero_mode_1_or_2 = g_hero.vehicle_mode - 1 < 2U;
    if (settings->only_in_vehicle && !in_hero_mode_1_or_2) return 0;
    if (settings->not_in_vehicle && in_hero_mode_1_or_2) return 0;
    if (settings->needs_still_camera) {
        if (math_fabs(move->yaw_step) > 0.01f) return 0;
        if (math_fabs(rot->pitch) > 0.01f) return 0;
    }
    if ((unsigned int)(g_hero.state.current - 0x62) >= 2 && g_hero.motion.flat_speed > PAL_SPEED(PER_SEC(1))) return 0;
    if (settings->clip_volume >= 0) {
        if (g_hero.state.current == HERO_STATE_APPROACH_TARGET_POSE && vec_distance_xy(g_hero.motion.pos, g_cuboids_l00[settings->clip_volume].pos) < 3.0f) return 1;
        if (IsPointInCuboid(g_hero.motion.pos, settings->clip_volume)) return 1;
    }
    if (settings->cylinder >= 0) {
        if (g_hero.state.current == HERO_STATE_APPROACH_TARGET_POSE && vec_distance_xy(g_hero.motion.pos, g_cuboids_l00[settings->cylinder].pos) < 3.0f) return 1;
        if (coll_point_inside_record_volume(g_hero.motion.pos, settings->cylinder)) return 1;
    }
    if (settings->sphere >= 0) {
        if (g_hero.state.current == HERO_STATE_APPROACH_TARGET_POSE && vec_distance_xy(g_hero.motion.pos, g_cuboids_l00[settings->sphere].pos) < 3.0f) return 1;
        if (coll_is_point_inside_unit_sphere(g_hero.motion.pos, settings->sphere)) return 1;
    }
    settings->left = 1;
    return 0;
}


extern int cam_test_trigger_volumes_pal(Camera *);
extern void follow_camera_set_view_offset_pal(float, float, float);

/* Initializes and updates the aim - camera volume, including follow - camera offsets. */
void UpdateVolumeAimCamera_pal(Camera *camera)
{
    float position[4] __attribute__((aligned(16)));
    char to_position[16] __attribute__((aligned(16)));
    char gravity_offset[16] __attribute__((aligned(16)));
    char horizontal[16] __attribute__((aligned(16)));
    VolumeCameraInfo *params = g_camera_defs_l00[camera->def_index].info;
    char *camera_position;
    FollowCameraState *state;
    FollowCameraView *reset;
    FollowCameraOrbit *tail;
    FollowCameraTarget *follow;
    FollowCameraCollision *snap;
    FollowCameraState *rig;
    float yaw, height, tangent, pitch;
    if (cam_test_trigger_volumes_pal(camera)) {
        if (cam_claim_request_slot(camera)<=0) {
            if (params->ticks) params->left = 1;
            params->ticks = 0;
            return;
        }
        if (!(g_pad_state.held&PAD_L1)) goto run;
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
        camera_position = g_camera_l00.current;
        rig = *(char **)(camera_position + 0x70);
        camera_position+=0x30;
        follow = &rig->target;
        tail = &rig->orbit;
        snap = &rig->collision;
        state = rig;
        reset = &state->view;
        qcopy(camera_position, position);
        tail->distance = params->distance;
        tail->height = params->height;
        reset->yaw_offset = params->view_offset;
        follow->look_height = params->look_height;
        FastVecScale(gravity_offset, g_hero.gravity_dir,  - tail->height);
        FastVecAdd(state->target.origin, g_hero.motion.pos, gravity_offset);
        FastVecSub(tail, position, state->target.origin);
        qcopy(state->orbit.eased_offset, tail);
        FastVecScale(gravity_offset, g_hero.gravity_dir,  - follow->look_height);
        FastVecAdd(state->target.look, g_hero.motion.pos, gravity_offset);
        qcopy(state->target.eased_look, state->target.look);
        qcopy(follow, g_hero.motion.pos);
        qcopy(state->target.eased, follow);
        qcopy(state, camera_position);
        qcopy(state->collision.eye, camera_position);
        *(int *)&snap->pull_in = 0;
        *(int *)&reset->tilt = 0;
        reset->look_height = follow->look_height;
        {
            float zero = reset->tilt;
            float distance = tail->height;
            reset->height = distance;
            reset->pitch_down = 0;
            reset->tilt_vel = zero;
            reset->height_vel = zero;
            reset->look_height_vel = zero;
        }
    }
    ++params->ticks;
    if (params->ticks>167) params->ticks = 167;
    if (params->distance!=0.0f) {
        follow_camera_set_distance(0, params->distance, 0.003f);
        follow_camera_no_pull_back();
    }
    if (params->height!=0.0f) follow_camera_set_height(params->height, 0.003f);
    if (params->look_height!=0.0f) follow_camera_set_look_height(0, params->look_height, 0.005f);
    if (params->auto_pitch!=0.0f) follow_camera_set_auto_pitch(params->auto_pitch*DEG(1));
    if (params->orbit_clamp==0) set_follow_camera_orbit_clamp_mode(0);
    if (params->view_offset!=0.0f) follow_camera_set_view_offset_pal(params->view_offset, 60.0f, 60.0f);
}


#define SDA_OBJ __attribute__((section(".sdata")))
extern CameraDef *g_camera_defs_l00 SDA_OBJ;
extern char g_object_derived_table_a_l00[] SDA_OBJ;
extern char g_object_derived_table_b_l00[] SDA_OBJ;
extern char g_object_derived_table_c_l00[] SDA_OBJ;
extern char g_hud_widget_table_l00[] SDA_OBJ;
extern int g_current_game_mode_l00 __attribute__((sda));
extern void UpdateVolumeAimCamera_pal(Camera *);

/* Looks the owner's table entry up (index half-word at +0x84, 0x20 bytes per entry, the
   entry's own pointer at +0x1C) and clears its flag half-word at +0x26 and its word at
   +0x20, but only when the entry is still idle, the global gate allows it and the extra
   check accepts the owner. */
int cam_update_entry_reset_pal(Camera *camera)
{
    VolumeCameraInfo *params = g_camera_defs_l00[camera->def_index].info;

    if (params->left != 0) {
        return 0;
    }
    if (g_current_game_mode_l00 != GAME_MODE_PLAY) {
        if (cam_test_trigger_volumes_pal(camera) != 0) {
            params->left = 0;
            params->ticks = 0;
            return 0;
        }
    }
    UpdateVolumeAimCamera_pal(camera);
    return 0;
}
