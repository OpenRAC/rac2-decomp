#include "common.h"
#include "pal_units.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/math.h"
#include "game/collision.h"
/* moby_steer_toward_target_l01_pal, the PAL copy of moby_steer_toward_target_l01: the same C, where lit 0.00087266474f becomes 0.0012566373f; lit 0.00087266474f becomes 0.0012566373f. */
#include "pvars/mutant_firefly.h"
#include "structs/moby.h"
#include "structs/hero.h"

struct family_27f9_object;
extern float MobySpringTurn(struct family_27f9_object *,float,float *,float,float,float);
/* Scalar view of g_hero.motion.pos[2] (its z): retail addresses it on its own. */
static __inline__ float ScaleAcceleration(float acceleration, float distance)
{
    return acceleration * distance;
}

/* Steers a flying moby towards a target point. It speeds up and slows down with distance, turns smoothly, follows the ground height and returns flags when it arrives or hits something (PAL version). */
int moby_steer_toward_target_l01_pal(Moby *moby,float turn,float turn2,float rate,float acceleration,float brake,float maxspeed,float altitude,float deadzone)
{
    MutantFireflyVars *state=moby->pvars;
    float to_target[4] __attribute__((aligned(16)));
    float next_position[4] __attribute__((aligned(16)));
    float target_heading, distance, speed_gain, max_speed_gain, speed_limit, pitch, height;
    int flags=0;
    target_heading=fast_arc_tan(state->goal[0]-moby->position[0],state->goal[1]-moby->position[1]);
    FastVecSub(to_target,state->goal,moby->position);
    distance=vec_length_xy(to_target)-deadzone;
    if(distance<0.0f) distance=0.0f;
    max_speed_gain=ScaleAcceleration(acceleration,PAL_ACCEL(PER_SEC_SQ(1)));
    speed_gain=ScaleAcceleration(acceleration,distance*PAL_ACCEL(PER_SEC_SQ(1)));
    if(max_speed_gain<speed_gain) speed_gain=max_speed_gain;
    state->radius+=speed_gain;
    if(distance<state->radius*10.0f)
        state->radius-=brake*state->radius;
    if(distance<deadzone) flags=8;
    speed_limit=maxspeed*state->fall_speed*PAL_SPEED(PER_SEC(1));
    if(speed_limit<state->radius) state->radius=speed_limit;
    else if(state->radius<-speed_limit) state->radius=-speed_limit;
    MobySpringTurn((struct family_27f9_object *)moby,target_heading,(float *)&state->turn_speed,
        turn*PAL_ACCEL(DEG_PER_SEC_SQ(1)),turn2*PAL_ACCEL(DEG_PER_SEC_SQ(1)),rate*PAL_SPEED(DEG_PER_SEC(1)));
    next_position[0]=FastCos(target_heading)*state->radius*10.0f;
    next_position[1]=FastSin(target_heading)*state->radius*10.0f;
    next_position[2]=0.0f;
    FastVecAdd(next_position,next_position,moby->position);
    height=state->min_height;
    if(moby->state==FIREFLY_ATTACKS) height = height > g_hero.motion.pos[2] ? height : g_hero.motion.pos[2];
    next_position[2]=coll_get_ground_height_with_limit(next_position,state->ground_point[2]+2.0f,state->ground_point[2]-3.0f,height,state->ground_offset);
    if(vec_distance_xy(moby->position,g_hero.motion.pos)<5.0f && g_hero.motion.pos[2]<next_position[2]) next_position[2]=g_hero.motion.pos[2];
    next_position[2]+=altitude;
    pitch=fast_arc_tan(vec_distance_xy(moby->position,next_position),next_position[2]-moby->position[2]);
    vec_build_spherical_offset((float *)&state->movement,state->radius,moby->rot[2],pitch);
    if(moby->state!=FIREFLY_ATTACKS) state->height_speed*=0.4f;
    else if((unsigned int)(moby->behavior-1)<2) {
        state->movement=0;
        state->unk_1F4=0;
    }
    flags|=moby_move_and_collide(moby,&state->movement,0,0.0f,0.3f,0.0f);
    moby->rot[1]=math_turn_angle_toward_target((float *)(&state->pitch_velocity),moby->rot[1],-pitch,
        PAL_ACCEL(DEG_PER_SEC(6)),PAL_ACCEL(DEG_PER_SEC(3)),PAL_ACCEL(DEG_PER_SEC(3)));
    if(state->alert_time>0 && coll_test_point_against_shapes(moby->position,state->shape_index,state->shape_b,state->shape_c,-1)==0) flags|=7;
    if(flags&7) MobySpringTurn((struct family_27f9_object *)moby,target_heading,(float *)&state->turn_speed,
        turn*2.0943955e-05f,turn2*PAL_ACCEL(DEG_PER_SEC_SQ(1)),rate*PAL_SPEED(DEG_PER_SEC(3)));
    return flags;
}
