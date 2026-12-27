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
extern char *g_camera_defs_l00 __attribute__((section(".sdata")));
extern CameraSystem g_camera_l00;
typedef struct { char pad[0x30]; char pos[16]; char rest[0x40]; } Entry_b0898;
extern Entry_b0898 *g_cuboids_l00 __attribute__((section(".sdata")));

/* Tests whether the hero is inside any of the trigger's volumes (cuboid, record volume, sphere), after
   checking the camera is free and the hero is slow enough; returns 1 when it is. */
int cam_test_trigger_volumes_pal(char *trigger)
{
    Camera *owner = g_camera_l00.current;
    FollowCameraState *sub = owner->state_buf;
    FollowCameraOrbit *move = &sub->orbit;
    FollowCameraTurn *rot = &sub->turn;
    char *params = *(char **)(g_camera_defs_l00 + *(short *)(trigger + 0x84) * 32 + 28);
    unsigned int mode;
    if (owner->id != 0) return 0;
    mode = g_hero.vehicle_mode - 1 < 2U;
    if (*(short *)(params + 0x4A) && !mode) return 0;
    if (*(short *)(params + 0x48) && mode) return 0;
    if (*(int *)(params + 0x34)) {
        if (math_fabs(move->yaw_step) > 0.01f) return 0;
        if (math_fabs(rot->pitch) > 0.01f) return 0;
    }
    if ((unsigned int)(g_hero.state.current - 0x62) >= 2 && g_hero.motion.flat_speed > PAL_SPEED(PER_SEC(1))) return 0;
    if (*(int *)(params + 0xC) >= 0) {
        if (g_hero.state.current == HERO_STATE_APPROACH_TARGET_POSE && vec_distance_xy(g_hero.motion.pos, g_cuboids_l00[*(int *)(params + 0xC)].pos) < 3.0f) return 1;
        if (IsPointInCuboid(g_hero.motion.pos, *(int *)(params + 0xC))) return 1;
    }
    if (*(int *)(params + 0x10) >= 0) {
        if (g_hero.state.current == HERO_STATE_APPROACH_TARGET_POSE && vec_distance_xy(g_hero.motion.pos, g_cuboids_l00[*(int *)(params + 0x10)].pos) < 3.0f) return 1;
        if (coll_point_inside_record_volume(g_hero.motion.pos, *(int *)(params + 0x10))) return 1;
    }
    if (*(int *)(params + 8) >= 0) {
        if (g_hero.state.current == HERO_STATE_APPROACH_TARGET_POSE && vec_distance_xy(g_hero.motion.pos, g_cuboids_l00[*(int *)(params + 8)].pos) < 3.0f) return 1;
        if (coll_is_point_inside_unit_sphere(g_hero.motion.pos, *(int *)(params + 8))) return 1;
    }
    *(short *)(params + 0x26) = 1;
    return 0;
}


typedef struct Row {
    float position[3];
    char pad[8];
    float pitch;
    float yaw;
    char *params;
} Row;
extern int cam_test_trigger_volumes_pal(char *);
extern void follow_camera_set_view_offset_pal(float, float, float);

/* Initializes and updates the aim - camera volume, including follow - camera offsets. */
void UpdateVolumeAimCamera_pal(Camera *camera)
{
    float position[4] __attribute__((aligned(16)));
    char to_position[16] __attribute__((aligned(16)));
    char gravity_offset[16] __attribute__((aligned(16)));
    char horizontal[16] __attribute__((aligned(16)));
    char *params = *(char **)(g_camera_defs_l00 + camera->def_index*32 + 0x1C);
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
            if (*(int *)(params + 0x20)) *(short *)(params + 0x26) = 1;
            *(int *)(params + 0x20) = 0;
            return;
        }
        if (!(g_pad_state.held&PAD_L1)) goto run;
    }
    if (*(int *)(params + 0x20)) *(short *)(params + 0x26) = 1;
    *(int *)(params + 0x20) = 0;
    cam_release_request_slot(camera);
    return;
run:
    if (*(int *)(params + 0x20)<2) {
        if (*(float *)(params + 0x2C)==0.0f && *(float *)(params + 0x30)==0.0f) {
            char *table = g_camera_defs_l00;
            *(float *)(params + 0x2C) = *(float *)(table + camera->def_index*32 + 0x14);
            *(float *)(params + 0x30) = *(float *)(table + camera->def_index*32 + 0x18);
        }
        yaw = fast_arc_tan(
            g_hero.motion.pos[0] - ((Row *)g_camera_defs_l00)[camera->def_index].position[0],
            g_hero.motion.pos[1] - ((Row *)g_camera_defs_l00)[camera->def_index].position[1]);
        if (FastDiffRots(*(float *)(params + 0x30), yaw)>DEG(2))
            *(float *)(params + 0x44) = fast_subtract_rotations(*(float *)(params + 0x30), yaw);
        position[0] = ((Row *)g_camera_defs_l00)[camera->def_index].position[0];
        position[1] = ((Row *)g_camera_defs_l00)[camera->def_index].position[1];
        position[2] = ((Row *)g_camera_defs_l00)[camera->def_index].position[2];
        position[3] = 0.0f;
        FastVecSub(to_position, position, g_hero.motion.pos);
        height = FastVecDot(to_position, g_hero.gravity_dir);
        FastVecScale(gravity_offset, g_hero.gravity_dir, height);
        FastVecSub(horizontal, to_position, gravity_offset);
        *(float *)(params + 0x38) = FastVecLength(horizontal);
        *(float *)(params + 0x3C) =  - height;
        pitch = *(float *)(params + 0x2C);
        if (math_fabs(pitch)==DEG(90)) *(float *)(params + 0x40) = 0.0f;
        else {
            tangent = FastSin(pitch);
            tangent/=FastCos(pitch);
            *(float *)(params + 0x40) = *(float *)(params + 0x3C) - *(float *)(params + 0x38)*tangent;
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
        tail->distance = *(float *)(params + 0x38);
        tail->height = *(float *)(params + 0x3C);
        reset->yaw_offset = *(float *)(params + 0x44);
        follow->look_height = *(float *)(params + 0x40);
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
    ++*(int *)(params + 0x20);
    if (*(int *)(params + 0x20)>167) *(int *)(params + 0x20) = 167;
    if (*(float *)(params + 0x38)!=0.0f) {
        follow_camera_set_distance(0, *(float *)(params + 0x38), 0.003f);
        follow_camera_no_pull_back();
    }
    if (*(float *)(params + 0x3C)!=0.0f) follow_camera_set_height(*(float *)(params + 0x3C), 0.003f);
    if (*(float *)(params + 0x40)!=0.0f) follow_camera_set_look_height(0, *(float *)(params + 0x40), 0.005f);
    if (*(float *)(params + 0x28)!=0.0f) follow_camera_set_auto_pitch(*(float *)(params + 0x28)*DEG(1));
    if (*(short *)(params + 0x24)==0) set_follow_camera_orbit_clamp_mode(0);
    if (*(float *)(params + 0x44)!=0.0f) follow_camera_set_view_offset_pal(*(float *)(params + 0x44), 60.0f, 60.0f);
}


#define SDA_OBJ __attribute__((section(".sdata")))
extern char *g_camera_defs_l00 SDA_OBJ;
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
int cam_update_entry_reset_pal(Camera *trigger)
{
    char *params = *(char **)(g_camera_defs_l00 + trigger->def_index * 0x20 + 0x1C);

    if (*(short *)(params + 0x26) != 0) {
        return 0;
    }
    if (g_current_game_mode_l00 != GAME_MODE_PLAY) {
        if (cam_test_trigger_volumes_pal(trigger) != 0) {
            *(short *)(params + 0x26) = 0;
            *(int *)(params + 0x20) = 0;
            return 0;
        }
    }
    UpdateVolumeAimCamera_pal(trigger);
    return 0;
}
