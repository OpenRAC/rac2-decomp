#include "include_asm.h"

#include "common.h"
#include "pvars/sway_path.h"
#include "structs/moby.h"
#include "structs/hero.h"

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
        if (!vars->info.max_health) { vars->info.max_health=40; vars->info.health=40.0f; }
        moby_set_state(moby,1,-1);
        vars->sound=-1;
        route=g_route_polygons[vars->path_2];
        vars->path=route;
        inv=fast_vec_dist(route+0x10,route+0x20);
        inv=1.0f/inv;
        vars->braking=inv*0.6f;
        vars->max_speed=inv*0.002f;
        vars->acceleration=inv*0.004f;
        vars->unk_160=inv;
        vars->path_speed=0;
        qcopy(vars->path_position,((char *)vars->path)+0x10);
        moby->collision=0;
        moby->flags=(moby->flags|(MOBY_HIDDEN | MOBY_NO_ANIM))&0xefff;
        break; }
    case 1:
        if (IsPointInCuboid(&g_hero.motion,vars->cuboid_index)) {
            if (!group_find_entity_in_state(vars->group)) {DeleteMoby(moby);return;}
            math_step_value_toward_target(&vars->path_amount,&vars->path_speed,(float)*((int *)vars->path)-1.0f,vars->braking,vars->acceleration,vars->braking);
            vars->path_amount=0; moby_set_state(moby,2,-1);
            moby->flags=(moby->flags&~(MOBY_HIDDEN | MOBY_NO_ANIM))|0x1000;
            moby->collision=moby->pclass->collision;
        }
        break;
    case 2:
        x=*(float *)&vars->path_speed*5e+01f;
        x+=vars->path_amount;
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
        t=1.0f-FastDiffRots(t,vars->path_rotation[2]); if(t<0.1f)t=0.1f;
        math_step_value_toward_target(&vars->path_amount,&vars->path_speed,(float)*((int *)vars->path)-1.0f,vars->max_speed,vars->acceleration,t*vars->braking);
        path_sample_position(vars->path,0,vars->path_position,vars->path_rotation,0,vars->path_amount);
        if(vars->path_amount>=(float)*((int *)vars->path)-1.0f)moby_set_state(moby,3,-1);
        break;
    case 3:
        if(vars->group!=-1 && fast_dec_word_timer(&vars->timer)) {
            obj=group_find_entity_in_state(vars->group);
            if(obj){ qcopy(&temp,moby->position); temp[2]=coll_probe_ground_height_below(&temp,0,0.5f);PlayMobySound(0,0,moby);actor_reset_pose_register_child(obj,&temp);vars->timer=100; }
            else if(!moby_count_group_not_in_state(vars->group,-1))moby_set_state(moby,4,-1);
        }
        break;
    case 4:
        ApproachValue(&vars->rise,0.20000002f,0.002f);
        vars->path_position[2]+=vars->rise;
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
        ApproachValue(&vars->info.health,0.0f,x); moby->hit_slot=MOBY_NO_HIT;
        if(vars->info.health==0.0f){PlayMobySound(2,0,moby);part_spawn_masked_debris_pal(moby,0x7f7,g_zero_l02_vector,255,5.0f,10.0f,5.0f,10.0f);FastVecSub(&temp,g_camera_l02_position,moby->position);vec_scale_to_length(&temp,&temp,1.0f);part_spawn_blast_effect_moby_pal(moby,moby->position,&temp,0.0f);DeleteMoby(moby);}
    }
}
