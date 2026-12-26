#include "common.h"
#include "structs/moby.h"
typedef int Vector128 __attribute__((mode(TI)));
extern void moby_mix_on_inner_data(char *,char *,char *,float);
extern void FastVecAdd(void *,void *,void *);
extern float FastAddRotations(float,float);
extern int coll_test_point(void *,int,void *,float);
extern float FastVecDot(void *,void *);
extern void vec_scale_to_length(void *,void *,float);
extern float FastVecLength(void *);
extern void FastVecScale(void *,void *,float);
extern int fast_dec_word_timer(int *);
extern void DeleteMoby(void *);
extern Vector128 g_debris_hit_state[2];
/* Moves a bouncing object (moby class 2688) by its velocity, bounces it off walls and fades it out when it stops or gets old. */
void bouncing_l16_debris_update(Moby *object)
{
    Vector128 correction[1];
    char *state=object->pvars;
    float speed;
    moby_mix_on_inner_data(object,state,state,*(float *)(state+0x20));
    FastVecAdd(object->position,object->position,state);
    object->rot[0]=FastAddRotations(object->rot[0],*(float *)(state+0x10));
    object->rot[1]=FastAddRotations(object->rot[1],*(float *)(state+0x14));
    object->rot[2]=FastAddRotations(object->rot[2],*(float *)(state+0x18));
    if (coll_test_point(object->position,0,object,1.5f)!=0) {
        *(Vector128 *)object->position=g_debris_hit_state[0];
        if (FastVecDot(state,&g_debris_hit_state[1])<0.0f) {
            vec_scale_to_length(&g_debris_hit_state[1],&g_debris_hit_state[1],1.0f);
            speed=FastVecLength(state);
            FastVecScale(correction,&g_debris_hit_state[1],-FastVecDot(state,&g_debris_hit_state[1])*1.25f);
            FastVecAdd(state,state,correction);
            vec_scale_to_length(state,state,speed*0.5f);
        }
        *(int *)(state+0x24)=0;
        if (object->alpha>0x60) object->alpha=0x60;
    }
    if (fast_dec_word_timer((int *)(state+0x24))!=0) {
        if (object->alpha<5) DeleteMoby(object);
        else object->alpha=object->alpha-4;
    }
}
