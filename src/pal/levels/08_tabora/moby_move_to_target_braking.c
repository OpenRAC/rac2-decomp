#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"
typedef unsigned int u128 __attribute__((mode(TI)));
extern void FastVecSub(void *,void *,void *);
extern void FastVecAdd(void *,void *,void *);
extern void FastVecScale(void *,void *,float);
extern void vec_scale_to_length(void *,void *,float);
extern void clamp_vector_length(void *,void *,float);
extern float FastVecLength(void *);
extern float IntToFloat(int);
extern float math_ease_out_quad(float);
extern float math_turn_angle_toward_target(float,float,float,void *,float,float);
extern int moby_move_and_collide(void *,void *,int,float,float,float);

/* Moves the moby toward its target point, braking as it gets close, and turns it; returns 1 while braking (PAL: 50 Hz scaled). */
int moby_move_to_target_braking_pal(Moby *moby,float accel,float speed,float turn,float blend,float angle) {
    float old[4] __attribute__((aligned(16)));
    float dir[4] __attribute__((aligned(16)));
    char *vars=moby->pvars;
    float distance, velocity, limit, timer;
    int braking=0;
    *(u128 *)old=*(u128 *)moby->position;
    speed *= 0.020000001f;
    accel *= 0.00040000002f;
    FastVecSub(dir,vars+0x180,moby->position);
    distance=FastVecLength(dir);
    velocity=FastVecLength(vars+0x190);
    if (distance < velocity*(velocity/accel)) {velocity-=accel; braking=1;}
    else velocity += accel*math_ease_out_quad((speed-velocity)/speed);
    vec_scale_to_length(dir,dir,velocity);
    FastVecScale(vars+0x190,vars+0x190,blend);
    FastVecScale(dir,dir,1.0f-blend);
    FastVecAdd(vars+0x190,vars+0x190,dir);
    FastVecAdd(vars+0x190,vars+0x190,vars+0x1A0);
    moby->position[2]+=2.0f;
    timer=IntToFloat(*(s16 *)(vars+0x1BE));
    { float divisor=IntToFloat(100); timer *= 6.0f; limit=timer/divisor; }
    if(limit>6.0f)limit=6.0f;
    moby_move_and_collide(moby,vars+0x190,0,0.0f,limit,0.0f);
    moby->position[2]-=2.0f;
    FastVecSub(vars+0x190,vars+0x190,vars+0x1A0);
    *(float *)(vars+0x208)=math_turn_angle_toward_target(*(float *)(vars+0x208),turn,0.0008377582f,vars+0x1C0,0.0025132746f,0.04188791f);
    moby->rot[1]=math_turn_angle_toward_target(moby->rot[1],angle,0.0006981318f,vars+0x220,0.0025132746f,0.04188791f);
    FastVecScale(vars+0x1A0,vars+0x1A0,0.95f);
    FastVecSub(dir,moby->position,old);
    clamp_vector_length(dir,dir,0.16000001f);
    FastVecAdd(moby->position,old,dir);
    return braking;
}
