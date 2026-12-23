#include "include_asm.h"
#include "names.h"
typedef int TI128 __attribute__((mode(TI)));

typedef struct {
    char pad0[0x10];
    float m10[4];
    char pad20[0xC0 - 0x20];
    float mC0[4];
    char padD0[0x10];
    float mE0[4];
} Model;

typedef struct {
    char pad0[0x20];
    Model *model;
    int f24;
    float f28;
    float f2C;
    float f30;
    float f34;
    char pad38[0x60 - 0x38];
    float v60[4];
} Ent;

typedef struct {
    char pad0[0x1C];
    Ent *ent;
} RecordView;

typedef struct {
    float m0[4];
    float m10[4];
    float m20[4];
    float m30[4];
    char pad40[0x84 - 0x40];
    short idx;
} Self;

extern float math_fabs(float);
extern void vec_scale_to_length(void *, void *, float);
extern void FastVecAdd(void *, void *, void *);
extern void FastVecSub(void *, void *, void *);
extern void FastVecCross(void *, void *, void *);
extern RecordView *g_camera_def_table;
extern float g_cam_trigger_model_param_a __attribute__((sda));
extern float g_cam_trigger_model_param_b __attribute__((sda));
extern int g_cam_trigger_model_flags __attribute__((sda));

/* Sets the camera's position and direction from the trigger's model and fixed offsets. */
void cam_set_from_trigger_model(Self *camera)
{
    float back_offset[4];
    float rise_offset[4];
    float point[4];
    float world_up[4];
    Ent *settings;
    Model *model;

    settings = g_camera_def_table[camera->idx].ent;
    settings->f28 = g_cam_trigger_model_param_a;
    settings->f2C = g_cam_trigger_model_param_b;
    settings->f30 = math_fabs(g_cam_trigger_model_param_a);
    settings->f34 = g_cam_trigger_model_param_b;
    model = settings->model;
    *(TI128 *)settings->v60 = *(TI128 *)model->mE0;
    vec_scale_to_length(back_offset, model->mC0, settings->f28);
    vec_scale_to_length(rise_offset, settings->model->mE0, settings->f2C);
    FastVecAdd(point, rise_offset, back_offset);
    FastVecAdd(camera->m30, point, settings->model->m10);
    FastVecAdd(point, camera->m30, back_offset);
    *(TI128 *)world_up = 0;
    world_up[2] = 1.0f;
    world_up[3] = 1.0f;
    FastVecSub(camera->m0, camera->m30, point);
    vec_scale_to_length(camera->m0, camera->m0, 1.0f);
    FastVecCross(camera->m10, camera->m0, world_up);
    vec_scale_to_length(camera->m10, camera->m10, 1.0f);
    FastVecCross(camera->m20, camera->m10, camera->m0);
    settings->f24 = g_cam_trigger_model_flags;
}
