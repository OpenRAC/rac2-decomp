#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct TaboraMobyMoveVars {
    /* 0x00 */ u8 pad_00[0x180];
    /* 0x180 */ f32 unk_180[4];
    /* 0x190 */ f32 movement[4];
    /* 0x1A0 */ f32 unk_1A0[4];
    /* 0x1B0 */ u8 pad_1B0[0xE];
    /* 0x1BE */ s16 unk_1BE;
    /* 0x1C0 */ u8 pad_1C0[0x48];
    /* 0x208 */ f32 speed;
} TaboraMobyMoveVars;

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
/* Moves the object toward its target point, speeding up and then slowing down to stop there.
   Returns 1 while it is braking. */
int moby_move_to_target_braking(Moby *moby,float accel,float speed,float turn,float blend,float angle) {
    float old[4] __attribute__((aligned(16)));
    float dir[4] __attribute__((aligned(16)));
    TaboraMobyMoveVars *vars=moby->pvars;
    float distance, velocity, limit, timer;
    int braking=0;
    *(u128 *)old=*(u128 *)moby->position;
    speed *= 0.016666668f;
    accel *= 0.00027777778f;
    FastVecSub(dir,vars->unk_180,moby->position);
    distance=FastVecLength(dir);
    velocity=FastVecLength(vars->movement);
    if (distance < velocity*(velocity/accel)) {velocity-=accel; braking=1;}
    else velocity += accel*math_ease_out_quad((speed-velocity)/speed);
    vec_scale_to_length(dir,dir,velocity);
    FastVecScale(vars->movement,vars->movement,blend);
    FastVecScale(dir,dir,1.0f-blend);
    FastVecAdd(vars->movement,vars->movement,dir);
    FastVecAdd(vars->movement,vars->movement,vars->unk_1A0);
    moby->position[2]+=2.0f;
    timer=IntToFloat(vars->unk_1BE);
    { float divisor=IntToFloat(120); timer *= 6.0f; limit=timer/divisor; }
    if(limit>6.0f)limit=6.0f;
    moby_move_and_collide(moby,vars->movement,0,0.0f,limit,0.0f);
    moby->position[2]-=2.0f;
    FastVecSub(vars->movement,vars->movement,vars->unk_1A0);
    vars->speed=math_turn_angle_toward_target(vars->speed,turn,0.0005817764904350042f,(char *)vars+0x1C0,0.0017453294713050127f,0.03490659222006798f);
    moby->rot[1]=math_turn_angle_toward_target(moby->rot[1],angle,0.0004848137323278934f,(char *)vars+0x220,0.0017453294713050127f,0.03490659222006798f);
    FastVecScale(vars->unk_1A0,vars->unk_1A0,0.95f);
    FastVecSub(dir,moby->position,old);
    clamp_vector_length(dir,dir,0.13333334f);
    FastVecAdd(moby->position,old,dir);
    return braking;
}
