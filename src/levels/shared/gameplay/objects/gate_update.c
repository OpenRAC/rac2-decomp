#include "common.h"
typedef struct { char pad[0x10]; int collision; } GateClass;
typedef struct { int child[4]; int destroy_on_child; int close_volume; int block_volume; int group; } GateContext;
typedef struct {
    char pad00[0x10]; float position[4]; u8 state;
    char pad21[3]; GateClass *object_class; char pad28[0xC]; u16 flags;
    char pad36[0xD]; u8 animation; char pad44[0x1C]; u8 anim_flags;
    char pad61[7]; GateContext *context; char pad6c[0xC]; int render_flags;
    char pad7c[0x19]; u8 destroyed; char pad96[2]; int collision;
    char pad9c[0x5C]; float angle; char padfc[4];
} GateObject;
extern short *g_turn_state_table[];
extern GateObject *g_moby_array_base;
extern char g_hero_position[];
extern char g_default_vector[] MACRO_ADDR;
extern int moby_count_group_not_in_state(int,int);
extern float vec_distance_xy(void *,void *);
extern int IsPointInCuboid(void *,int);
extern void anim_start_blended(void *,int,int,int);
extern float math_fast_sin_or_cos_a(float);
extern float math_fast_sin_or_cos_b(float);
extern void FastVecAdd(void *,void *,void *);
extern int coll_test_point(void *,float,int,void *);
extern int PlayMobySound(int,int,void *);
extern void SpawnExplosionEffects(void *,void *,void *,float,float,int,int,int,float,float,float,float,int,float,int,int,int,int,int);
extern void part_spawn_masked_debris(void *,int,void *,float,float,float,float,int);
extern void moby_mark_spawned(void *);
/* Updates a gate: opens when the player is near, closes again, and breaks if a linked object is destroyed. */
void gate_l00_update(GateObject *gate)
{
    GateContext *context=gate->context;
    int i;
    float work[4] __attribute__((aligned(16)));
    float probe_mid[4] __attribute__((aligned(16)));
    float probe_left[4] __attribute__((aligned(16)));
    float probe_right[4] __attribute__((aligned(16)));
    float left_offset[4] __attribute__((aligned(16)));
    float right_offset[4] __attribute__((aligned(16)));
    if(gate->state==0) {
        if(g_turn_state_table[context->group] && moby_count_group_not_in_state(context->group,-1)>=2) {
            GateObject *moby_base=g_moby_array_base;
            short *group_entry=g_turn_state_table[context->group];
            do {
                GateObject *member=moby_base+(*group_entry&0x7fff);
                member->flags|=0x43;
                member->collision=0;
            } while(*group_entry++>=0);
        }
        if(vec_distance_xy(gate->position,g_hero_position)<6.0f &&
           !IsPointInCuboid(g_hero_position,context->close_volume) &&
           !IsPointInCuboid(g_hero_position,context->block_volume)) {
            gate->state=1; gate->render_flags=0x24c102;
            if(gate->animation!=1) anim_start_blended(gate,1,0,0);
            gate->collision=0;
            if(g_turn_state_table[context->group] && moby_count_group_not_in_state(context->group,-1)>=2) {
                GateObject *moby_base=g_moby_array_base;
                short *group_entry=g_turn_state_table[context->group];
                do {
                    GateObject *member=moby_base+(*group_entry&0x7fff);
                    member->flags&=0xffbc;
                    member->collision=member->object_class->collision;
                } while(*group_entry++>=0);
            }
        } else if(IsPointInCuboid(g_hero_position,context->close_volume)) gate->state=5;
        for(i=0;i<4;i++) {
            if(context->child[i]!=-1) {
                GateObject *member=g_moby_array_base+context->child[i];
                if(member->destroyed || (s8)member->state<0) {
                    if(context->destroy_on_child) {
                        {
    gate->state=12;
    qcopy(work,gate->position);work[2]+=1.0f;
    PlayMobySound(2,0,gate);
    probe_mid[0]=math_fast_sin_or_cos_a(gate->angle-1.5707964897155762f)*0.3f;
    probe_mid[1]=math_fast_sin_or_cos_b(gate->angle-1.5707964897155762f)*0.3f;probe_mid[2]=0;
    SpawnExplosionEffects(gate,g_default_vector,work,0,0,10,3,16,4,2,9,1,-1,15,0,9,-1,0,0x810001);
    part_spawn_masked_debris(gate,255,probe_mid,3,6,3,6,255);

    moby_mark_spawned(gate);return;
}
                    }
                    gate->state=1;
                    if(gate->animation!=1)anim_start_blended(gate,1,0,0);
                    gate->collision=0;
                }
            }
        }
    }
    if(gate->state==1 && (gate->anim_flags&2)) {
        gate->state=3;gate->render_flags=0x224c1;
        if(gate->animation!=2)anim_start_blended(gate,2,0,0);
    }
    if(gate->state==2) {
        work[0]=math_fast_sin_or_cos_a(gate->angle-1.5707964897155762f)*0.3f;
        work[1]=math_fast_sin_or_cos_b(gate->angle-1.5707964897155762f)*0.3f;work[2]=0;
        FastVecAdd(gate->position,gate->position,work);
        qcopy(probe_mid,gate->position);qcopy(probe_left,gate->position);qcopy(probe_right,gate->position);
        probe_mid[2]+=0.75f;probe_left[2]+=0.75f;probe_right[2]+=0.75f;
        work[0]=math_fast_sin_or_cos_a(gate->angle)*0.8f;
        work[1]=math_fast_sin_or_cos_b(gate->angle)*0.8f;work[2]=0;
        work[0]=math_fast_sin_or_cos_a(gate->angle+3.1415929794311523f)*0.8f;
        work[1]=math_fast_sin_or_cos_b(gate->angle+3.1415929794311523f)*0.8f;work[2]=0;
        /* The two side offsets are never assigned; the vectors computed just above into the work
           vector are not used. */
        FastVecAdd(probe_left,probe_left,left_offset);FastVecAdd(probe_right,probe_right,right_offset);
        if(coll_test_point(probe_mid,0.6f,0,gate) || coll_test_point(probe_left,0.68f,0,gate) || coll_test_point(probe_right,0.68f,0,gate)) {
            PlayMobySound(2,0,gate);
            SpawnExplosionEffects(gate,g_default_vector,probe_mid,0,0,10,3,16,4,2,9,1,-1,15,0,9,-1,0,0x810001);
            {
    moby_mark_spawned(gate);return;
}
        }
    }
    /* Nothing reaches the break-apart code between this jump and the label. */
    goto closing;
    gate->state=12;
    qcopy(work,gate->position);work[2]+=1.0f;
    PlayMobySound(2,0,gate);
    probe_mid[0]=math_fast_sin_or_cos_a(gate->angle-1.5707964897155762f)*0.3f;
    probe_mid[1]=math_fast_sin_or_cos_b(gate->angle-1.5707964897155762f)*0.3f;probe_mid[2]=0;
    SpawnExplosionEffects(gate,g_default_vector,work,0,0,10,3,16,4,2,9,1,-1,15,0,9,-1,0,0x810001);
    part_spawn_masked_debris(gate,255,probe_mid,3,6,3,6,255);
    moby_mark_spawned(gate);return;
closing:
    if(gate->state==3 && IsPointInCuboid(g_hero_position,context->close_volume)) {
        gate->state=4;
        if(gate->animation!=3)anim_start_blended(gate,3,0,0);
    }
    if(gate->state==4 && (gate->anim_flags&2)) {
        gate->state=5;gate->collision=gate->object_class->collision;
        if(gate->animation!=0)anim_start_blended(gate,0,0,0);
    }
}
