#include "common.h"

#define I32(p,o) (*(int *)((p)+(o)))
#define F32(p,o) (*(float *)((p)+(o)))
extern float mat_fast_helper_a(float,float),vec_length_xy(void *),vec_distance_xy(void *,void *);
extern void FastVecSub(void *,void *,void *),FastVecAdd(void *,void *,void *);
struct family_27f9_object;
extern float MobySpringTurn(struct family_27f9_object *,float,float *,float,float,float);
extern float math_fast_sin_or_cos_a(float),math_fast_sin_or_cos_b(float);
extern float coll_get_ground_height_with_limit(void *,float,float,float,float);
extern float g_hero_position[];
/* Scalar view of D_00189EA0[2] (its z): retail addresses it on its own. */
extern float g_hero_height_limit;
extern void vec_build_spherical_offset(float *,float,float,float);
extern int moby_move_and_collide(void *,void *,int,float,float,float);
extern float math_turn_angle_toward_target(float *,float,float,float,float,float);
extern int coll_test_point_against_shapes(void *,int,int,int,int);
static __inline__ float ScaleAcceleration(float acceleration, float distance)
{
    return acceleration * distance;
}

/* Steers a flying moby towards the target point kept in its pvars, speeding up and braking with
   distance, turning with a damped spring and following the ground height. Speed, acceleration
   and turn values are given per second (turn values in degrees). Returns the collision flags,
   with 8 added inside the deadzone; bits 0-2 mean something was hit. */
int moby_l01_steer_toward_target(u8 *moby,float turn_acceleration,float turn_damping,float turn_max_speed,float acceleration,float brake,float maxspeed,float altitude,float deadzone)
{
    u8 *pvars=*(u8 **)(moby+0x68);
    float to_target[4] __attribute__((aligned(16)));
    float next_position[4] __attribute__((aligned(16)));
    float target_heading, distance, speed_gain, max_speed_gain, speed_limit, pitch, min_height;
    int flags=0;
    target_heading=mat_fast_helper_a(F32(pvars,0x1e0)-F32(moby,0x10),F32(pvars,0x1e4)-F32(moby,0x14));
    FastVecSub(to_target,pvars+0x1e0,moby+0x10);
    distance=vec_length_xy(to_target)-deadzone;
    if(distance<0.0f) distance=0.0f;
    max_speed_gain=ScaleAcceleration(acceleration,0.00027777778450399637f);
    speed_gain=ScaleAcceleration(acceleration,distance*0.00027777778450399637f);
    if(max_speed_gain<speed_gain) speed_gain=max_speed_gain;
    F32(pvars,0x240)+=speed_gain;
    if(distance<F32(pvars,0x240)*10.0f)
        F32(pvars,0x240)-=brake*F32(pvars,0x240);
    if(distance<deadzone) flags=8;
    speed_limit=maxspeed*F32(pvars,0x28c)*0.01666666753590107f;
    if(speed_limit<F32(pvars,0x240)) F32(pvars,0x240)=speed_limit;
    else if(F32(pvars,0x240)<-speed_limit) F32(pvars,0x240)=-speed_limit;
    MobySpringTurn((struct family_27f9_object *)moby,target_heading,(float *)(pvars+0x244),
        turn_acceleration*0.000004848137450608192f,turn_damping*0.000004848137450608192f,turn_max_speed*0.0002908882452175021f);
    next_position[0]=math_fast_sin_or_cos_a(target_heading)*F32(pvars,0x240)*10.0f;
    next_position[1]=math_fast_sin_or_cos_b(target_heading)*F32(pvars,0x240)*10.0f;
    next_position[2]=0.0f;
    FastVecAdd(next_position,next_position,moby+0x10);
    min_height=F32(pvars,0x27c);
    if(moby[0x20]==8) min_height = min_height > g_hero_height_limit ? min_height : g_hero_height_limit;
    next_position[2]=coll_get_ground_height_with_limit(next_position,F32(pvars,0x1d8)+2.0f,F32(pvars,0x1d8)-3.0f,min_height,F32(pvars,0x288));
    if(vec_distance_xy(moby+0x10,g_hero_position)<5.0f && g_hero_position[2]<next_position[2]) next_position[2]=g_hero_position[2];
    next_position[2]+=altitude;
    pitch=mat_fast_helper_a(vec_distance_xy(moby+0x10,next_position),next_position[2]-F32(moby,0x18));
    vec_build_spherical_offset((float *)(pvars+0x1f0),F32(pvars,0x240),F32(moby,0xf8),pitch);
    if(moby[0x20]!=8) F32(pvars,0x1f8)*=0.4f;
    else if((unsigned int)(moby[0x95]-1)<2) {
        I32(pvars,0x1f0)=0;
        I32(pvars,0x1f4)=0;
    }
    flags|=moby_move_and_collide(moby,pvars+0x1f0,0,0.0f,0.3f,0.0f);
    F32(moby,0xf4)=math_turn_angle_toward_target((float *)(pvars+0x248),F32(moby,0xf4),-pitch,
        0.0017453294713050127f,0.0008726647356525064f,0.0008726647356525064f);
    if(I32(pvars,0x238)>0 && coll_test_point_against_shapes((char *)(moby+0x10),I32(pvars,0x210),I32(pvars,0x218),I32(pvars,0x21c),-1)==0) flags|=7;
    if(flags&7) MobySpringTurn((struct family_27f9_object *)moby,target_heading,(float *)(pvars+0x244),
        turn_acceleration*0.000014544411897077225f,turn_damping*0.000004848137450608192f,turn_max_speed*0.0008726647356525064f);
    return flags;
}
