#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct UpdateBeamEndpointAndParticlesVars {
    /* 0x00 */ u8 pad_00[0x40];
    /* 0x40 */ f32 unk_40[4];
    /* 0x50 */ void *unk_50;
    /* 0x54 */ u8 pad_54[0x4];
    /* 0x58 */ s32 timer;
    /* 0x5C */ u8 pad_5C[0x4];
    /* 0x60 */ f32 unk_60;
    /* 0x64 */ f32 unk_64;
} UpdateBeamEndpointAndParticlesVars;

typedef int Quad __attribute__((mode(TI)));
typedef union { Quad q; float f[4]; } Vector;
typedef struct { Vector direction; u8 *source; u32 mask; u8 kind,enabled; u16 type; float strength; int mode; } ImpactInfo;
typedef struct { Vector previous,normal,start; ImpactInfo impact; } BeamQuery;
typedef struct { u8 reserved[0x18]; u8 *other; u32 reserved1c; Vector position; } HitView;
extern HitView g_collision_l02_result __attribute__((nosda));
extern float g_impact_size_min __attribute__((sda)),g_impact_size_max __attribute__((sda));
extern float g_ground_effect_gravity __attribute__((sda));
extern u32 g_ground_effect_color_a __attribute__((sda)),g_ground_effect_color_b __attribute__((sda));
extern void gravity_get_up_direction(void *,void *,int);
extern void FastVecAdd(void *,void *,void *);
extern void vec_scale_to_length(void *,void *,float);
extern int CollLine(void *,void *,int,void *,int);
extern int PlayMobySound(int,int,void *);
extern void part_spawn_impact_particles(void *,int,int);
extern void SpawnSparkRingBurst(u8 *,void *);
extern void part_init_effect_record(char *,int,int,float);
extern int coll_process_hit(void *,int,void *,void *,float);
extern int fast_dec_word_timer(int *);
extern float math_random_float_range(float,float);
extern int math_random_int_below(int);
extern float IntToFloat(int);
extern int func_001163B0(void);
extern u8 *part_spawn_ground_effect(void *,int,u32,float,float,int,int,void *,int,float);
extern void DeleteMoby(void *);
extern void moby_update_spinning_frame_orientation(u8 *);

/* Move and test the beam endpoint, then emit its fading or impact particles.
 * The interleaved particle arguments preserve the EE integer/FP register banks. */
void UpdateBeamEndpointAndParticles(Moby *object)
{
    BeamQuery query;
    ImpactInfo impact;
    UpdateBeamEndpointAndParticlesVars *state=object->pvars;

    qcopy(&query.previous,object->position);
    gravity_get_up_direction(object->position,&query.normal,1);
    qcopy(&query.start,object->position);
    if(object->state==0) {
        FastVecAdd(object->position,object->position,state->unk_40);
        query.impact.source=object;
        query.impact.mask=0x10000;
        query.impact.strength=state->unk_64;
        query.impact.mode=1;
        qcopy(&query.impact.direction,state->unk_40);
        vec_scale_to_length(&query.impact.direction,&query.impact.direction,1.0f);
        query.impact.direction.f[3]=5627.9248046875f;
        query.impact.kind=1;
        query.impact.enabled=1;
        query.impact.type=(u16)object->oclass;
        if(CollLine(&query.start,object->position,0,object,0) && g_collision_l02_result.other!=state->unk_50) {
            PlayMobySound(0,0,object);
            if(!g_collision_l02_result.other) part_spawn_impact_particles(&g_collision_l02_result.position,5,0);
            else if(*(int *)(g_collision_l02_result.other+0x98)) part_spawn_impact_particles(&g_collision_l02_result.position,10,1);
            SpawnSparkRingBurst(object,&g_collision_l02_result.position);
            part_init_effect_record((char *)&impact,(int)object,0x810001,state->unk_64);
            impact.kind=2;impact.enabled=1;
            impact.type=*(u16 *)(((u8 *)state->unk_50)+0xAA);
            coll_process_hit(&g_collision_l02_result.position,16,object,&impact,0.8f);
            DeleteMoby(object);
            return;
        }
    }
    if(fast_dec_word_timer((int *)&state->timer)) {
        u8 *position=object->position;
        float size;
        int sign,left;
        size=math_random_float_range(g_impact_size_min,g_impact_size_max);
        sign=math_random_int_below(2);if(sign==0)sign--;
        left=4;
        do {
            query.impact.direction.f[2]=math_random_float_range(-1.0f,1.0f);
            query.impact.direction.f[1]=math_random_float_range(-1.0f,1.0f);
            query.impact.direction.f[0]=math_random_float_range(-1.0f,1.0f);
            vec_scale_to_length(&query.impact.direction,&query.impact.direction,0.025f);
            query.impact.direction.f[2]=math_random_float_range(0,0.1f);
            part_spawn_ground_effect(position,60,g_ground_effect_color_a,size*0.35f,size,0,sign,&query.impact.direction,0,g_ground_effect_gravity);
            part_spawn_ground_effect(position,60,g_ground_effect_color_b,size*0.245f,size*0.7f,1,sign,&query.impact.direction,0,g_ground_effect_gravity);
            sign=-sign;
        } while(--left>=0);
        DeleteMoby(object);
        return;
    }
    if(state->timer<16) {
        state->unk_60=IntToFloat(state->timer)/IntToFloat(15);
        if(func_001163B0()%3==0) {
            int sign;
            float size;
            sign=math_random_int_below(2);if(sign==0)sign--;
            size=math_random_float_range(g_impact_size_min,g_impact_size_max);
            query.impact.direction.f[2]=math_random_float_range(-1.0f,1.0f);
            query.impact.direction.f[1]=math_random_float_range(-1.0f,1.0f);
            query.impact.direction.f[0]=math_random_float_range(-1.0f,1.0f);
            vec_scale_to_length(&query.impact.direction,&query.impact.direction,0.025f);
            part_spawn_ground_effect(object->position,60,g_ground_effect_color_a,size*0.05f,size,0,sign,&query.impact.direction,0,g_ground_effect_gravity);
            part_spawn_ground_effect(object->position,60,g_ground_effect_color_b,size*0.0035f,size*0.035f,1,sign,&query.impact.direction,0,g_ground_effect_gravity);
        }
    }
    if(object->position[0]<2.0f || object->position[0]>1021.0f ||
       object->position[1]<2.0f || object->position[1]>1021.0f ||
       object->position[2]<2.0f || object->position[2]>1021.0f) DeleteMoby(object);
    else moby_update_spinning_frame_orientation(object);
}
