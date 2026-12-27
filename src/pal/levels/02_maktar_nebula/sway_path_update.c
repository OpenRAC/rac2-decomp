#include "common.h"
#include "structs/impact.h"
#include "structs/path.h"
#include "pal_units.h"
#include "game/moby.h"
#include "game/math.h"
#include "vector_math.h"
#include "game/particles.h"
#include "game/collision.h"
#include "game/audio.h"

#include "pvars/sway_path.h"
#include "structs/moby.h"
#include "structs/hero.h"

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
} SwayPathUpdatePath;

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
} SwayPathUpdateLowPoint;

extern LevelPath *g_paths_l02[];
extern char g_zero_vector_l02[] MACRO_ADDR, g_camera_eye_l02[];
extern void *group_find_entity_in_state(int);
extern void actor_reset_pose_register_child(void *,void *);
extern void sway_apply_wobble_pal(char *),part_spawn_spark_bursts_pal(char *,void *);
extern float moby_update_aim_target_strength_pal(void *,void *);
extern void part_spawn_masked_debris_pal(char *,int,void *,u8,float,float,float,float);
extern char *part_spawn_blast_effect_moby_pal(void *,void *,void *,float);

/* Updates the swaying platform: it waits for the hero to enter its area, follows its path while
   spawned entities ride along, falls apart when done, and blows up once its health is gone
   (PAL copy of sway_path_update). */
void sway_path_update_pal(Moby *moby) {
    float old_pos[4] __attribute__((aligned(16))), scratch[4] __attribute__((aligned(16)));
    SwayPathVars *vars = moby->pvars;
    LevelPath *path;
    float x,y,z,t;
    void *spawned;
    if ((unsigned)(moby->state-2)<3) qcopy(&old_pos,moby->position);
    switch (moby->state) {
    case 0: {
        float inv;
        if (!vars->info.max_health) { vars->info.max_health=40; vars->info.health=40.0f; }
        moby_set_state(moby,1,-1);
        vars->sound=-1;
        path=(char *)g_paths_l02[vars->path_2];
        vars->path=(char *)path;
        inv=fast_vec_dist(path->points,&path->points[1]);
        inv=1.0f/inv;
        vars->braking=inv*PAL_SPEED(0.5f);
        vars->max_speed=inv*PAL_ACCEL(PER_SEC_SQ(5));
        vars->acceleration=inv*PAL_ACCEL(PER_SEC_SQ(10));
        vars->unk_160=inv;
        vars->path_speed=0;
        qcopy(vars->path_position,(vars->path)+0x10);
        moby->collision=0;
        moby->flags=(moby->flags|(MOBY_HIDDEN | MOBY_NO_ANIM))&0xefff;
        break; }
    case 1:
        if (IsPointInCuboid(g_hero.motion.pos,vars->cuboid_index)) {
            if (!group_find_entity_in_state(vars->group)) {DeleteMoby(moby);return;}
            math_step_value_toward_target(&vars->path_amount,&vars->path_speed,(float)*((int *)vars->path)-1.0f,vars->braking,vars->acceleration,vars->braking);
            vars->path_amount=0; moby_set_state(moby,2,-1);
            moby->flags=(moby->flags&~(MOBY_HIDDEN | MOBY_NO_ANIM))|0x1000;
            moby->collision=moby->pclass->collision;
        }
        break;
    case 2:
        x=*(float *)&vars->path_speed*50.0f;
        x+=vars->path_amount;
        { float limit=(float)(*((int *)vars->path)-2); if(limit<x)x=limit; }
        y=x+1.0f;
        {
            int highIndex=FloatToInt(y);
            int lowIndex=FloatToInt(x);
            char *path=vars->path;
            char *low_point=path+lowIndex*16;
            path+=highIndex*16;
            z=((SwayPathUpdatePath *)path)->unk_10-((SwayPathUpdateLowPoint *)low_point)->unk_10;
        }
        {
            int highIndex=FloatToInt(y);
            int lowIndex=FloatToInt(x);
            char *path=vars->path;
            char *low_point=path+lowIndex*16;
            path+=highIndex*16;
            t=((SwayPathUpdatePath *)path)->unk_14;
            t=fast_arc_tan(z,t-((SwayPathUpdateLowPoint *)low_point)->unk_14);
        }
        t=1.0f-FastDiffRots(t,vars->path_rotation[2]); if(t<0.1f)t=0.1f;
        math_step_value_toward_target(&vars->path_amount,&vars->path_speed,(float)*((int *)vars->path)-1.0f,vars->max_speed,vars->acceleration,t*vars->braking);
        path_sample_position(vars->path,0,vars->path_position,vars->path_rotation,0,vars->path_amount);
        if(vars->path_amount>=(float)*((int *)vars->path)-1.0f)moby_set_state(moby,3,-1);
        break;
    case 3:
        if(vars->group!=-1 && fast_dec_word_timer(&vars->timer)) {
            spawned=group_find_entity_in_state(vars->group);
            if(spawned){ qcopy(&scratch,moby->position); scratch[2]=coll_probe_ground_height_below(&scratch,0,0.5f);PlayMobySound(0,0,moby);actor_reset_pose_register_child(spawned,&scratch);vars->timer=100; }
            else if(!moby_count_group_not_in_state(vars->group,-1))moby_set_state(moby,4,-1);
        }
        break;
    case 4:
        ApproachValue(&vars->rise,PAL_SPEED(PER_SEC(10)),PAL_ACCEL(PER_SEC_SQ(5)));
        vars->path_position[2]+=vars->rise;
        if(!moby->in_view){DeleteMoby(moby);return;}
    }
    moby->scale=moby->pclass->scale*1.5f;
    if(moby->in_view||moby->state==2||moby->state==4)sway_apply_wobble_pal(moby);
    if(moby->in_view) {
        if(moby->state<2)return;
        if(moby->state<5){FastVecSub(&scratch,moby->position,&old_pos);part_spawn_spark_bursts_pal(moby,&scratch);}
    }
    if(moby->state>=2){
        Impact *hit_moby=moby_get_hit(moby,0x10000,0); x=moby_update_aim_target_strength_pal(moby,hit_moby);
        ApproachValue(&vars->info.health,0.0f,x); moby->hit_slot=MOBY_NO_HIT;
        if(vars->info.health==0.0f){PlayMobySound(2,0,moby);part_spawn_masked_debris_pal(moby,0x7f7,g_zero_vector_l02,255,5.0f,10.0f,5.0f,10.0f);FastVecSub(&scratch,g_camera_eye_l02,moby->position);vec_scale_to_length(&scratch,&scratch,1.0f);part_spawn_blast_effect_moby_pal(moby,moby->position,&scratch,0.0f);DeleteMoby(moby);}
    }
}
