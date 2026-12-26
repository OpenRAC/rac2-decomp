#include "names.h"
/* func_PAL_L01_003C1C70, the PAL copy of func_L01_003BE058: the same C, where lit 0.0008726647356525064f becomes 0.0012566373f; lit 0.0008726647356525064f becomes 0.0012566373f. */
#include "common.h"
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

/* Steers a flying moby towards a target point. It speeds up and slows down with distance, turns smoothly, follows the ground height and returns flags when it arrives or hits something (PAL version). */
int moby_l01_steer_toward_target_pal(Moby *moby,float turn,float turn2,float rate,float acceleration,float brake,float maxspeed,float altitude,float deadzone)
{
    u8 *state=moby->pvars;
    float direction[4] __attribute__((aligned(16)));
    float proposed[4] __attribute__((aligned(16)));
    float angle, distance, step, cap, limit, pitch, height;
    int flags=0;
    angle=fast_arc_tan(*(float *)(state + 0x1e0)-moby->position[0],*(float *)(state + 0x1e4)-moby->position[1]);
    FastVecSub(direction,state+0x1e0,moby->position);
    distance=vec_length_xy(direction)-deadzone;
    if(distance<0.0f) distance=0.0f;
    cap=ScaleAcceleration(acceleration,0.00040000002f);
    step=ScaleAcceleration(acceleration,distance*0.00040000002f);
    if(cap<step) step=cap;
    *(float *)(state + 0x240)+=step;
    if(distance<*(float *)(state + 0x240)*10.0f)
        *(float *)(state + 0x240)-=brake**(float *)(state + 0x240);
    if(distance<deadzone) flags=8;
    limit=maxspeed**(float *)(state + 0x28c)*0.020000001f;
    if(limit<*(float *)(state + 0x240)) *(float *)(state + 0x240)=limit;
    else if(*(float *)(state + 0x240)<-limit) *(float *)(state + 0x240)=-limit;
    MobySpringTurn((struct family_27f9_object *)moby,angle,(float *)(state+0x244),
        turn*6.981318e-06f,turn2*6.981318e-06f,rate*0.0003490659f);
    proposed[0]=FastCos(angle)**(float *)(state + 0x240)*10.0f;
    proposed[1]=FastSin(angle)**(float *)(state + 0x240)*10.0f;
    proposed[2]=0.0f;
    FastVecAdd(proposed,proposed,moby->position);
    height=*(float *)(state + 0x27c);
    if(moby->state==8) height = height > g_hero.motion.pos[2] ? height : g_hero.motion.pos[2];
    proposed[2]=coll_get_ground_height_with_limit(proposed,*(float *)(state + 0x1d8)+2.0f,*(float *)(state + 0x1d8)-3.0f,height,*(float *)(state + 0x288));
    if(vec_distance_xy(moby->position,(&g_hero.motion))<5.0f && g_hero.motion.pos[2]<proposed[2]) proposed[2]=g_hero.motion.pos[2];
    proposed[2]+=altitude;
    pitch=fast_arc_tan(vec_distance_xy(moby->position,proposed),proposed[2]-moby->position[2]);
    vec_build_spherical_offset((float *)(state+0x1f0),*(float *)(state + 0x240),moby->rot[2],pitch);
    if(moby->state!=8) *(float *)(state + 0x1f8)*=0.4f;
    else if((unsigned int)(moby->behavior-1)<2) {
        *(int *)(state + 0x1f0)=0;
        *(int *)(state + 0x1f4)=0;
    }
    flags|=moby_move_and_collide(moby,state+0x1f0,0,0.0f,0.3f,0.0f);
    moby->rot[1]=math_turn_angle_toward_target((float *)(state+0x248),moby->rot[1],-pitch,
        0.0025132746f,0.0012566373f,0.0012566373f);
    if(*(int *)(state + 0x238)>0 && coll_test_point_against_shapes((char *)moby->position,*(int *)(state + 0x210),*(int *)(state + 0x218),*(int *)(state + 0x21c),-1)==0) flags|=7;
    if(flags&7) MobySpringTurn((struct family_27f9_object *)moby,angle,(float *)(state+0x244),
        turn*2.0943955e-05f,turn2*6.981318e-06f,rate*0.0010471977f);
    return flags;
}
