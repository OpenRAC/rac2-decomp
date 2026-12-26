#include "common.h"
#include "pvars/guided_rocket.h"
#include "structs/moby.h"

extern void FastVecSub(void *,void *,void *);
extern float FastVecLength(void *);
extern void mat_build_rotation_toward_vector(void *,void *,void *,int,float);
extern float IntToFloat(int);
extern void FastVecCross(void *,void *,void *);
extern float FastVecDot(void *,void *);
extern float FastArcSin(float);
extern float math_fabs(float);
extern void vec_scale_to_length(void *,void *,float);
extern float math_step_spring_damper_stored(char *,float,float,float,float,float);
extern float FastSin(float),FastCos(float);
extern void FastVecScale(void *,void *,float);
extern void vec_rotate_by_quaternion(void *,void *,void *);
/* Turns a missile toward a target, limited by how fast it can turn. Returns how sharply it is turning, from 0 to 1. */
float missile_steer_toward_target(Moby *object,void *target,void *up)
{
    float difference[4],axis[4],fallback[4];
    GuidedRocketVars *state=object->pvars;
    float distance,ratio,dot,length,angle,step,fraction=0.0f;
    FastVecSub(difference,target,object->position);
    distance=FastVecLength(difference);
    if(distance==0.0f) return fraction;
    if(distance<1.5f) { mat_build_rotation_toward_vector(state,state,difference,0,0.5f); return fraction; }
    state->frames=(unsigned short)state->frames+1;
    if(state->frames>30) state->frames=30;
    ratio=IntToFloat(state->frames)/IntToFloat(30);
    FastVecCross(axis,difference,state);
    dot=FastVecDot(state,difference);
    length=FastVecLength(state)*FastVecLength(difference);
    if(length==0.0f) return fraction;
    angle=1.57079637f-FastArcSin(dot/length);
    if(math_fabs(angle)>2.879793644f) {
        FastVecCross(fallback,state,up); FastVecCross(axis,fallback,state);
    }
    vec_scale_to_length(axis,axis,1.0f);
    step=math_step_spring_damper_stored(&state->fraction,0.0f,angle*0.5f,ratio*0.025f,0.3f,0.0f);
    fraction=state->fraction*57.29577255f;
    if(fraction>1.0f) fraction=1.0f;
    FastVecScale(axis,axis,FastSin(step)); axis[3]=FastCos(step);
    vec_rotate_by_quaternion(state,state,axis);
    return fraction;
}
