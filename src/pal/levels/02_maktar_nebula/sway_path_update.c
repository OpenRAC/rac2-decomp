#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct SwayPathVars {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ s16 unk_24;
    /* 0x26 */ u8 pad_26[0xDA];
    /* 0x100 */ s32 unk_100;
    /* 0x104 */ s32 cuboid_index;
    /* 0x108 */ u8 pad_108[0x8];
    /* 0x110 */ s32 group;
    /* 0x114 */ u8 pad_114[0x8];
    /* 0x11C */ f32 unk_11C;
    /* 0x120 */ f32 unk_120[4];
    /* 0x130 */ u8 pad_130[0x8];
    /* 0x138 */ f32 unk_138;
    /* 0x13C */ u8 pad_13C[0x10];
    /* 0x14C */ f32 unk_14C;
    /* 0x150 */ s32 unk_150;
    /* 0x154 */ f32 unk_154;
    /* 0x158 */ f32 acceleration;
    /* 0x15C */ f32 unk_15C;
    /* 0x160 */ f32 unk_160;
    /* 0x164 */ void *path;
    /* 0x168 */ s32 timer;
    /* 0x16C */ s32 unk_16C;
} SwayPathVars;

extern void moby_set_state(char *,int,int);
extern float ApproachValue(float *,float,float);
extern int fast_dec_word_timer(void *);
extern char *g_route_polygons[];
extern char g_zero_l02_vector[] MACRO_ADDR, g_camera_l02_position[];
extern float fast_vec_dist(void *, void *);
extern int FloatToInt(float);
extern float fast_arc_tan(float,float), FastDiffRots(float,float);
extern int IsPointInCuboid(void *,int);
extern void *group_find_entity_in_state(int);
extern float math_step_value_toward_target(float *,float *,float,float,float,float);
extern void path_sample_position(void *,int,void *,void *,int,float);
extern float coll_probe_ground_height_below(void *,int,float);
extern int PlayMobySound(int,int,void *);
extern void actor_reset_pose_register_child(void *,void *);
extern int moby_count_group_not_in_state(int,int);
extern void DeleteMoby(char *);
extern void sway_apply_wobble_pal(char *),part_spawn_spark_bursts_pal(char *,void *);
extern void FastVecSub(void *,void *,void *);
extern void *moby_get_hit(void *,u32,s32);
extern float moby_update_aim_target_strength_pal(void *,void *);
extern void part_spawn_masked_debris_pal(char *,int,void *,u8,float,float,float,float);
extern void vec_scale_to_length(void *,void *,float);
extern char *part_spawn_blast_effect_moby_pal(void *,void *,void *,float);

/* Updates the swaying platform: it waits for the hero to enter its area, follows its path while
   spawned entities ride along, falls apart when done, and blows up once its health is gone
   (PAL copy of sway_path_update). */
void sway_path_update_pal(Moby *moby) {
    float old[4] __attribute__((aligned(16))), temp[4] __attribute__((aligned(16)));
    SwayPathVars *vars = moby->pvars;
    char *route;
    float x,y,z,t;
    void *obj;
    if ((unsigned)(moby->state-2)<3) qcopy(&old,moby->position);
    switch (moby->state) {
    case 0: {
        float inv;
        if (!vars->unk_24) { vars->unk_24=40; vars->unk_20=40.0f; }
        moby_set_state(moby,1,-1);
        vars->unk_16C=-1;
        route=g_route_polygons[vars->unk_100];
        vars->path=route;
        inv=fast_vec_dist(route+0x10,route+0x20);
        inv=1.0f/inv;
        vars->unk_15C=inv*0.6f;
        vars->unk_154=inv*0.002f;
        vars->acceleration=inv*0.004f;
        vars->unk_160=inv;
        vars->unk_150=0;
        qcopy(vars->unk_120,((char *)vars->path)+0x10);
        moby->collision=0;
        moby->flags=(moby->flags|(MOBY_HIDDEN | MOBY_NO_ANIM))&0xefff;
        break; }
    case 1:
        if (IsPointInCuboid(&g_hero.motion,vars->cuboid_index)) {
            if (!group_find_entity_in_state(vars->group)) {DeleteMoby(moby);return;}
            math_step_value_toward_target(&vars->unk_14C,&vars->unk_150,(float)*((int *)vars->path)-1.0f,vars->unk_15C,vars->acceleration,vars->unk_15C);
            vars->unk_14C=0; moby_set_state(moby,2,-1);
            moby->flags=(moby->flags&~(MOBY_HIDDEN | MOBY_NO_ANIM))|0x1000;
            moby->collision=moby->pclass->collision;
        }
        break;
    case 2:
        x=*(float *)&vars->unk_150*5e+01f;
        x+=vars->unk_14C;
        { float limit=(float)(*((int *)vars->path)-2); if(limit<x)x=limit; }
        y=x+1.0f;
        {
            int high_index=FloatToInt(y);
            int low_index=FloatToInt(x);
            char *path=vars->path;
            char *lo=path+low_index*16;
            path+=high_index*16;
            z=*(float *)(path+0x10)-*(float *)(lo+0x10);
        }
        {
            int high_index=FloatToInt(y);
            int low_index=FloatToInt(x);
            char *path=vars->path;
            char *lo=path+low_index*16;
            path+=high_index*16;
            t=*(float *)(path+0x14);
            t=fast_arc_tan(z,t-*(float *)(lo+0x14));
        }
        t=1.0f-FastDiffRots(t,vars->unk_138); if(t<0.1f)t=0.1f;
        math_step_value_toward_target(&vars->unk_14C,&vars->unk_150,(float)*((int *)vars->path)-1.0f,vars->unk_154,vars->acceleration,t*vars->unk_15C);
        path_sample_position(vars->path,0,vars->unk_120,(char *)vars+0x130,0,vars->unk_14C);
        if(vars->unk_14C>=(float)*((int *)vars->path)-1.0f)moby_set_state(moby,3,-1);
        break;
    case 3:
        if(vars->group!=-1 && fast_dec_word_timer(&vars->timer)) {
            obj=group_find_entity_in_state(vars->group);
            if(obj){ qcopy(&temp,moby->position); temp[2]=coll_probe_ground_height_below(&temp,0,0.5f);PlayMobySound(0,0,moby);actor_reset_pose_register_child(obj,&temp);vars->timer=100; }
            else if(!moby_count_group_not_in_state(vars->group,-1))moby_set_state(moby,4,-1);
        }
        break;
    case 4:
        ApproachValue(&vars->unk_11C,0.20000002f,0.002f);
        vars->unk_120[2]+=vars->unk_11C;
        if(!moby->in_view){DeleteMoby(moby);return;}
    }
    moby->scale=moby->pclass->scale*1.5f;
    if(moby->in_view||moby->state==2||moby->state==4)sway_apply_wobble_pal(moby);
    if(moby->in_view) {
        if(moby->state<2)return;
        if(moby->state<5){FastVecSub(&temp,moby->position,&old);part_spawn_spark_bursts_pal(moby,&temp);}
    }
    if(moby->state>=2){
        void *hit=moby_get_hit(moby,0x10000,0); x=moby_update_aim_target_strength_pal(moby,hit);
        ApproachValue(&vars->unk_20,0.0f,x); moby->hit_slot=MOBY_NO_HIT;
        if(vars->unk_20==0.0f){PlayMobySound(2,0,moby);part_spawn_masked_debris_pal(moby,0x7f7,g_zero_l02_vector,255,5.0f,10.0f,5.0f,10.0f);FastVecSub(&temp,g_camera_l02_position,moby->position);vec_scale_to_length(&temp,&temp,1.0f);part_spawn_blast_effect_moby_pal(moby,moby->position,&temp,0.0f);DeleteMoby(moby);}
    }
}
