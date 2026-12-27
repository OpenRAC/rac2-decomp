#include "common.h"
#include "structs/path.h"
#include "globals/view_params.h"
#include "pal_frames.h"
#include "structs/vector.h"
#include "enums/hero_state.h"
#include "vector_math.h"
#include "game/hero.h"
#include "structs/camera.h"

extern ViewParams g_view_params_l00;
extern LevelPath *g_paths_l00[];
extern CameraSystem g_camera_l00;
#define SDA_OBJ __attribute__((section(".sdata")))
extern CameraDef *g_camera_defs_l00 SDA_OBJ;

typedef struct {
    u8 unknown00[0x20];
    int pathIndex;
    int secondPathIndex;
    u8 unknown28[0x10];
    u8 active;
    u8 unknown39;
    short duration;
    float speed;
    u8 unknown40[0xC];
    int eventGate;
    int initialized;
    u8 unknown54[0xC];
    float weights[8];
    int indices[8];
} PathConfig;
typedef struct {
    int first;
    int second;
    float distance;
    float secondDistance;
    int current;
    short node;
    short duration;
} MotionPrefix;

typedef struct {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ u8 pad_08[0x18];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ f32 unk_24;
} InitPathMotionSaved;

/* Sets up a path camera: clears its motion state, totals the path lengths, picks the weighted nodes,
   copies the start transform and fires the start event (PAL: 50 Hz duration). */
void InitPathMotion_pal(Camera *object)
{
    PathConfig *data = (PathConfig *)g_camera_defs_l00[object->def_index].info;
    MotionPrefix *motion;
    u8 *pathState;
    float *weights = data->weights;
    int accepted;
    float distance;
    Camera *transform;
    u8 *position;
    data->active = 1;
    motion = (MotionPrefix *)((u8 *)object->state_buf + 0x40);
    motion->first = 0;
    motion->second = 0;
    motion->distance = 0;
    motion->secondDistance = 0;
    motion->current = 0;
    motion->node = 0;
    motion->duration = PAL_FRAMES(data->duration);
    pathState = (u8 *)object->state_buf + 0x58;
    {
        int i;
        for (i = 0; i < 8; i++) {
            data->weights[i] = 0.0f;
            data->indices[i] = -1;
        }
    }
    accepted = 0;
    position = (unsigned char *)object->pos;
    *(float *)(pathState + 0x30) = fast_arc_tan(1.0f, g_view_params_l00.fov) * 2.0f;
    if (data->initialized == 0 && data->pathIndex >= 0) {
        int i;
        LevelPath *path = g_paths_l00[data->pathIndex];
        for (i = 0; i < path->count; i++) {
            float weight = path->points[i].w;
            if (weight > 0.0f) {
                weights[accepted] = weight;
                if (weight > 180.0f)
                    weights[accepted] = *(float *)(pathState + 0x30) * 57.295776f;
                data->indices[accepted] = i;
                accepted++;
            }
            distance = fast_vec_dist(&path->points[i], (char *)&path->points[((i + 1) % path->count)]);
            path->points[i].w = distance;
            if (i < path->count - 1)
                motion->distance += distance;
        }
    }
    if (data->duration > 0)
        data->speed = (motion->distance / IntToFloat(PAL_FRAMES(data->duration))) * 60.0f;
    if (data->secondPathIndex >= 0) {
        int i;
        u8 *path = (unsigned char *)g_paths_l00[data->secondPathIndex];
        for (i = 0; i < *(int *)path; i++) {
            int byte_offset = i * 16;
            distance = fast_vec_dist((char *)(path + (byte_offset + 0x10)), (char *)(path + 0x10 + ((i + 1) % *(int *)path) * 16));
            *(float *)(path + byte_offset + 0x1C) = distance;
            if (i < *(int *)path - 1)
                motion->secondDistance += distance;
        }
    }
    { u8 *saved = object->state_buf;
    *(float *)saved = 0.03f;
    ((InitPathMotionSaved *)saved)->unk_04 = 0.2f;
    vec_clear_128((VecQuad *)(saved + 0x10));
    }
    { u8 *saved = object->state_buf;
    ((InitPathMotionSaved *)saved)->unk_20 = 0.03f;
    ((InitPathMotionSaved *)saved)->unk_24 = 0.2f;
    vec_clear_128((VecQuad *)(saved + 0x30));
    }
    transform = g_camera_l00.previous;
    qcopy(position, transform->pos);
    qcopy(object, transform);
    qcopy(object->basis[1], transform->basis[1]);
    qcopy(object->basis[2], transform->basis[2]);
    if (data->eventGate == 0)
        hero_set_move_state_l00(HERO_STATE_STAND_STILL, 1);
    data->initialized = 1;
}
