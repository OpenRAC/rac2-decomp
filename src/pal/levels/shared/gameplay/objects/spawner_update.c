#include "common.h"
#include "structs/path.h"
#include "structs/cuboid.h"
#include "structs/camera.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/math.h"
#include "game/animation.h"
#include "game/collision.h"
#include "game/hero.h"
/* spawner_update_l08_pal, the PAL copy of spawner_update_l08: the same C at 50 Hz, with the frame test made by moby_anim_passes_pal. */
#include "pvars/spawner3098.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "game/gameplay.h"
#include "game/weapons.h"

extern void destructible_update_pal(void *,void *);
extern int g_level_frame_count_l08;
extern CameraSystem g_camera_l08;
extern LevelPath *g_paths_l08[];
extern Cuboid *g_cuboids_l08 __attribute__((sda));
extern float g_spawner_speed_divisor __attribute__((sda));
extern u8 g_normalize_length_vec[] MACRO_ADDR;
extern int moby_anim_passes_pal(void *,float);
extern u8 *pool_alloc_owned_object(void *,void *,void *);
typedef struct { u8 pad[0x120]; float speed; int path,object; s16 delay, timer; u8 limit,count,nearest,pad2; int children[2]; int pad3; int targets[4]; } FVars;
/* Updates a Spawner (moby class 3098): it fires off child objects (each aimed at a target or random spot) while it has some left, and removes itself when destroyed (PAL: 50 Hz timings). */
void spawner_update_l08_pal(Moby *moby)
{
    void *found_child;
    struct { VecQuad target, direction, velocity, step; } frame;
    Spawner3098Vars *vars=moby->pvars;
    int index;

    void *path_arg,*target_pos;
    int path_flag,target_id;
    destructible_update_pal(moby,vars);
    if(moby->in_view && fast_vec_dist(moby->position,g_camera_l08.pos)<24.0f) {
        moby_update_ground_check(moby);moby->shadow_range=0x16;
    }
    switch(moby->state) {
    case 0:
        if(g_level_frame_count_l08) {
            int i;
            found_child=0;
            for(i=0;i<2;i++) {
                while(!GetFirstMobyInGroup(&found_child,((FVars *)vars)->children[i],0,0)) DeleteMoby(found_child);
            }
            moby->state=SPAWNER_WAITS;
        }
        vars->info.is_living=1;
        break;
    case SPAWNER_WAITS:
        if(!FastDecTimer(&vars->timer)) break;
        if(!math_random_int_below(7)) {
            path_arg=0;path_flag=0;target_pos=0;target_id=0;
            if(vars->anchor!=-1) {path_arg=&vars->anchor;path_flag=1;}
            if(vars->path!=-1) {LevelPath *obj=g_paths_l08[vars->path];target_id=obj->count;target_pos=(unsigned char *)obj->points;}
            FindHeroOrMobyTarget(moby,vars->target_position,path_arg,path_flag,target_pos,target_id,vars->radius);
        } else {
            Moby *obj=(void *)vars->target;
            if(obj && obj->state!=0xfe && obj->state!=0xfd) qcopy(vars->target_position,obj->position);
            else {vars->target=0;vars->target_kind=2;}
        }
        if(vars->target_kind==2) break;
        index=list_count_entries(moby,vars);
        if(vars->max_alive>vars->alive_count && index!=-1) {
            moby->state=SPAWNER_THROWS;
            if(moby->next_seq!=1) anim_start_blended(moby,1,0,PAL_FRAMES(10));
        }
        break;
    case SPAWNER_THROWS: {
        Cuboid *chosen_target;
        float speed;
        if(moby->anim_flags&MOBY_ANIM_ENDED) {
            moby->state=SPAWNER_WAITS;
            if(moby->next_seq) anim_start_blended(moby,0,0,PAL_FRAMES(10));
            break;
        }
        if(!moby_anim_passes_pal(moby,12.0f)) break;
        chosen_target=0;
        if(vars->opens_first) {
            int i;
            float best, distance;
            best=100000.0f;
            for(i=0;i<4;i++) {
                if(((FVars *)vars)->targets[i]!=-1) {
                    Cuboid *obj=&g_cuboids_l08[((FVars *)vars)->targets[i]];
                    distance=fast_vec_dist(g_hero.motion.pos,obj->position);
                    if(distance<best) {chosen_target=(unsigned char *)obj;best=distance;}
                }
            }
            if(!chosen_target) {
                FastVecSub(&frame.target,vars->target_position,moby->position);
                FastVecScale(&frame.target,&frame.target,0.5f);
                if(vars->radius>3.0f) clamp_vector_length(&frame.target,&frame.target,3.0f);
                if(FastVecLength(&frame.target)<3.0f) vec_scale_to_length(&frame.target,&frame.target,3.0f);
                FastVecAdd(&frame.target,&frame.target,moby->position);
            } else qcopy(&frame.target,chosen_target->position);
        } else {
            int start_slot=math_random_int_range(0,3);
            int i;
            for(i=0;i<4;i++) {
                int slot=(i+start_slot)%4;
                if(((FVars *)vars)->targets[slot]!=-1) {
                    chosen_target=&g_cuboids_l08[((FVars *)vars)->targets[slot]];
                    break;
                }
            }
            if(!chosen_target) {
                float radius=vars->radius;if(radius<3.0f) radius=3.0f;
                math_random_planar_offset(&frame.target,radius);
                FastVecAdd(&frame.target,&frame.target,moby->position);
            } else qcopy(&frame.target,chosen_target->position);
        }
        if(chosen_target) {
            FastVecScale(&frame.direction,chosen_target,math_random_float_range(-1.0f,1.0f));
            FastVecAdd(&frame.target,&frame.target,&frame.direction);
            FastVecScale(&frame.direction,chosen_target->axes[1],math_random_float_range(-1.0f,1.0f));
            FastVecAdd(&frame.target,&frame.target,&frame.direction);
        }
        {float height=coll_probe_ground_height_below(&frame.target,0,0.5f);
        if(height!=0.0f) *(float *)((u8 *)(&frame.target) + 8)=height;}
        FastVecSub(&frame.direction,&frame.target,moby->position);
        speed=FastVecLength(&frame.direction)/g_spawner_speed_divisor<PAL_SPEED(PER_SEC(4.8f)) ? FastVecLength(&frame.direction)/g_spawner_speed_divisor : PAL_SPEED(PER_SEC(4.8f));
        vec_scale_to_length(&frame.direction,&frame.direction,speed);
        moby_transform_joint_to_world(moby,0,&frame.velocity);
        vec_scale_to_length(&frame.step,&frame.direction,0.05f);
        vec_add_random_offset(&frame.step,0.025f);
        FastVecAdd(&frame.velocity,&frame.velocity,&frame.step);
        *(float *)((u8 *)(&frame.direction) + 8)=weapon_compute_shot_launch_speed(&frame.velocity,&frame.target,0,speed,-0.00392f);
        pool_alloc_owned_object(moby,&frame.velocity,&frame.direction);
        vars->timer=PAL_FRAMES(*(s16 *)&vars->start_delay);
        vars->alive_count++;
        break;
    }
    case SPAWNER_IS_HIT:
        knockback_step(moby,&vars->knock);
        if(moby->anim_flags&MOBY_ANIM_ENDED) {
            moby->state=SPAWNER_WAITS;
            if(moby->next_seq) anim_start_blended(moby,0,0,PAL_FRAMES(20));
        }
        break;
    case SPAWNER_IS_KNOCKED_AWAY:
        if(knockback_step(moby,&vars->knock)&0x40) {
            vec_scale_to_length(&frame.target,g_normalize_length_vec,PAL_SPEED(PER_SEC(10)));
            SpawnExplosionEffects(moby,&frame.target,0,0.0f,0.0f,30,8,20,8.0f,4.0f,18.0f,1.0f,1,15.0f,1,1,-1,0,0x810001);
            DeleteMoby(moby);
        }
        break;
    }
}
