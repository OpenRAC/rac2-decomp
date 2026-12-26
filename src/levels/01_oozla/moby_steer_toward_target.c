#include "common.h"
#include "pvars/mutant_firefly.h"
#include "structs/moby.h"
#include "structs/hero.h"

extern float fast_arc_tan(float,float),vec_length_xy(void *),vec_distance_xy(void *,void *);
extern void FastVecSub(void *,void *,void *),FastVecAdd(void *,void *,void *);
struct family_27f9_object;
extern float MobySpringTurn(struct family_27f9_object *,float,float *,float,float,float);
extern float FastCos(float),FastSin(float);
extern float coll_get_ground_height_with_limit(void *,float,float,float,float);
/* Scalar view of g_hero.motion.pos[2] (its z): retail addresses it on its own. */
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
int moby_l01_steer_toward_target(Moby *moby,float turn_acceleration,float turn_damping,float turn_max_speed,float acceleration,float brake,float maxspeed,float altitude,float deadzone)
{
    MutantFireflyVars *pvars=moby->pvars;
    float to_target[4] __attribute__((aligned(16)));
    float next_position[4] __attribute__((aligned(16)));
    float target_heading, distance, speed_gain, max_speed_gain, speed_limit, pitch, min_height;
    int flags=0;
    target_heading=fast_arc_tan(pvars->goal[0]-moby->position[0],pvars->goal[1]-moby->position[1]);
    FastVecSub(to_target,pvars->goal,moby->position);
    distance=vec_length_xy(to_target)-deadzone;
    if(distance<0.0f) distance=0.0f;
    max_speed_gain=ScaleAcceleration(acceleration,0.00027777778450399637f);
    speed_gain=ScaleAcceleration(acceleration,distance*0.00027777778450399637f);
    if(max_speed_gain<speed_gain) speed_gain=max_speed_gain;
    pvars->radius+=speed_gain;
    if(distance<pvars->radius*10.0f)
        pvars->radius-=brake*pvars->radius;
    if(distance<deadzone) flags=8;
    speed_limit=maxspeed*pvars->fall_speed*0.01666666753590107f;
    if(speed_limit<pvars->radius) pvars->radius=speed_limit;
    else if(pvars->radius<-speed_limit) pvars->radius=-speed_limit;
    MobySpringTurn((struct family_27f9_object *)moby,target_heading,(float *)&pvars->turn_speed,
        turn_acceleration*0.000004848137450608192f,turn_damping*0.000004848137450608192f,turn_max_speed*0.0002908882452175021f);
    next_position[0]=FastCos(target_heading)*pvars->radius*10.0f;
    next_position[1]=FastSin(target_heading)*pvars->radius*10.0f;
    next_position[2]=0.0f;
    FastVecAdd(next_position,next_position,moby->position);
    min_height=pvars->min_height;
    if(moby->state==8) min_height = min_height > g_hero.motion.pos[2] ? min_height : g_hero.motion.pos[2];
    next_position[2]=coll_get_ground_height_with_limit(next_position,pvars->ground_point[2]+2.0f,pvars->ground_point[2]-3.0f,min_height,pvars->ground_offset);
    if(vec_distance_xy(moby->position,(&g_hero.motion))<5.0f && g_hero.motion.pos[2]<next_position[2]) next_position[2]=g_hero.motion.pos[2];
    next_position[2]+=altitude;
    pitch=fast_arc_tan(vec_distance_xy(moby->position,next_position),next_position[2]-moby->position[2]);
    vec_build_spherical_offset(&pvars->movement,pvars->radius,moby->rot[2],pitch);
    if(moby->state!=8) pvars->height_speed*=0.4f;
    else if((unsigned int)(moby->behavior-1)<2) {
        pvars->movement=0;
        pvars->unk_1F4=0;
    }
    flags|=moby_move_and_collide(moby,&pvars->movement,0,0.0f,0.3f,0.0f);
    moby->rot[1]=math_turn_angle_toward_target((float *)(&pvars->pitch_velocity),moby->rot[1],-pitch,
        0.0017453294713050127f,0.0008726647356525064f,0.0008726647356525064f);
    if(pvars->unk_238>0 && coll_test_point_against_shapes(moby->position,pvars->shape_index,pvars->shape_b,pvars->shape_c,-1)==0) flags|=7;
    if(flags&7) MobySpringTurn((struct family_27f9_object *)moby,target_heading,(float *)&pvars->turn_speed,
        turn_acceleration*0.000014544411897077225f,turn_damping*0.000004848137450608192f,turn_max_speed*0.0008726647356525064f);
    return flags;
}
