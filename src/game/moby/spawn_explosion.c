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
extern void EmitExplosionParticles(char *, void *, void *, float);
/* The camera: its position at 0x140 and the shake fields func_0032DD40 also sets. */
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

/* Creates an explosion moby at the position, fills in its particle counts and size, and emits
   the particles. When it passes the view check and is within 48 units of the camera, a nonzero
   shake_camera also shakes the camera. Returns the moby, or 0 if none could be created. */
char *SpawnExplosion(EffectVector *position, int shake_camera, int puff_count, int puff_count_2,
                  int puff_count_3, int spark_count, int trail_count, int orient, float size, float distance,
                  int has_shockwave, int extra, int flags, char *owner)
{
    EffectVector delta, radial, attachment, sphere, direction;
    Moby *moby;
    EffectState *pvars;
    float angle;
    EffectCamera *camera;
    moby=CreateMoby(0x13A0 /* moby class 5024 */);
    if (moby) {
        moby->update_dist=255;
        moby->state=0;
        SHORT_AT(moby,0x32)=255;
        pvars=moby->pvars;
        qcopy(moby->position,position);
        FLOAT_AT(moby,0x1C)=1.0f;
        FastVecSub(&delta,&g_active_camera.position,moby->position);
        vec_scale_to_length(&delta,&delta,1.0f);
        gravity_get_up_direction(moby->position,(char *)&radial,1);
        qcopy(moby->rot_rows,&delta);
        FastVecCross(moby->rot_rows[1],moby->rot_rows,&radial);
        vec_scale_to_length(moby->rot_rows[1],moby->rot_rows[1],1.0f);
        FastVecCross(moby->rot_rows[2],moby->rot_rows[1],moby->rot_rows);
        FLOAT_AT(moby,0xCC)=FLOAT_AT(moby,0xDC)=FLOAT_AT(moby,0xEC)=0.0f;
        pvars->values[0]=puff_count;
        pvars->values[1]=puff_count_2;
        pvars->values[2]=puff_count_3;
        pvars->values[3]=spark_count;
        pvars->values[4]=trail_count;
        pvars->mode=has_shockwave;
        pvars->size=size;
        pvars->duration=pvars->time=60;
        pvars->inner=size+size;
        pvars->outer=size*4.0f;
        pvars->extra=extra;
        pvars->flags=flags;
        pvars->orient=orient;
        pvars->owner=owner;
        qzero_nc(&attachment);
        if (owner) moby_transform_point_by_attachment(moby,owner,moby->position,(char *)&attachment);
        qcopy(&sphere,moby->position);
        sphere.w=size*3.0f;
        if (fast_bsphere_check(&sphere,128.0f)==1) {
            pvars->visible=10;
            pvars->fade=0.1f;
            if (fast_vec_dist(position,&g_active_camera.position)<48.0f && shake_camera) {
                camera=&g_active_camera;
                camera->shake_flag=0;
                camera->shake_duration=40;
                camera->shake_amplitude=0.075f;
            }
            if (pvars->orient) {
                FastVecSub(&direction,moby->position,&g_active_camera.position);
                vec_scale_to_length(&direction,&direction,1.0f);
                angle=1.5707963705062866f-FastArcSin(FastVecDot(&direction,&g_active_camera.forward));
                if (angle<0.45378565788269043f) pvars->orient=1;
                else pvars->orient=0;
            }
        } else {
            pvars->visible=0;
            pvars->orient=0;
        }
        EmitExplosionParticles(moby,&radial,&attachment,distance);
    }
    return moby;
}
