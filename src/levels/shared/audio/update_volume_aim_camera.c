#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/camera.h"

/* Partial layouts measured from the descriptor and hero accesses below. */
typedef struct Row {
    float position[3];
    char pad[8];
    float pitch;
    float yaw;
    char *params;
} Row;

extern char *g_camera_def_table __attribute__((section(".sdata")));
extern char *g_follow_camera_object;
extern float func_00283248_1(float, float), FastDiffRots(float, float);
extern float fast_subtract_rotations(float, float), FastSin(float), FastCos(float);
extern void FastVecSub(char *, char *, char *);
extern float FastVecDot(char *, char *), FastVecLength(char *);
extern void FastVecScale(char *, char *, float);
extern void func_00282CC0_4(char *, char *, char *);
extern int cam_claim_request_slot(char *);
extern int cam_release_request_slot(char *);
extern int cam_test_trigger_volumes(char *);
extern int g_pad_pressed_flags;
extern float math_fabs(float);
extern void follow_camera_set_distance(int, float, float);
extern void follow_camera_no_pull_back(void);
extern void follow_camera_set_height(float, float);
extern void follow_camera_set_look_height(int, float, float);
extern void follow_camera_set_auto_pitch(float);
extern void set_follow_camera_orbit_clamp_mode(int);
extern void follow_camera_set_view_offset(float, float, float);

/* Initializes and updates the aim - camera volume, including follow - camera offsets. */
void UpdateVolumeAimCamera(Camera *camera)
{
    float position[4] __attribute__((aligned(16)));
    char to_position[16] __attribute__((aligned(16)));
    char gravity_offset[16] __attribute__((aligned(16)));
    char horizontal[16] __attribute__((aligned(16)));
    char *params = *(char **)(g_camera_def_table + camera->def_index*32 + 0x1C);
    char *camera_position;
    FollowCameraState *state;
    char *reset;
    FollowCameraOrbit *tail;
    FollowCameraTarget *follow;
    char *snap;
    FollowCameraState *rig;
    float yaw, height, tangent, pitch;
    if (cam_test_trigger_volumes(camera)) {
        if (cam_claim_request_slot(camera)<=0) {
            if (*(int *)(params + 0x20)) *(short *)(params + 0x26) = 1;
            *(int *)(params + 0x20) = 0;
            return;
        }
        if (!(g_pad_pressed_flags&4)) goto run;
    }
    if (*(int *)(params + 0x20)) *(short *)(params + 0x26) = 1;
    *(int *)(params + 0x20) = 0;
    cam_release_request_slot(camera);
    return;
run:
    if (*(int *)(params + 0x20)<2) {
        if (*(float *)(params + 0x2C)==0.0f && *(float *)(params + 0x30)==0.0f) {
            char *table = g_camera_def_table;
            *(float *)(params + 0x2C) = *(float *)(table + camera->def_index*32 + 0x14);
            *(float *)(params + 0x30) = *(float *)(table + camera->def_index*32 + 0x18);
        }
        yaw = func_00283248_1(
            g_hero.motion.pos[0] - ((Row *)g_camera_def_table)[camera->def_index].position[0],
            g_hero.motion.pos[1] - ((Row *)g_camera_def_table)[camera->def_index].position[1]);
        if (FastDiffRots(*(float *)(params + 0x30), yaw)>0.03490658849477768f)
            *(float *)(params + 0x44) = fast_subtract_rotations(*(float *)(params + 0x30), yaw);
        position[0] = ((Row *)g_camera_def_table)[camera->def_index].position[0];
        position[1] = ((Row *)g_camera_def_table)[camera->def_index].position[1];
        position[2] = ((Row *)g_camera_def_table)[camera->def_index].position[2];
        position[3] = 0.0f;
        FastVecSub(to_position, (char *)position, (char *)(&g_hero.motion));
        height = FastVecDot(to_position, (char *)(g_hero.gravity_dir));
        FastVecScale(gravity_offset, (char *)(g_hero.gravity_dir), height);
        FastVecSub(horizontal, to_position, gravity_offset);
        *(float *)(params + 0x38) = FastVecLength(horizontal);
        *(float *)(params + 0x3C) =  - height;
        pitch = *(float *)(params + 0x2C);
        if (math_fabs(pitch)==1.5707964897155762f) *(float *)(params + 0x40) = 0.0f;
        else {
            tangent = FastSin(pitch);
            tangent/=FastCos(pitch);
            *(float *)(params + 0x40) = *(float *)(params + 0x3C) - *(float *)(params + 0x38)*tangent;
        }
        camera_position = g_follow_camera_object;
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
        *(float *)(reset + 0x28) = *(float *)(params + 0x44);
        follow->look_height = *(float *)(params + 0x40);
        FastVecScale(gravity_offset, (char *)(g_hero.gravity_dir),  - tail->height);
        func_00282CC0_4(state->target.origin, (char *)(&g_hero.motion), gravity_offset);
        FastVecSub(tail, (char *)position, state->target.origin);
        qcopy(state->orbit.eased_offset, tail);
        FastVecScale(gravity_offset, (char *)(g_hero.gravity_dir),  - follow->look_height);
        func_00282CC0_4(state->target.look, (char *)(&g_hero.motion), gravity_offset);
        qcopy(state->target.eased_look, state->target.look);
        qcopy(follow, (char *)(&g_hero.motion));
        qcopy(state->target.eased, follow);
        qcopy(state, camera_position);
        qcopy(state->collision.eye, camera_position);
        *(int *)(snap + 0x30) = 0;
        *(int *)(reset + 0x14) = 0;
        *(float *)(reset + 4) = follow->look_height;
        {
            float zero = *(float *)(reset + 0x14);
            float distance = tail->height;
            *(float *)(reset + 8) = distance;
            *(short *)(reset + 2) = 0;
            *(float *)(reset + 0x18) = zero;
            *(float *)(reset + 0x10) = zero;
            *(float *)(reset + 0xC) = zero;
        }
    }
    ++*(int *)(params + 0x20);
    if (*(int *)(params + 0x20)>200) *(int *)(params + 0x20) = 200;
    if (*(float *)(params + 0x38)!=0.0f) {
        follow_camera_set_distance(0, *(float *)(params + 0x38), 0.003f);
        follow_camera_no_pull_back();
    }
    if (*(float *)(params + 0x3C)!=0.0f) follow_camera_set_height(*(float *)(params + 0x3C), 0.003f);
    if (*(float *)(params + 0x40)!=0.0f) follow_camera_set_look_height(0, *(float *)(params + 0x40), 0.005f);
    if (*(float *)(params + 0x28)!=0.0f) follow_camera_set_auto_pitch(*(float *)(params + 0x28)*0.01745329424738884f);
    if (*(short *)(params + 0x24)==0) set_follow_camera_orbit_clamp_mode(0);
    if (*(float *)(params + 0x44)!=0.0f) follow_camera_set_view_offset(*(float *)(params + 0x44), 60.0f, 60.0f);
}
