#include "include_asm.h"

#include "common.h"
#include "structs/hero.h"
#include "structs/moby.h"
typedef struct { char pad[0x10]; int collision; } GateClass;
typedef struct { int child[4]; int destroy_on_child; int close_volume; int block_volume; int group; } GateContext;
extern short *g_turn_state_table[];
extern Moby *g_moby_array_base;
extern char g_default_vector[] MACRO_ADDR;
extern int moby_count_group_not_in_state(int,int);
extern float vec_distance_xy(void *,void *);
extern int IsPointInCuboid(void *,int);
extern void anim_start_blended_pal(void *,int,int,int);
extern float FastCos(float);
extern float FastSin(float);
extern void FastVecAdd(void *,void *,void *);
extern int coll_test_point(void *,float,int,void *);
extern int PlayMobySound(int,int,void *);
extern void SpawnExplosionEffects_pal(void *,void *,void *,float,float,int,int,int,float,float,float,float,int,float,int,int,int,int,int);
extern void part_spawn_masked_debris_pal(void *,int,void *,float,float,float,float,int);
extern void DeleteMoby(void *);

/* Updates a gate: opens when the player is near, closes again, and breaks if a linked object is destroyed (PAL copy). */
void aranos_gate_update_pal(Moby *moby)
{
    GateContext *ctx=moby->pvars;
    int i;
    float temp[4] __attribute__((aligned(16)));
    float point_a[4] __attribute__((aligned(16)));
    float point_b[4] __attribute__((aligned(16)));
    float point_c[4] __attribute__((aligned(16)));
    float step_b[4] __attribute__((aligned(16)));
    float step_c[4] __attribute__((aligned(16)));
    if(moby->state==0) {
        if(g_turn_state_table[ctx->group] && moby_count_group_not_in_state(ctx->group,-1)>=2) {
            Moby *base=g_moby_array_base;
            short *ids=g_turn_state_table[ctx->group];
            do {
                Moby *other=base+(*ids&0x7fff);
                other->flags|=0x43;
                other->collision=0;
            } while(*ids++>=0);
        }
        if(vec_distance_xy(moby->position,g_hero.motion.pos)<6.0f &&
           !IsPointInCuboid(&g_hero.motion,ctx->close_volume) &&
           !IsPointInCuboid(&g_hero.motion,ctx->block_volume)) {
            moby->state=1; moby->glow_color=0x24c102;
            if(moby->next_seq!=1) anim_start_blended_pal(moby,1,0,0);
            moby->collision=0;
            if(g_turn_state_table[ctx->group] && moby_count_group_not_in_state(ctx->group,-1)>=2) {
                Moby *base=g_moby_array_base;
                short *ids=g_turn_state_table[ctx->group];
                do {
                    Moby *other=base+(*ids&0x7fff);
                    other->flags&=0xffbc;
                    other->collision=((GateClass *)other->pclass)->collision;
                } while(*ids++>=0);
            }
        } else if(IsPointInCuboid(&g_hero.motion,ctx->close_volume)) moby->state=5;
        for(i=0;i<4;i++) {
            if(ctx->child[i]!=-1) {
                Moby *other=g_moby_array_base+ctx->child[i];
                if(other->behavior || (s8)other->state<0) {
                    if(ctx->destroy_on_child) {
                        {
    moby->state=12;
    qcopy(temp,moby->position);temp[2]+=1.0f;
    PlayMobySound(2,0,moby);
    point_a[0]=FastCos(moby->rot[2]-1.5707964897155762f)*0.36f;
    point_a[1]=FastSin(moby->rot[2]-1.5707964897155762f)*0.36f;point_a[2]=0;
    SpawnExplosionEffects_pal(moby,g_default_vector,temp,0,0,10,3,16,4,2,9,1,-1,15,0,9,-1,0,0x810001);
    part_spawn_masked_debris_pal(moby,255,point_a,3,6,3,6,255);

    DeleteMoby(moby);return;
}
                    }
                    moby->state=1;
                    if(moby->next_seq!=1)anim_start_blended_pal(moby,1,0,0);
                    moby->collision=0;
                }
            }
        }
    }
    if(moby->state==1 && (moby->anim_flags&2)) {
        moby->state=3;moby->glow_color=0x224c1;
        if(moby->next_seq!=2)anim_start_blended_pal(moby,2,0,0);
    }
    if(moby->state==2) {
        temp[0]=FastCos(moby->rot[2]-1.5707964897155762f)*0.36f;
        temp[1]=FastSin(moby->rot[2]-1.5707964897155762f)*0.36f;temp[2]=0;
        FastVecAdd(moby->position,moby->position,temp);
        qcopy(point_a,moby->position);qcopy(point_b,moby->position);qcopy(point_c,moby->position);
        point_a[2]+=0.75f;point_b[2]+=0.75f;point_c[2]+=0.75f;
        temp[0]=FastCos(moby->rot[2])*0.8f;
        temp[1]=FastSin(moby->rot[2])*0.8f;temp[2]=0;
        temp[0]=FastCos(moby->rot[2]+3.1415929794311523f)*0.8f;
        temp[1]=FastSin(moby->rot[2]+3.1415929794311523f)*0.8f;temp[2]=0;
        FastVecAdd(point_b,point_b,step_b);FastVecAdd(point_c,point_c,step_c);
        if(coll_test_point(point_a,0.6f,0,moby) || coll_test_point(point_b,0.68f,0,moby) || coll_test_point(point_c,0.68f,0,moby)) {
            PlayMobySound(2,0,moby);
            SpawnExplosionEffects_pal(moby,g_default_vector,point_a,0,0,10,3,16,4,2,9,1,-1,15,0,9,-1,0,0x810001);
            {
    DeleteMoby(moby);return;
}
        }
    }
    goto closing;
    moby->state=12;
    qcopy(temp,moby->position);temp[2]+=1.0f;
    PlayMobySound(2,0,moby);
    point_a[0]=FastCos(moby->rot[2]-1.5707964897155762f)*0.36f;
    point_a[1]=FastSin(moby->rot[2]-1.5707964897155762f)*0.36f;point_a[2]=0;
    SpawnExplosionEffects_pal(moby,g_default_vector,temp,0,0,10,3,16,4,2,9,1,-1,15,0,9,-1,0,0x810001);
    part_spawn_masked_debris_pal(moby,255,point_a,3,6,3,6,255);
    DeleteMoby(moby);return;
closing:
    if(moby->state==3 && IsPointInCuboid(&g_hero.motion,ctx->close_volume)) {
        moby->state=4;
        if(moby->next_seq!=3)anim_start_blended_pal(moby,3,0,0);
    }
    if(moby->state==4 && (moby->anim_flags&2)) {
        moby->state=5;moby->collision=((GateClass *)moby->pclass)->collision;
        if(moby->next_seq!=0)anim_start_blended_pal(moby,0,0,0);
    }
}
