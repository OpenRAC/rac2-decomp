#include "include_asm.h"


#include "common.h"
#include "structs/moby.h"
typedef struct { float x,y,z,w; } EffectVector __attribute__((aligned(16)));
extern void FastVecSub(void *, const void *, const void *);
extern void vec_scale_to_length(void *, const void *, float);
extern void FastVecCross(void *, const void *, const void *);
extern void gravity_get_up_direction(char *, char *, int);
extern int moby_transform_point_by_attachment(char *, char *, char *, char *);
extern int fast_bsphere_check(void *, float);
extern float fast_vec_dist(void *, void *);
extern float FastVecDot(void *, void *);
extern float FastArcSin(float);
extern void EmitExplosionParticles_pal(char *, void *, void *, float);
typedef struct {
    char prefix[0x140];
    EffectVector position;
    char gap150[0x10];
    float shake_amplitude;
    int unknown164;
    int shake_duration;
    int shake_flag;
    char gap170[0x200];
    EffectVector forward;
} EffectCamera;
extern EffectCamera g_active_camera;
#define FLOAT_AT(p,o) (*(float *)((char *)(p)+(o)))
#define SHORT_AT(p,o) (*(short *)((char *)(p)+(o)))
typedef struct {
    short time, duration, visible, pad6;
    float inner, outer, fade, size;
    int orient, extra;
    int values[5];
    int mode, flags;
    char *owner;
} EffectState;

/* Spawns an explosion object (CreateMoby) and starts its effect (EmitExplosionParticles). */
char *part_spawn_explosion_pal(EffectVector *position, int flash, int n0, int n1,
                  int n2, int n3, int n4, int orient, float size, float distance,
                  int mode, int extra, int flags, char *owner)
{
    EffectVector delta, radial, attachment, sphere, direction;
    Moby *object;
    EffectState *state;
    float angle;
    EffectCamera *camera;
    object=CreateMoby(0x13A0);
    if (object) {
        object->update_dist=255;
        object->state=0;
        SHORT_AT(object,0x32)=255;
        state=object->pvars;
        qcopy(object->position,position);
        FLOAT_AT(object,0x1C)=1.0f;
        FastVecSub(&delta,&g_active_camera.position,object->position);
        vec_scale_to_length(&delta,&delta,1.0f);
        gravity_get_up_direction(object->position,(char *)&radial,1);
        qcopy(object->rot_rows,&delta);
        FastVecCross(object->rot_rows[1],object->rot_rows,&radial);
        vec_scale_to_length(object->rot_rows[1],object->rot_rows[1],1.0f);
        FastVecCross(object->rot_rows[2],object->rot_rows[1],object->rot_rows);
        FLOAT_AT(object,0xCC)=FLOAT_AT(object,0xDC)=FLOAT_AT(object,0xEC)=0.0f;
        state->values[0]=n0;
        state->values[1]=n1;
        state->values[2]=n2;
        state->values[3]=n3;
        state->values[4]=n4;
        state->mode=mode;
        state->size=size;
        state->duration=state->time=50;
        state->inner=size+size;
        state->outer=size*4.0f;
        state->extra=extra;
        state->flags=flags;
        state->orient=orient;
        state->owner=owner;
        qzero_nc(&attachment);
        if (owner) moby_transform_point_by_attachment(object,owner,object->position,(char *)&attachment);
        qcopy(&sphere,object->position);
        sphere.w=size*3.0f;
        if (fast_bsphere_check(&sphere,128.0f)==1) {
            state->visible=8;
            state->fade=0.125f;
            if (fast_vec_dist(position,&g_active_camera.position)<48.0f && flash) {
                camera=&g_active_camera;
                camera->shake_flag=0;
                camera->shake_duration=33;
                camera->shake_amplitude=0.075f;
            }
            if (state->orient) {
                FastVecSub(&direction,object->position,&g_active_camera.position);
                vec_scale_to_length(&direction,&direction,1.0f);
                angle=1.5707963705062866f-FastArcSin(FastVecDot(&direction,&g_active_camera.forward));
                if (angle<0.45378565788269043f) state->orient=1;
                else state->orient=0;
            }
        } else {
            state->visible=0;
            state->orient=0;
        }
        EmitExplosionParticles_pal(object,&radial,&attachment,distance);
    }
    return object;
}

