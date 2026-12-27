#include "common.h"
#include "structs/camera.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "game/moby.h"
#include "game/camera.h"

extern CameraSystem g_camera;

typedef struct {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ s32 duration;
    /* 0x08 */ u8 pad_08[0x38];
    /* 0x40 */ s32 flags;
    /* 0x44 */ f32 unk_44;
    /* 0x48 */ s32 unk_48;
} SetCamera5PoseTransition;

/* Moves the camera to a new place and turning, then starts a blend or hold that lasts the given time. */
void SetCamera5Pose(VecQuad *position, VecQuad *rotation, int mode, int duration, int flags) {
    VecQuad pos, rot, oldpos, oldrot;
    Camera *camera = cam_find_record(5);
    SetCamera5PoseTransition *transition;
    char *state, *statepos, *staterot;
    qcopy(&pos, position);
    qcopy(&rot, rotation);
    qcopy(&oldpos, g_camera.pos);
    qcopy(&oldrot, g_camera.rot);
    cam_switch_active(camera);
    state = camera->state_buf;
    camera->handoff_state = 1;
    transition = state + 0xE0;
    statepos = state + 0x80;
    qcopy((char *)camera->pos, &pos);
    qcopy((char *)g_camera.pos, &pos);
    qcopy((char *)camera->type_data, &rot);
    qcopy(statepos, &pos);
    staterot = state + 0x90;
    qcopy(staterot, &rot);
    transition->flags = flags;
    camera->mode = mode;
    switch (mode) {
    case 3:
        transition->unk_44 = 1.0f;
        transition->unk_48 = 0;
        qcopy((char *)camera->pos, &oldpos);
        qcopy((char *)camera->type_data, &oldrot);
        qcopy(state + 0x110, g_hero.motion.pos);
        cam_compute_direction_angles(state + 0xFC, &oldpos, g_hero.motion.pos);
        /* fall through */
    case 2:
        transition->duration = duration;
        *(int *)(state + 0xE0) = duration;
        break;
    }
}
