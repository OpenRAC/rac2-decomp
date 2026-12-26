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
extern void anim_start_blended(void *,int,int,int);
extern float FastCos(float);
extern float FastSin(float);
extern void FastVecAdd(void *,void *,void *);
extern int coll_test_point(void *,float,int,void *);
extern int PlayMobySound(int,int,void *);
extern void SpawnExplosionEffects(void *,void *,void *,float,float,int,int,int,float,float,float,float,int,float,int,int,int,int,int);
extern void part_spawn_masked_debris(void *,int,void *,float,float,float,float,int);
extern void DeleteMoby(void *);
/* Updates a gate: opens when the player is near, closes again, and breaks if a linked object is destroyed. */
void gate_l00_update(Moby *gate)
{
    GateContext *context=gate->pvars;
    int i;
    float work[4] __attribute__((aligned(16)));
    float probe_mid[4] __attribute__((aligned(16)));
    float probe_left[4] __attribute__((aligned(16)));
    float probe_right[4] __attribute__((aligned(16)));
    float left_offset[4] __attribute__((aligned(16)));
    float right_offset[4] __attribute__((aligned(16)));
    if(gate->state==0) {
        if(g_turn_state_table[context->group] && moby_count_group_not_in_state(context->group,-1)>=2) {
            Moby *moby_base=g_moby_array_base;
            short *group_entry=g_turn_state_table[context->group];
            do {
                Moby *member=moby_base+(*group_entry&0x7fff);
                member->flags|=0x43;
                member->collision=0;
            } while(*group_entry++>=0);
        }
        if(vec_distance_xy(gate->position,g_hero.motion.pos)<6.0f &&
           !IsPointInCuboid(&g_hero.motion,context->close_volume) &&
           !IsPointInCuboid(&g_hero.motion,context->block_volume)) {
            gate->state=1; gate->glow_color=0x24c102;
            if(gate->next_seq!=1) anim_start_blended(gate,1,0,0);
            gate->collision=0;
            if(g_turn_state_table[context->group] && moby_count_group_not_in_state(context->group,-1)>=2) {
                Moby *moby_base=g_moby_array_base;
                short *group_entry=g_turn_state_table[context->group];
                do {
                    Moby *member=moby_base+(*group_entry&0x7fff);
                    member->flags&=0xffbc;
                    member->collision=((GateClass *)member->pclass)->collision;
                } while(*group_entry++>=0);
            }
        } else if(IsPointInCuboid(&g_hero.motion,context->close_volume)) gate->state=5;
        for(i=0;i<4;i++) {
            if(context->child[i]!=-1) {
                Moby *member=g_moby_array_base+context->child[i];
                if(member->behavior || (s8)member->state<0) {
                    if(context->destroy_on_child) {
                        {
    gate->state=12;
    qcopy(work,gate->position);work[2]+=1.0f;
    PlayMobySound(2,0,gate);
    probe_mid[0]=FastCos(gate->rot[2]-1.5707964897155762f)*0.3f;
    probe_mid[1]=FastSin(gate->rot[2]-1.5707964897155762f)*0.3f;probe_mid[2]=0;
    SpawnExplosionEffects(gate,g_default_vector,work,0,0,10,3,16,4,2,9,1,-1,15,0,9,-1,0,0x810001);
    part_spawn_masked_debris(gate,255,probe_mid,3,6,3,6,255);

    DeleteMoby(gate);return;
}
                    }
                    gate->state=1;
                    if(gate->next_seq!=1)anim_start_blended(gate,1,0,0);
                    gate->collision=0;
                }
            }
        }
    }
    if(gate->state==1 && (gate->anim_flags&2)) {
        gate->state=3;gate->glow_color=0x224c1;
        if(gate->next_seq!=2)anim_start_blended(gate,2,0,0);
    }
    if(gate->state==2) {
        work[0]=FastCos(gate->rot[2]-1.5707964897155762f)*0.3f;
        work[1]=FastSin(gate->rot[2]-1.5707964897155762f)*0.3f;work[2]=0;
        FastVecAdd(gate->position,gate->position,work);
        qcopy(probe_mid,gate->position);qcopy(probe_left,gate->position);qcopy(probe_right,gate->position);
        probe_mid[2]+=0.75f;probe_left[2]+=0.75f;probe_right[2]+=0.75f;
        work[0]=FastCos(gate->rot[2])*0.8f;
        work[1]=FastSin(gate->rot[2])*0.8f;work[2]=0;
        work[0]=FastCos(gate->rot[2]+3.1415929794311523f)*0.8f;
        work[1]=FastSin(gate->rot[2]+3.1415929794311523f)*0.8f;work[2]=0;
        /* The two side offsets are never assigned; the vectors computed just above into the work
           vector are not used. */
        FastVecAdd(probe_left,probe_left,left_offset);FastVecAdd(probe_right,probe_right,right_offset);
        if(coll_test_point(probe_mid,0.6f,0,gate) || coll_test_point(probe_left,0.68f,0,gate) || coll_test_point(probe_right,0.68f,0,gate)) {
            PlayMobySound(2,0,gate);
            SpawnExplosionEffects(gate,g_default_vector,probe_mid,0,0,10,3,16,4,2,9,1,-1,15,0,9,-1,0,0x810001);
            {
    DeleteMoby(gate);return;
}
        }
    }
    /* Nothing reaches the break-apart code between this jump and the label. */
    goto closing;
    gate->state=12;
    qcopy(work,gate->position);work[2]+=1.0f;
    PlayMobySound(2,0,gate);
    probe_mid[0]=FastCos(gate->rot[2]-1.5707964897155762f)*0.3f;
    probe_mid[1]=FastSin(gate->rot[2]-1.5707964897155762f)*0.3f;probe_mid[2]=0;
    SpawnExplosionEffects(gate,g_default_vector,work,0,0,10,3,16,4,2,9,1,-1,15,0,9,-1,0,0x810001);
    part_spawn_masked_debris(gate,255,probe_mid,3,6,3,6,255);
    DeleteMoby(gate);return;
closing:
    if(gate->state==3 && IsPointInCuboid(&g_hero.motion,context->close_volume)) {
        gate->state=4;
        if(gate->next_seq!=3)anim_start_blended(gate,3,0,0);
    }
    if(gate->state==4 && (gate->anim_flags&2)) {
        gate->state=5;gate->collision=((GateClass *)gate->pclass)->collision;
        if(gate->next_seq!=0)anim_start_blended(gate,0,0,0);
    }
}
