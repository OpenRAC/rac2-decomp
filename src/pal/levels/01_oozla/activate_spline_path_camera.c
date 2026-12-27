/* ActivateSplinePathCamera_pal, the PAL copy of ActivateSplinePathCamera: the same C, where the duration is
 * scaled to 50 Hz in both places and pos, angles and scale take their stack slots in another order. */
#include "common.h"
#include "structs/path.h"
#include "structs/cuboid.h"
#include "globals/view_params.h"
#include "pal_frames.h"
#include "structs/camera.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "globals/render_scales.h"
#include "globals/camera_path_configs.h"

typedef struct { f32 stiffness, damping; u8 pad[8]; Vec4 value; } PathSpring;
typedef struct { s32 a, b; f32 distance, angleDistance; s32 c; s16 d, duration; } PathMotion;
typedef struct { PathSpring position, rotation; PathMotion motion; PathCameraZoom marks; } PathState;
typedef struct { s32 count; u8 pad[12]; Vec4 points[1]; } PathRecord;
typedef struct { Vec4 transform[4]; u8 pad40[0x30]; PathState *state; u8 pad74[0x10]; s16 config; } PathObject;
extern CameraDef *g_camera_defs_l01;
extern ViewParams g_view_params_l01;
extern CameraSystem g_camera_l01;
extern LevelPath *g_paths_l01[];
extern Cuboid *g_cuboids_l01 __attribute__((sda));
extern s32 SetHeroMoveState_pal(s32,s32);
extern void hero_reset_position_and_direction_pal(void *,void *,s32,s32);
/* Starts a camera path: resets its motion and mark records, measures both
 * paths' segment lengths, primes both springs and copies the template transform. */
void ActivateSplinePathCamera_pal(void *arg) {
    Vec4 orientation;
    PathObject *obj=arg;
    PathCameraInfo *settings=g_camera_defs_l01[obj->config].info;
    PathCameraZoom *marks;
    PathSpring *spring;
    PathMotion *motion;
    s32 i;
    f32 distance, factor;
    Vec4 *scale,*pos,*angles;
    settings->started=3;
    motion=&obj->state->motion;
    motion->a=0;
    motion->b=0;
    motion->distance=0;
    motion->angleDistance=0;
    motion->c=0;
    motion->d=0;
    motion->duration=PAL_FRAMES(settings->frames);
    marks=&obj->state->marks;
    for(i=0;i<8;i++) {
        marks->fov[i]=0;
        marks->point[i]=-1;
    }
    factor=g_view_params_l01.fov;
    scale=&obj->transform[3]; pos=&obj->transform[1]; angles=&obj->transform[2];
    marks->old_fov=fast_arc_tan(1.0f,factor)*2.0f;
    if(settings->path>=0) {
        s32 i, marked=0; LevelPath *path;
        path=(PathRecord *)g_paths_l01[settings->path];
        for(i=0;i<path->count;i++) {
            if(path->points[i].w>0) {
                marks->fov[marked]=path->points[i].w;
                marks->point[marked]=i;
                marked++;
            }
            distance=fast_vec_dist(&path->points[i],(Vec4 *)&path->points[(i+1)%path->count]);
            path->points[i].w=distance;
            if(i<path->count-1) motion->distance+=distance;
        }
    }
    if(settings->frames>0)
        settings->speed=(motion->distance/IntToFloat(PAL_FRAMES(settings->frames)))*60.0f;
    if(settings->look_path>=0) {
        s32 i; LevelPath *path;
        path=(PathRecord *)g_paths_l01[settings->look_path];
        for(i=0;i<path->count;i++) {
            distance=fast_vec_dist(&path->points[i],(Vec4 *)&path->points[(i+1)%path->count]);
            path->points[i].w=distance;
            if(i<path->count-1) motion->angleDistance+=distance;
        }
    }
    spring=&obj->state->position;
    spring->stiffness=0.03f; spring->damping=0.2f;
    vec_clear_128(&spring->value);
    spring=&obj->state->rotation;
    spring->stiffness=0.03f; spring->damping=0.2f;
    vec_clear_128(&spring->value);
    { Camera *template=g_camera_l01.previous;
    qcopy(scale,template->pos);
    qcopy(obj,template);
    qcopy(pos,template->basis[1]);
    qcopy(angles,template->basis[2]); }
    { s32 camera_index=settings->hero_cuboid;
    if(camera_index<0) SetHeroMoveState_pal(111,1);
    else {
        u8 (*cameras)[128]=(void *)g_cuboids_l01;
        orientation.q=0; orientation.f[3]=1;
        hero_reset_position_and_direction_pal(cameras[camera_index]+0x30,&orientation,111,0);
    } }
}
