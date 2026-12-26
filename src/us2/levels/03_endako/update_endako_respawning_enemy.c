#include "include_asm.h"

#include "common.h"
#include "pvars/endako_respawning_enemy.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "enums/item_id.h"

extern float g_sweeper_bot_speed_fast SDATA(D_L03_001B1BA4) __attribute__((sda));
extern float g_sweeper_bot_speed_slow SDATA(D_L03_001B1BA0) __attribute__((sda));
extern float g_sweeper_bot_idle_scale SDATA(D_L03_001B1B90) __attribute__((sda));
extern float g_sweeper_bot_turn_range SDATA(D_L03_001B1B98) __attribute__((sda));
extern float g_sweeper_bot_local_offset[4] SDATA(D_L03_001B1BB0) __attribute__((sda));
extern u8 g_camera_pose_buffer[];
extern u8 g_effect_descriptor_default[] NOT_SDA __attribute__((sda));
extern float D_L03_001B1B98_abs[] __asm__("D_L03_001B1B98") __attribute__((sda));
extern int g_bot_hit_count;
extern int g_bot_hit_flag[] __attribute__((sda));
extern u8 g_item_enabled_flags[ITEM_SPIDERBOT_GLOVE] __attribute__((sda));
extern u8 *g_linked_effect_records[] __attribute__((sda));
extern u8 *D_L03_001B2B0C_gp SDATA(D_L03_001B2B0C) __attribute__((sda));
extern u8 *g_collision_hit_result NOT_SDA;
extern void sweeper_bot_update_core_us2(void *);
extern int IsPointInCuboid(void *,int);
extern void moby_set_state(void *,int,int);
extern void anim_start_blended(void *,int,int,int);
extern float vec_distance_xy(void *,void *);
extern int flag_set_second_pending(void *);
extern float math_random_signed_float_range(float,float);
extern int moby_dispatch_action_by_kind(void *,void *);
extern void matrix_mul_vec3(void *,void *,void *);
extern void FastVecAdd(void *,void *,void *);
extern int PlayMobySound(int,int,void *);
extern void part_spawn_explosion_with_sparks(void *,void *,int,float,float);
extern void FastVecSub(void *,void *,void *);
extern void vec_scale_to_length(void *,void *,float);
extern void part_spawn_masked_debris(void *,int,void *,float,float,float,float,int);
extern int snd_play_from_global_bank(int,int,void *);
extern void value_set_entry_by_index_us2(int,int);
extern void SetDeathBits_us2(void *,int,int);
extern void DeleteMoby(void *);
extern int math_random_int_range(int,int);
extern float math_random_float_range(float,float),math_random_angle(void),FastCos(float),FastSin(float);
extern void path_clamp_move_to_area(void *,void *,void *,int,float);
extern int flag_set_first_pending(void *),moby_l01_turn_toward_target(void *,void *);
extern float fast_arc_tan(float,float);
extern int moby_start_effect_from_entry(void *,float);
extern int fast_dec_word_timer(void *),flag_is_third_pending_set(void *);
extern int enemy_aim_toward_target(void *,void *,int,float,float,float);
extern int moby_move_to_target_temp_limits(void *,void *,int,float,float,float);
extern int coll_sweep_from_object(void *,void *,int,int,int,int,float,float,float);
extern float coll_probe_ground_height_below(void *,int,float);
extern int coll_test_point(void *,int,void *,float);
extern void moby_set_flag_bit(void *,int),sweeper_bot_reset_delays(void *);
extern int moby_fuse_linked_objects(void *,void *,void *,int,int);
extern void transform_vector(void *,void *,void *);
extern int path_check_point_reached(void *);
extern void sweeper_bot_update_warning_light(void *);

/* Updates the actor's combat and movement states, including hiding and respawning. */
void UpdateEndakoRespawningEnemy_us2(Moby *moby) {
    EndakoRespawningEnemyVars *vars=moby->pvars;
    Vec4 position,push_dir;
    float speed,scale,angle;
    int hit;
    sweeper_bot_update_core_us2(moby);
    speed=vars->is_fast ? g_sweeper_bot_speed_fast : g_sweeper_bot_speed_slow;
    scale=vars->is_fast ? 1.0f : g_sweeper_bot_idle_scale;
    switch(moby->behavior) {
    case 0:
        if(vars->cuboid_index!=-1) {
            hit=IsPointInCuboid(g_camera_pose_buffer,vars->cuboid_index);
            if(!hit) { moby->in_view=0; moby->flags|=1; return; }
            moby->in_view=1; moby->flags&=0xfffe;
        }
        if(vars->aim.found!=1) {
            if(vars->was_hit) {
                moby_set_state(moby,3,1);
                vars->was_hit=0;
                if(vars->idle_delay<300) vars->idle_delay=math_random_int_range(480,600);
            }
            break;
        }
        /* Fall through to the active-state transition. */
    case 1:
        if(vars->aim.found==1) {
            moby_set_state(moby,5,2);
            if(moby->next_seq) anim_start_blended(moby,0,0,10);
        } else if(vec_distance_xy(moby->position,(&g_hero.motion))>24.0f && vars->idle_delay==0) moby_set_state(moby,1,0);
        break;
    case 2:
        if(flag_set_second_pending(moby)) { float upper=D_L03_001B1B98_abs[1]; vars->turn_side=math_random_signed_float_range(g_sweeper_bot_turn_range,upper)*0.017453294f; }
        if(vars->aim.found!=1) {
            moby_set_state(moby,3,1);
            if(moby->next_seq) anim_start_blended(moby,0,0,10);
            vars->idle_delay=math_random_int_range(580,600);
        }
        break;
    case 3:
        hit=moby_dispatch_action_by_kind(moby,&vars->reaction.fade.timer);
        if(hit&1) {
            matrix_mul_vec3(&position,g_sweeper_bot_local_offset,moby->rot_rows);
            FastVecAdd(&position,&position,moby->position);
            PlayMobySound(2,0,moby);
            part_spawn_explosion_with_sparks(moby,&position,-1,0.333f,0.0f);
            FastVecSub(&push_dir,moby->position,(&g_hero.motion));
            push_dir.f[2]=0;
            vec_scale_to_length(&push_dir,&push_dir,0.10000001f);
            part_spawn_masked_debris(moby,31,g_effect_descriptor_default,3.0f,6.0f,3.0f,6.0f,255);
            if(g_hero.state.current==HERO_STATE_RIDE) {
                g_bot_hit_count=g_bot_hit_count+1;
                if(g_bot_hit_count>=10 && !g_item_enabled_flags[ITEM_PLASMA_COIL]) {
                    g_item_enabled_flags[ITEM_PLASMA_COIL]=1; snd_play_from_global_bank(1,0,0); value_set_entry_by_index_us2(0x1233,-1); g_bot_hit_flag[0]=1;
                }
            }
            SetDeathBits_us2(moby,0,3);
            if(vars->respawns) {
                moby_set_state(moby,8,4); moby->collision=0; moby->flags=(moby->flags|0x41)&0xefff;
            } else {DeleteMoby(moby);return;}
        } else if(hit&2) {
            if(vars->aim.found==1) moby_set_state(moby,6,2);
            else {moby_set_state(moby,3,1); vars->idle_delay=math_random_int_range(580,600);}
        }
        break;
    }
    switch(moby->state) {
    case 1:
        if(moby->in_view && moby->state_time>10 && vec_distance_xy(moby->position,g_camera_pose_buffer)<50.0f) {
            speed=math_random_float_range(2.0f,5.0f); angle=math_random_angle();
            vars->velocity_x=FastCos(angle)*speed;
            vars->velocity_y=FastSin(angle)*speed; vars->velocity_z=0;
            FastVecAdd(&vars->velocity_x,&vars->velocity_x,vars->home);
            position.q=*(VecQuad *)vars->home;
            path_clamp_move_to_area(&position,&vars->velocity_x,&vars->velocity_x,vars->path,1.5f);
            moby_set_state(moby,2,-1);
        }
        break;
    case 2:
        if(flag_set_first_pending(moby)) vars->move.flags&=~0x10;
        if((moby_l01_turn_toward_target(moby,&vars->velocity_x)&0x80)||moby->state_time>300) moby_set_state(moby,1,-1);
        break;
    case 3:
        {
            float heading;
            if(g_hero.state.current==HERO_STATE_RIDE) {
                Moby *target=g_hero.ship_moby;
                heading=fast_arc_tan(target->position[0]-moby->position[0],target->position[1]-moby->position[1]);
            } else {
                heading=fast_arc_tan(g_hero.motion.pos[0]-moby->position[0],g_hero.motion.pos[1]-moby->position[1]);
            }
            moby_start_effect_from_entry(moby,heading);
        }
        if(moby->state_time>10) moby_set_state(moby,4,-1);
        break;
    case 4:
        if(flag_set_first_pending(moby)) {
            vars->move.flags|=0x10;
            speed=math_random_float_range(2.0f,5.0f); angle=math_random_angle();
            vars->velocity_x=FastCos(angle)*speed;
            vars->velocity_y=FastSin(angle)*speed; vars->velocity_z=0;
            FastVecAdd(&vars->velocity_x,&vars->velocity_x,vars->home);
            position.q=*(VecQuad *)vars->home;
            path_clamp_move_to_area(&position,&vars->velocity_x,&vars->velocity_x,vars->path,1.0f);
        }
        {
            float heading;
            if(g_hero.state.current==HERO_STATE_RIDE) {
                Moby *target=g_hero.ship_moby;
                heading=fast_arc_tan(target->position[0]-moby->position[0],target->position[1]-moby->position[1]);
            } else {
                heading=fast_arc_tan(g_hero.motion.pos[0]-moby->position[0],g_hero.motion.pos[1]-moby->position[1]);
            }
            moby_start_effect_from_entry(moby,heading);
        }
        if((moby_l01_turn_toward_target(moby,&vars->velocity_x)&0x80)||moby->state_time>300) moby_set_state(moby,3,-1);
        break;
    case 5:
        if(flag_set_first_pending(moby)) PlayMobySound(5,0,moby);
        if(fast_dec_word_timer(&vars->timer_2E4) && vars->move.blocked_frames>60) {vars->timer_2E4=60; vars->turn_side=-vars->turn_side;}
        angle=fast_arc_tan(vars->aim.position[0]-moby->position[0],vars->aim.position[1]-moby->position[1]);
        moby_start_effect_from_entry(moby,angle);
        enemy_aim_toward_target(moby,vars->aim.position,16,vars->turn_side,-1.0f,-1.0f);
        if(moby->state_time>60 && vec_distance_xy(moby->position,(&g_hero.motion))<scale*speed) {
            moby_set_state(moby,6,-1);
            if(moby->next_seq!=1) anim_start_blended(moby,1,0,10);
        }
        break;
    case 6: {
        if(moby->state_time>45) {
            moby_set_state(moby,5,-1); if(moby->next_seq) anim_start_blended(moby,0,0,10);
        } else if(moby->state_time>10) {
            qcopy(&position,moby->position); position.f[2]+=0.25f;
            coll_sweep_from_object(moby,&position,0x4000001,0,1,0,speed*1.25f,(float)vars->info.damage,1.0f);
        }
        {
            float *target=(f32 *)vars->aim.position;
            angle=fast_arc_tan(vars->aim.position[0]-moby->position[0],vars->aim.position[1]-moby->position[1]); moby_start_effect_from_entry(moby,angle);
            {
                float x=target[0];
                angle=fast_arc_tan(x-moby->position[0],vars->aim.position[1]-moby->position[1]);
                moby_move_to_target_temp_limits(moby,target,16,angle,-1.0f,-1.0f);
            }
        }
        break;
    }
    case 8:
        if(flag_is_third_pending_set(moby) && fast_dec_word_timer(&vars->timer_2D8)) {
            if(vars->home_cuboid!=-1) {
                qcopy(&position,D_L03_001B2B0C_gp+vars->home_cuboid*128+0x30);
                position.f[2]=coll_probe_ground_height_below(&position,0,0.5f); qcopy(&push_dir,&position);
                push_dir.f[2]+=vars->move.radius+0.1f;
                coll_test_point(&push_dir,0,moby,vars->move.radius);
                if(!g_collision_hit_result || *(s16 *)((u8 *)g_collision_hit_result + 0xaa)!=0xff3) {
                    moby_set_flag_bit(moby,0); vars->move.area_path=-1; sweeper_bot_reset_delays(moby);moby_set_state(moby,9,-1);
                    moby->flags=(moby->flags&0xffbe)|0x1000; moby->collision=moby->pclass->collision;
                    if(moby->next_seq)anim_start_blended(moby,0,0,0);
                    vars->reaction.flags=0;
                    coll_sweep_from_object(moby,&push_dir,0x10001,0,1,0,vars->move.radius,2.0f,1.0f);
                    moby_fuse_linked_objects(moby,&position,g_linked_effect_records[0]+vars->home_cuboid*128+0x70,0,0);
                } else {vars->timer_2D8=math_random_int_range(10,20);}
            } else if(vec_distance_xy((&g_hero.motion),vars->home)>5.0f) {
                moby_set_flag_bit(moby,0);sweeper_bot_reset_delays(moby); vars->reaction.flags=0;vars->info.health=(float)vars->info.max_health;
                moby_set_state(moby,9,-1);
                moby->flags=(moby->flags&0xffbe)|0x1000;moby->collision=moby->pclass->collision;
                if(moby->next_seq)anim_start_blended(moby,0,0,0);
                push_dir.q=0;push_dir.f[2]=math_random_angle();position.q=(VecQuad)push_dir.q;
                moby_fuse_linked_objects(moby,vars->home,&position,0,0);
            }
        }
        break;
    case 9:
        if(!vars->has_noticed) {PlayMobySound(3,0,moby);vars->has_noticed=1;}
        position.q=0;position.f[0]=6.0f;position.f[3]=1.0f;
        transform_vector(&position,&position,g_linked_effect_records[0]+vars->home_cuboid*128);
        moby_l01_turn_toward_target(moby,&position);
        if(path_check_point_reached(moby)) {vars->move.area_path=vars->path;moby_set_state(moby,5,2);}
        break;
    }
    sweeper_bot_update_warning_light(moby);
}
