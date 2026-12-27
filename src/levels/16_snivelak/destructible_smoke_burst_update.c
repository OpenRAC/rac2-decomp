#include "common.h"
#include "structs/impact.h"
#include "units.h"
#include "pvars/destructible_smoke_burst.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/particles.h"

extern char *part_spawn_object_following_effect(void *, void *, unsigned int, float, int, int, float, int, int, int);
extern Impact *moby_get_hit(void *,unsigned int,int);
extern void moby_set_state(unsigned char *,int,int);
/* Mixed arguments preserve the EE ABI order within each register bank. */
extern void part_l00_spawn_spark_burst(void *,void *,float,void *,float,int,int,float,float,float);
extern void SpawnExplosionEffects(void *, void *, void *, float, float, int, int, int, float, float, float, float, int, float, int, int, int, int, int);
extern char *moby_l00_spawn_child(char *,int,int);
extern char g_destructible_smoke_params_c[] SDATA(D_L16_001B1BF0);
extern char g_destructible_smoke_params_b[] SDATA(D_L16_001B1BE8);
extern char g_destructible_smoke_params_a[] SDATA(D_L16_001B1BE0);
extern int g_destructible_smoke_group_bit __attribute__((sda));
/* Runs a destructible object: it smokes, then bursts into sparks and fire when destroyed, then keeps puffing for a while. */
void destructible_smoke_burst_update(Moby *object)
{
    VecQuad position[1],velocity[1],zero[1];
    DestructibleSmokeBurstVars *state=object->pvars;
    *(VecQuad *)position=0;
    *(VecQuad *)velocity=0;
    ((float *)position)[0]=13.0f;
    ((float *)position)[2]=15.0f;
    ((float *)velocity)[0]=PER_SEC(10);
    ((float *)velocity)[2]=PER_SEC(7);
    switch(object->state) {
    case 0:
        moby_set_state((unsigned char *)object,1,-1);
        break;
    case 1:
        FastVecScale(position,position,object->scale);
        state->child=(int)part_spawn_object_following_effect(position, object, 0x28202080, object->scale*3780000.0f, -1, 1, 0.75f, 2, 0, 0x60);
        if(moby_get_hit(object,0x4010000,0)!=0 && state->unk_00==0) moby_set_state((unsigned char *)object,2,-1);
        object->hit_slot=MOBY_NO_HIT;
        break;
    case 2:
        part_explode_object_into_pieces(object,g_destructible_smoke_params_c,g_destructible_smoke_params_b,g_destructible_smoke_params_a,0xffff,0,g_destructible_smoke_group_bit,0,0xffff,0xff,0);
        part_l00_spawn_spark_burst(object,position,0.2f,velocity,PER_SEC(7),40,1,1.0f,5.0f,1.0f);
        *(VecQuad *)zero=0;
        vec_local_offset_to_world(object,position,13.0f,0.0f,14.0f);
        SpawnExplosionEffects(object, zero, position, 0.0f, 0.0f, 10, 3, 5, 0.0f, 1.0f, 9.0f, 0.75f, -1, 0.0f, 0, 0, -1, 0, 0x810001);
        if(state->child!=0) part_kill((void *)state->child);
        moby_l00_spawn_child(object,0x10f2,0);
        object->collision=0;
        object->in_view=0;
        object->flags|=MOBY_HIDDEN;
        state->burst_delay=100;
        moby_set_state((unsigned char *)object,3,-1);
        break;
    case 3:
        if(state->burst_delay>80) {
            FastVecScale(velocity,velocity,0.5f);
            part_l00_spawn_spark_burst(object,position,0.0f,velocity,PER_SEC(3),4,1,1.0f,5.0f,1.0f);
        }
        if(fast_dec_word_timer((int *)&state->burst_delay)!=0) {
            FastVecScale(velocity,velocity,PER_SEC(20));
            ((float *)velocity)[2]*=PER_SEC(20);
            part_l00_spawn_spark_burst(object,position,0.0f,velocity,PER_SEC(3),math_random_int_range(3,6),1,0.5f,15.0f,1.0f);
            part_l00_spawn_spark_burst(object,position,0.0f,velocity,PER_SEC(3),math_random_int_range(3,6),0,0.5f,15.0f,1.0f);
            state->burst_delay=math_random_int_range(30,80);
        }
        break;
    }
}
