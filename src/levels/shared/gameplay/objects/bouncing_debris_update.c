#include "common.h"
#include "structs/collision.h"
#include "pvars/bouncing_debris2.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/collision.h"
#include "game/math.h"

extern CollisionHit g_collision_hit_l16;
/* Moves a bouncing object (moby class 2688) by its velocity, bounces it off walls and fades it out when it stops or gets old. */
void bouncing_l16_debris_update(Moby *object)
{
    VecQuad correction[1];
    BouncingDebris2Vars *state=object->pvars;
    float speed;
    moby_mix_on_inner_data(object,state,state,state->bounce);
    FastVecAdd(object->position,object->position,state);
    object->rot[0]=FastAddRotations(object->rot[0],state->pitch_speed);
    object->rot[1]=FastAddRotations(object->rot[1],state->roll_speed);
    object->rot[2]=FastAddRotations(object->rot[2],*(f32 *)&state->timer_18);
    if (coll_test_point(object->position,0,object,1.5f)!=0) {
        vec_copy(object->position, ((u8 *)&g_collision_hit_l16 + 0x30));
        if (FastVecDot(state,&g_collision_hit_l16.normal.q)<0.0f) {
            vec_scale_to_length(&g_collision_hit_l16.normal.q,&g_collision_hit_l16.normal.q,1.0f);
            speed=FastVecLength(state);
            FastVecScale(correction,&g_collision_hit_l16.normal.q,-FastVecDot(state,&g_collision_hit_l16.normal.q)*1.25f);
            FastVecAdd(state,state,correction);
            vec_scale_to_length(state,state,speed*0.5f);
        }
        state->timer_24=0;
        if (object->alpha>0x60) object->alpha=0x60;
    }
    if (fast_dec_word_timer((int *)&state->timer_24)!=0) {
        if (object->alpha<5) DeleteMoby(object);
        else object->alpha=object->alpha-4;
    }
}
