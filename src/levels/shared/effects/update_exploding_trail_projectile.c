#include "common.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "structs/hit_info.h"
#include "enums/item_id.h"

/* The private data of the object, as far as this file uses it. */
typedef struct UpdateExplodingTrailProjectileVars {
    /* 0x00 */ u8 pad_00[0x18];
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ f32 unk_20[4];
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ void *unk_34;
} UpdateExplodingTrailProjectileVars;


extern float math_random_angle(void);
extern void FastVecAdd(void *,void *,void *),vec_transform_or_copy(char *,char *);
extern void part_steer_effect_direction(int,int *,int),table_clear_entry_flag(int),DeleteMoby(char *);
/* The callback dispatcher differs in levels 08, 09, 19 and 30. */
extern void ref_L00_004045E8_00(void (*)(char *),char *);
extern void shop_trigger_current_state_effect(void *,void *),vec_add_object_direction_scaled(void *,void *,float);
extern void shot_handle_impact(void *,void *),part_spawn_spark_trail_between_points(void *,void *,void *),shot_draw_glow_sparks(char *);
extern char *explosion_spawn(void *,float,int,int,int,int,int,int,int,int,int);
extern int coll_process_hit(void *,int,void *,int,float);
extern char *g_area_hit_targets[];
extern char g_item_slot_to_record[],g_weapon_l00_table[],g_light_table[];
extern void FastVecSub(void *,void *,void *),vec_scale_to_length(void *,void *,float);
extern void make_hit_descriptor(void *,void *,float,int,void *),QueueMobyImpact(void *,void *);
extern void gfx_free_point_light(int);
extern int StartAttachedEffect(void *,int,int);
extern int part_l00_alloc_effect_slot_2(void *,float,float,float,float,float);

/* Moves a projectile, applies its explosion hit to nearby objects, and updates
 * its persistent trail record while active. */
/* Updates the shot with moby class 3755: it flies forward leaving a spark trail, and when it blows up it hurts enemies nearby. */
void UpdateExplodingTrailProjectile(Moby *arg)
{
    float old[4],delta[4];
    char hit[48] __attribute__((aligned(16)));
    UpdateExplodingTrailProjectileVars *ctx=arg->pvars;
    int n, count, boosted;
    char **objects;
    Moby *obj;
    char *entry,*power;
    float force;
    switch (arg->state) {
    case 0:
        ctx->unk_18=-1;
        arg->state=1;
        ctx->unk_1C=math_random_angle();
        break;
    case 1:
        qcopy(old,arg->position);
        FastVecAdd(arg->position,(int *)ctx,arg->position);
        vec_transform_or_copy(arg->position,arg->position);
        shop_trigger_current_state_effect(ctx,ctx);
        part_steer_effect_direction(ctx->unk_30,(int *)ctx,0);
        vec_add_object_direction_scaled(arg->position,ctx,0.00083333335f);
        shot_handle_impact(arg,old);
        if (arg->position[0]<2.0f || arg->position[0]>1021.0f ||
            arg->position[1]<2.0f || arg->position[1]>1021.0f ||
            arg->position[2]<2.0f || arg->position[2]>1021.0f) {
            table_clear_entry_flag(ctx->unk_30);
            DeleteMoby(arg);
            return;
        }
        break;
    case 2:
        explosion_spawn(arg->position,0.5f,1,50,40,40,40,90,1,1,1);
        n=coll_process_hit(arg->position,0,arg,0,3.0f);
        if(n>0) {
            objects=g_area_hit_targets;
            count=n;
            do {
                obj=*objects;
                if (obj->pclass->type==MOBY_TYPE_CREATURE || (obj->flags&MOBY_TAKES_HITS)) {
                    FastVecSub(delta,obj->position,arg->position);
                    vec_scale_to_length(delta,delta,1.0f);
                    vec_scale_to_length(hit,hit,1.0f);
                    force=10.0f;
                    power=g_weapon_l00_table+224*(unsigned char)g_item_slot_to_record[ITEM_SPIDERBOT_GLOVE];
                    boosted=*(int *)power && (unsigned char)power[4]==3;
                    if(boosted) force=20.0f;
                    make_hit_descriptor(hit,arg,force,0x810000,delta);
                    *(VecQuad *)(hit)=*(VecQuad *)(delta);
                    *(float *)(hit+12)=HIT_PUSH_MARK;
                    hit[25]=3; *(int *)(hit+32)=1; hit[24]=5;
                    *(unsigned short *)(hit+26)=(u16)obj->oclass;
                    QueueMobyImpact(obj,hit);
                    StartAttachedEffect(obj,78,*(int *)(((char *)ctx->unk_34)+184));
                }
                objects++;
            } while(--count);
        }
        if (ctx->unk_18!=-1) gfx_free_point_light(ctx->unk_18);
        ctx->unk_18=-1;
        /* Fall through to the shared teardown. */
    case 3:
        table_clear_entry_flag(ctx->unk_30);
        DeleteMoby(arg);
        return;
    }
    ref_L00_004045E8_00(shot_draw_glow_sparks,arg);
    *(VecQuad *)(delta)=*(VecQuad *)arg->position;
    part_spawn_spark_trail_between_points(arg,delta,old);
    FastVecAdd((char *)delta,arg->position,ctx->unk_20);
    FastVecAdd(hit,(char *)old,ctx->unk_20);
    part_spawn_spark_trail_between_points(arg,delta,hit);
    if (ctx->unk_18==-1)
        ctx->unk_18=part_l00_alloc_effect_slot_2(arg->position,5.0f,0.0f,1.0f,0.8f,0.25f);
    else {
        entry=g_light_table+32*ctx->unk_18;
        qcopy(entry+16,arg->position);
        *(float *)(entry+24)+=1.0f;
        *(float *)(entry+28)=5.0f;
        *(float *)entry=1.0f; *(float *)(entry+4)=0.8f;
        *(float *)(entry+8)=0.25f; *(int *)(entry+12)=0;
    }
}
