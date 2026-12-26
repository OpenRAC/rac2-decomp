#include "include_asm.h"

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

extern void func_002E6EF8(void (*f)(char *), char *arg);
extern char *blue_explosion_spawn_pal(void *pos, int a, int b, int c, int d, int e, int f, int g, int h,
                              int k, float scale);
extern float math_random_float_range(float lo, float hi);
extern float math_random_angle(void);
extern float math_random_signed_float_range(float a, float b);
extern int math_random_int_range(int lo, int hi);
extern void vec_build_spherical_offset(void *out, float x, float y, float z);
extern void FastVecSub(void *out, void *a, void *b);
extern void FastVecAdd(void *out, void *a, void *b);
extern void vec_scale_to_length(void *out, void *a, float scale);
extern void *part_spawn_spinning_particle_pal(void *pos, void *velocity, float speed, float size,
                              unsigned int colour, unsigned int colour2, int life, int a, int b,
                              int c, int d);
extern char g_camera_l00_position[];

/* one func_PAL_L00_0041D8A8 effect at pos, then two func_PAL_L00_00340CA0 particles with random
   velocities; before each, pos moves 0.3 of the way towards D_L00_001B8DC0 (FastVecSub,
   scale, FastVecAdd) */
void sheep_shot_spawn_hit_sparks_pal(float *pos, int unused, int mode)
{
    float velocity[4], offset[4], point[4];
    float pitch, heading, speed;
    int i;

    blue_explosion_spawn_pal(pos, 0, 15, 10, 0, 20, 0, 0, 1, 0, 0.1f);
    for (i = 0; i < 2; i++) {
        pitch = math_random_float_range(-0.9599312f, -1.3962636f);
        heading = math_random_angle();
        speed = math_random_float_range(0.0f, 0.5f);
        vec_build_spherical_offset(velocity, speed * 0.020000001f, heading, pitch);
        FastVecSub(offset, g_camera_l00_position, pos);
        vec_scale_to_length(offset, offset, 0.3f);
        FastVecAdd(pos, pos, offset);
        speed = math_random_float_range(25000.0f, 50000.0f);
        point[0] = pos[0] + math_random_signed_float_range(0.0f, 0.02f);
        point[1] = pos[1] + math_random_signed_float_range(0.0f, 0.02f);
        point[2] = pos[2] + math_random_signed_float_range(0.0f, 0.02f);
        if (mode)
            part_spawn_spinning_particle_pal(point, velocity, speed, 0.1f, 0x78ffffff, 0x101e1e1e,
                              math_random_int_range(8, 17), 1, 1, -1, 1);
        else
            part_spawn_spinning_particle_pal(point, velocity, speed, 0.1f, 0x78ffffff, 0x101e1e1e,
                              math_random_int_range(21, 50), 1, 1, -1, 1);
    }
}


extern void FastVecAdd(void *,void *,void *),vec_transform_or_copy(char *,char *);
extern void part_steer_effect_direction(int,int *,int),table_clear_entry_flag(int),DeleteMoby(char *);
extern void ref_L00_004045E8_00(void (*)(char *),char *);
extern void shop_trigger_current_state_effect(void *,void *),vec_add_object_direction_scaled(void *,void *,float);
extern void shot_handle_impact(void *,void *),part_spawn_spark_trail_between_points_pal(void *,void *,void *),shot_draw_glow_sparks(char *);
extern char *explosion_spawn_pal(void *,float,int,int,int,int,int,int,int,int,int);
extern int coll_process_hit(void *,int,void *,int,float);
extern char *g_area_hit_targets[];
extern char g_item_slot_to_record[],g_weapon_l00_table[],g_light_table[];
extern void FastVecSub(void *,void *,void *),vec_scale_to_length(void *,void *,float);
extern void make_hit_descriptor(void *,void *,float,int,void *),QueueMobyImpact(void *,void *);
extern void gfx_free_point_light(int);
extern int StartAttachedEffect_pal(void *,int,int);
extern int part_l00_alloc_effect_slot_2(void *,float,float,float,float,float);

/* Moves a projectile, applies its explosion hit to nearby objects, and updates
 * its persistent trail record while active. */
void UpdateExplodingTrailProjectile_pal(Moby *moby)
{
    float old[4],delta[4];
    char hit[48] __attribute__((aligned(16)));
    UpdateExplodingTrailProjectileVars *ctx=moby->pvars;
    int hit_count, count, boosted;
    char **objects;
    Moby *target;
    char *light,*weapon;
    float force;
    switch (moby->state) {
    case 0:
        ctx->unk_18=-1;
        moby->state=1;
        ctx->unk_1C=math_random_angle();
        break;
    case 1:
        qcopy(old,moby->position);
        FastVecAdd(moby->position,(int *)ctx,moby->position);
        vec_transform_or_copy(moby->position,moby->position);
        shop_trigger_current_state_effect(ctx,ctx);
        part_steer_effect_direction(ctx->unk_30,(int *)ctx,0);
        vec_add_object_direction_scaled(moby->position,ctx,0.0012f);
        shot_handle_impact(moby,old);
        if (moby->position[0]<2.0f || moby->position[0]>1021.0f ||
            moby->position[1]<2.0f || moby->position[1]>1021.0f ||
            moby->position[2]<2.0f || moby->position[2]>1021.0f) {
            table_clear_entry_flag(ctx->unk_30);
            DeleteMoby(moby);
            return;
        }
        break;
    case 2:
        explosion_spawn_pal(moby->position,0.5f,1,50,40,40,40,90,1,1,1);
        hit_count=coll_process_hit(moby->position,0,moby,0,3.0f);
        if(hit_count>0) {
            objects=g_area_hit_targets;
            count=hit_count;
            do {
                target=*objects;
                if (target->pclass->type==MOBY_TYPE_CREATURE || (target->flags&MOBY_TAKES_HITS)) {
                    FastVecSub(delta,target->position,moby->position);
                    vec_scale_to_length(delta,delta,1.0f);
                    vec_scale_to_length(hit,hit,1.0f);
                    force=10.0f;
                    weapon=g_weapon_l00_table+224*(unsigned char)g_item_slot_to_record[ITEM_SPIDERBOT_GLOVE];
                    boosted=*(int *)weapon && (unsigned char)weapon[4]==3;
                    if(boosted) force=20.0f;
                    make_hit_descriptor(hit,moby,force,0x810000,delta);
                    *(VecQuad *)(hit)=*(VecQuad *)(delta);
                    *(float *)(hit+12)=HIT_PUSH_MARK;
                    hit[25]=3; *(int *)(hit+32)=1; hit[24]=5;
                    *(unsigned short *)(hit+26)=(u16)target->oclass;
                    QueueMobyImpact(target,hit);
                    StartAttachedEffect_pal(target,78,*(int *)(((char *)ctx->unk_34)+184));
                }
                objects++;
            } while(--count);
        }
        if (ctx->unk_18!=-1) gfx_free_point_light(ctx->unk_18);
        ctx->unk_18=-1;
        /* Fall through to the shared teardown. */
    case 3:
        table_clear_entry_flag(ctx->unk_30);
        DeleteMoby(moby);
        return;
    }
    ref_L00_004045E8_00(shot_draw_glow_sparks,moby);
    *(VecQuad *)(delta)=*(VecQuad *)moby->position;
    part_spawn_spark_trail_between_points_pal(moby,delta,old);
    FastVecAdd((char *)delta,moby->position,ctx->unk_20);
    FastVecAdd(hit,(char *)old,ctx->unk_20);
    part_spawn_spark_trail_between_points_pal(moby,delta,hit);
    if (ctx->unk_18==-1)
        ctx->unk_18=part_l00_alloc_effect_slot_2(moby->position,5.0f,0.0f,1.0f,0.8f,0.25f);
    else {
        light=g_light_table+32*ctx->unk_18;
        qcopy(light+16,moby->position);
        *(float *)(light+24)+=1.0f;
        *(float *)(light+28)=5.0f;
        *(float *)light=1.0f; *(float *)(light+4)=0.8f;
        *(float *)(light+8)=0.25f; *(int *)(light+12)=0;
    }
}

