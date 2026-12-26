/* func_PAL_L11_0045ED20, the PAL copy of func_L11_004590F0: the same C, where particle lifetime 60 becomes 50,
 * the fade length 16 and 15 becomes 13 and 12, and the particles' last argument is scaled by 1.44. */
#include "common.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "structs/hit_info.h"

/* The private data of the object, as far as this file uses it. */
typedef struct JobaBeamShotVars {
    /* 0x00 */ u8 pad_00[0x40];
    /* 0x40 */ f32 unk_40[4];
    /* 0x50 */ void *unk_50;
    /* 0x54 */ u8 pad_54[0x4];
    /* 0x58 */ s32 timer;
    /* 0x5C */ u8 pad_5C[0x4];
    /* 0x60 */ f32 unk_60;
    /* 0x64 */ f32 unk_64;
} JobaBeamShotVars;

typedef struct { Vec4 previous,normal,start; HitInfo impact; } BeamQuery;
typedef struct { u8 reserved[0x18]; u8 *other; u32 reserved1c; Vec4 position; } HitView;
extern HitView g_collision_l11_result __attribute__((nosda));
extern float g_effect_size_min __attribute__((sda)),g_effect_size_max __attribute__((sda));
extern float g_ground_effect_param __attribute__((sda));
extern u32 g_ground_effect_kind_a __attribute__((sda)),g_ground_effect_kind_b __attribute__((sda));
extern void gravity_get_up_direction(void *,void *,int);
extern void FastVecAdd(void *,void *,void *);
extern void vec_scale_to_length(void *,void *,float);
extern int CollLine(void *,void *,int,void *,int);
extern void part_spray_smoke_and_sparks_pal(void *,int,int);
extern void part_init_effect_record(char *,int,int,float);
extern int coll_process_hit(void *,int,void *,void *,float);
extern int fast_dec_word_timer(int *);
extern float math_random_float_range(float,float);
extern int math_random_int_below(int);
extern float IntToFloat(int);
extern int func_001163B0(void);
extern u8 *part_spawn_ground_effect(void *,int,u32,float,float,int,int,void *,int,float);
extern void DeleteMoby(void *);
extern void joba_effect_prepare_offsets_pal(u8 *);

/* Move and test the beam endpoint, then emit its fading or impact particles.
 * The interleaved particle arguments preserve the EE integer/FP register banks. */
void beam_shot_update_pal(Moby *moby)
{
    BeamQuery query;
    HitInfo impact;
    JobaBeamShotVars *vars=moby->pvars;

    qcopy(&query.previous,moby->position);
    gravity_get_up_direction(moby->position,&query.normal,1);
    qcopy(&query.start,moby->position);
    if(moby->state==0) {
        FastVecAdd(moby->position,moby->position,vars->unk_40);
        query.impact.source=moby;
        query.impact.flags=0x10001;
        query.impact.damage=vars->unk_64;
        query.impact.has_push=1;
        qcopy(&query.impact.push,vars->unk_40);
        vec_scale_to_length(&query.impact.push,&query.impact.push,1.0f);
        query.impact.push.f[3]=HIT_PUSH_MARK;
        query.impact.kind=1;
        query.impact.strength=1;
        query.impact.source_class=(u16)moby->oclass;
        if(CollLine(&query.start,moby->position,0,moby,0)) {
            int same=0;
            if(g_collision_l11_result.other && vars->unk_50)
                if(*(s16 *)(g_collision_l11_result.other+0xAA)==*(s16 *)(((u8 *)vars->unk_50)+0xAA)) same=1;
            if(!same) {
            if(!g_collision_l11_result.other) part_spray_smoke_and_sparks_pal(&g_collision_l11_result.position,1,0);
            else if(*(int *)(g_collision_l11_result.other+0x98)) part_spray_smoke_and_sparks_pal(&g_collision_l11_result.position,1,1);
            part_init_effect_record((char *)&impact,(int)moby,0x810001,vars->unk_64);
            impact.kind=2;impact.strength=1;
            impact.source_class=*(u16 *)(((u8 *)vars->unk_50)+0xAA);
            coll_process_hit(&g_collision_l11_result.position,16,moby,&impact,0.2f);
            DeleteMoby(moby);
            return;
            }
        }
    }
    if(fast_dec_word_timer((int *)&vars->timer)) {
        u8 *position=moby->position;
        float size;
        int sign,left;
        float value,inner_scale,rate_scale;
        size=math_random_float_range(g_effect_size_min,g_effect_size_max);
        sign=math_random_int_below(2);if(sign==0)sign--;
        left=4;
        do {
            query.impact.push.f[2]=math_random_float_range(-1.0f,1.0f);
            query.impact.push.f[1]=math_random_float_range(-1.0f,1.0f);
            query.impact.push.f[0]=math_random_float_range(-1.0f,1.0f);
            vec_scale_to_length(&query.impact.push,&query.impact.push,0.025f);
            rate_scale=1.44f;
            inner_scale=0.35f;
            value=math_random_float_range(0,0.1f);
            query.impact.push.f[2]=value;
            part_spawn_ground_effect(position,50,g_ground_effect_kind_a,size*inner_scale,size,0,sign,&query.impact.push,0,g_ground_effect_param*rate_scale);
            value=0.7f;
            part_spawn_ground_effect(position,50,g_ground_effect_kind_b,size*0.245f,size*value,1,sign,&query.impact.push,0,g_ground_effect_param*rate_scale);
            sign=-sign;
        } while(--left>=0);
        DeleteMoby(moby);
        return;
    }
    if(vars->timer<13) {
        vars->unk_60=IntToFloat(vars->timer)/IntToFloat(12);
        if(func_001163B0()%3==0) {
            int sign;
            float size;
            sign=math_random_int_below(2);if(sign==0)sign--;
            size=math_random_float_range(g_effect_size_min,g_effect_size_max);
            query.impact.push.f[2]=math_random_float_range(-1.0f,1.0f);
            query.impact.push.f[1]=math_random_float_range(-1.0f,1.0f);
            query.impact.push.f[0]=math_random_float_range(-1.0f,1.0f);
            vec_scale_to_length(&query.impact.push,&query.impact.push,0.025f);
            part_spawn_ground_effect(moby->position,50,g_ground_effect_kind_a,size*0.05f,size,0,sign,&query.impact.push,0,g_ground_effect_param*1.44f);
            part_spawn_ground_effect(moby->position,50,g_ground_effect_kind_b,size*0.0035f,size*0.035f,1,sign,&query.impact.push,0,g_ground_effect_param*1.44f);
        }
    }
    if(moby->position[0]<2.0f || moby->position[0]>1021.0f ||
       moby->position[1]<2.0f || moby->position[1]>1021.0f ||
       moby->position[2]<2.0f || moby->position[2]>1021.0f) DeleteMoby(moby);
    else joba_effect_prepare_offsets_pal(moby);
}
