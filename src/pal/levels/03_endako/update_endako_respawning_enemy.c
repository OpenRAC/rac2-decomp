/* func_PAL_L03_004211B8, the PAL copy of func_L03_0041BE50: the same C, where frame counts become 5/6 of
   their value and the 0.1 vector scale becomes 0.12 for 50 Hz. */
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
/* Two bounds of the spin-angle range, with an absolute view of its upper bound. */
extern float D_L03_001B1B98_abs[] __asm__("D_L03_001B1B98") __attribute__((sda));
extern int g_bot_hit_count;
extern int g_bot_hit_flag[] __attribute__((sda));
/* The 32 skill-point flags scanned by func_002B0E90. */
extern u8 g_item_enabled_flags[ITEM_SPIDERBOT_GLOVE] __attribute__((sda));
/* The same path-table pointer is read absolutely and through GP. */
extern u8 *g_linked_effect_records[] __attribute__((sda));
extern u8 *D_L03_001B2B0C_gp SDATA(D_L03_001B2B0C) __attribute__((sda));
extern u8 *g_collision_hit_result NOT_SDA;
extern void sweeper_bot_update_core_pal(void *);
extern int IsPointInCuboid(void *,int);
extern void moby_set_state(void *,int,int);
extern void anim_start_blended_pal(void *,int,int,int);
extern float vec_distance_xy(void *,void *);
extern int flag_set_second_pending(void *);
extern float math_random_signed_float_range(float,float);
extern int moby_dispatch_action_by_kind(void *,void *);
extern void matrix_mul_vec3(void *,void *,void *);
extern void FastVecAdd(void *,void *,void *);
extern int PlayMobySound(int,int,void *);
extern void part_spawn_explosion_with_sparks_pal(void *,void *,int,float,float);
extern void FastVecSub(void *,void *,void *);
extern void vec_scale_to_length(void *,void *,float);
extern void part_spawn_masked_debris_pal(void *,int,void *,float,float,float,float,int);
extern int snd_play_from_global_bank(int,int,void *);
extern void value_set_entry_by_index_pal(int,int);
extern void SetDeathBits_pal(void *,int,int);
extern void DeleteMoby(void *);
extern int math_random_int_range(int,int);
extern float math_random_float_range(float,float),math_random_angle(void),FastCos(float),FastSin(float);
extern void path_clamp_move_to_area(void *,void *,void *,int,float);
extern int flag_set_first_pending(void *),moby_l01_turn_toward_target_pal(void *,void *);
extern float fast_arc_tan(float,float);
extern int moby_start_effect_from_entry(void *,float);
extern int fast_dec_word_timer(void *),flag_is_third_pending_set(void *);
extern int enemy_aim_toward_target_pal(void *,void *,int,float,float,float);
extern int moby_move_to_target_temp_limits_pal(void *,void *,int,float,float,float);
extern int coll_sweep_from_object(void *,void *,int,int,int,int,float,float,float);
extern float coll_probe_ground_height_below(void *,int,float);
extern int coll_test_point(void *,int,void *,float);
extern void moby_set_flag_bit(void *,int),sweeper_bot_reset_delays_pal(void *);
extern int moby_fuse_linked_objects(void *,void *,void *,int,int);
extern void transform_vector(void *,void *,void *);
extern int path_check_point_reached(void *);
extern void sweeper_bot_update_warning_light_pal(void *);
/* Updates the actor's combat and movement states, including hiding and respawning. */
void UpdateEndakoRespawningEnemy_pal(Moby *moby) {
    EndakoRespawningEnemyVars *state=moby->pvars;
    Vec4 vec_a,vec_b;
    float speed,scale,angle;
    int hit;
    sweeper_bot_update_core_pal(moby);
    speed=state->is_fast ? g_sweeper_bot_speed_fast : g_sweeper_bot_speed_slow;
    scale=state->is_fast ? 1.0f : g_sweeper_bot_idle_scale;
    switch(moby->behavior) {
    case 0:
        if(state->cuboid_index!=-1) {
            hit=IsPointInCuboid(g_camera_pose_buffer,state->cuboid_index);
            if(!hit) { moby->in_view=0; moby->flags|=1; return; }
            moby->in_view=1; moby->flags&=0xfffe;
        }
        if(state->aim.found!=1) {
            if(state->was_hit) {
                moby_set_state(moby,3,1);
                state->was_hit=0;
                if(state->idle_delay<250) state->idle_delay=((s32)math_random_int_range(480,600)*5+2)/6;
            }
            break;
        }
        /* Fall through to the active-state transition. */
    case 1:
        if(state->aim.found==1) {
            moby_set_state(moby,5,2);
            if(moby->next_seq) anim_start_blended_pal(moby,0,0,8);
        } else if(vec_distance_xy(moby->position,(&g_hero.motion))>24.0f && state->idle_delay==0) moby_set_state(moby,1,0);
        break;
    case 2:
        if(flag_set_second_pending(moby)) { float upper=D_L03_001B1B98_abs[1]; state->turn_side=math_random_signed_float_range(g_sweeper_bot_turn_range,upper)*0.017453294f; }
        if(state->aim.found!=1) {
            moby_set_state(moby,3,1);
            if(moby->next_seq) anim_start_blended_pal(moby,0,0,8);
            state->idle_delay=((s32)math_random_int_range(580,600)*5+2)/6;
        }
        break;
    case 3:
        hit=moby_dispatch_action_by_kind(moby,&state->reaction.fade.timer);
        if(hit&1) {
            matrix_mul_vec3(&vec_a,g_sweeper_bot_local_offset,moby->rot_rows);
            FastVecAdd(&vec_a,&vec_a,moby->position);
            PlayMobySound(2,0,moby);
            part_spawn_explosion_with_sparks_pal(moby,&vec_a,-1,0.333f,0.0f);
            FastVecSub(&vec_b,moby->position,(&g_hero.motion));
            vec_b.f[2]=0;
            vec_scale_to_length(&vec_b,&vec_b,0.120000005f);
            part_spawn_masked_debris_pal(moby,31,g_effect_descriptor_default,3.0f,6.0f,3.0f,6.0f,255);
            if(g_hero.state.current==HERO_STATE_RIDE) {
                g_bot_hit_count=g_bot_hit_count+1;
                if(g_bot_hit_count>=10 && !g_item_enabled_flags[ITEM_PLASMA_COIL]) {
                    g_item_enabled_flags[ITEM_PLASMA_COIL]=1; snd_play_from_global_bank(1,0,0); value_set_entry_by_index_pal(0x1233,-1); g_bot_hit_flag[0]=1;
                }
            }
            SetDeathBits_pal(moby,0,3);
            if(state->respawns) {
                moby_set_state(moby,8,4); moby->collision=0; moby->flags=(moby->flags|0x41)&0xefff;
            } else {DeleteMoby(moby);return;}
        } else if(hit&2) {
            if(state->aim.found==1) moby_set_state(moby,6,2);
            else {moby_set_state(moby,3,1); state->idle_delay=((s32)math_random_int_range(580,600)*5+2)/6;}
        }
        break;
    }
    switch(moby->state) {
    case 1:
        if(moby->in_view && moby->state_time>8 && vec_distance_xy(moby->position,g_camera_pose_buffer)<50.0f) {
            speed=math_random_float_range(2.0f,5.0f); angle=math_random_angle();
            state->velocity_x=FastCos(angle)*speed;
            state->velocity_y=FastSin(angle)*speed; state->velocity_z=0;
            FastVecAdd(&state->velocity_x,&state->velocity_x,state->home);
            vec_a.q=*(VecQuad *)state->home;
            path_clamp_move_to_area(&vec_a,&state->velocity_x,&state->velocity_x,state->path,1.5f);
            moby_set_state(moby,2,-1);
        }
        break;
    case 2:
        if(flag_set_first_pending(moby)) state->move.flags&=~0x10;
        if((moby_l01_turn_toward_target_pal(moby,&state->velocity_x)&0x80)||moby->state_time>250) moby_set_state(moby,1,-1);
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
        if(moby->state_time>8) moby_set_state(moby,4,-1);
        break;
    case 4:
        if(flag_set_first_pending(moby)) {
            state->move.flags|=0x10;
            speed=math_random_float_range(2.0f,5.0f); angle=math_random_angle();
            state->velocity_x=FastCos(angle)*speed;
            state->velocity_y=FastSin(angle)*speed; state->velocity_z=0;
            FastVecAdd(&state->velocity_x,&state->velocity_x,state->home);
            vec_a.q=*(VecQuad *)state->home;
            path_clamp_move_to_area(&vec_a,&state->velocity_x,&state->velocity_x,state->path,1.0f);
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
        if((moby_l01_turn_toward_target_pal(moby,&state->velocity_x)&0x80)||moby->state_time>250) moby_set_state(moby,3,-1);
        break;
    case 5:
        if(flag_set_first_pending(moby)) PlayMobySound(5,0,moby);
        if(fast_dec_word_timer(&state->timer_2E4) && state->move.blocked_frames>50) {state->timer_2E4=50; state->turn_side=-state->turn_side;}
        angle=fast_arc_tan(state->aim.position[0]-moby->position[0],state->aim.position[1]-moby->position[1]);
        moby_start_effect_from_entry(moby,angle);
        enemy_aim_toward_target_pal(moby,state->aim.position,16,state->turn_side,-1.0f,-1.0f);
        if(moby->state_time>50 && vec_distance_xy(moby->position,(&g_hero.motion))<scale*speed) {
            moby_set_state(moby,6,-1);
            if(moby->next_seq!=1) anim_start_blended_pal(moby,1,0,8);
        }
        break;
    case 6: {
        if(moby->state_time>37) {
            moby_set_state(moby,5,-1); if(moby->next_seq) anim_start_blended_pal(moby,0,0,8);
        } else if(moby->state_time>8) {
            qcopy(&vec_a,moby->position); vec_a.f[2]+=0.25f;
            coll_sweep_from_object(moby,&vec_a,0x4000001,0,1,0,speed*1.25f,(float)state->info.damage,1.0f);
        }
        {
            float *target=(f32 *)state->aim.position;
            angle=fast_arc_tan(state->aim.position[0]-moby->position[0],state->aim.position[1]-moby->position[1]); moby_start_effect_from_entry(moby,angle);
            {
                float x=target[0];
                angle=fast_arc_tan(x-moby->position[0],state->aim.position[1]-moby->position[1]);
                moby_move_to_target_temp_limits_pal(moby,target,16,angle,-1.0f,-1.0f);
            }
        }
        break;
    }
    case 8:
        if(flag_is_third_pending_set(moby) && fast_dec_word_timer(&state->timer_2D8)) {
            if(state->home_cuboid!=-1) {
                qcopy(&vec_a,D_L03_001B2B0C_gp+state->home_cuboid*128+0x30);
                vec_a.f[2]=coll_probe_ground_height_below(&vec_a,0,0.5f); qcopy(&vec_b,&vec_a);
                vec_b.f[2]+=state->move.radius+0.1f;
                coll_test_point(&vec_b,0,moby,state->move.radius);
                if(!g_collision_hit_result || *(s16 *)((u8 *)g_collision_hit_result + 0xaa)!=MOBY_CLASS_MEGACORP_SWEEPER_BOT) {
                    moby_set_flag_bit(moby,0); state->move.area_path=-1; sweeper_bot_reset_delays_pal(moby);moby_set_state(moby,9,-1);
                    moby->flags=(moby->flags&0xffbe)|0x1000; moby->collision=moby->pclass->collision;
                    if(moby->next_seq)anim_start_blended_pal(moby,0,0,0);
                    state->reaction.flags=0;
                    coll_sweep_from_object(moby,&vec_b,0x10001,0,1,0,state->move.radius,2.0f,1.0f);
                    moby_fuse_linked_objects(moby,&vec_a,g_linked_effect_records[0]+state->home_cuboid*128+0x70,0,0);
                } else {state->timer_2D8=((s32)math_random_int_range(10,20)*5+2)/6;}
            } else if(vec_distance_xy((&g_hero.motion),state->home)>5.0f) {
                moby_set_flag_bit(moby,0);sweeper_bot_reset_delays_pal(moby); state->reaction.flags=0;state->info.health=(float)state->info.max_health;
                moby_set_state(moby,9,-1);
                moby->flags=(moby->flags&0xffbe)|0x1000;moby->collision=moby->pclass->collision;
                if(moby->next_seq)anim_start_blended_pal(moby,0,0,0);
                vec_b.q=0;vec_b.f[2]=math_random_angle();vec_a.q=(VecQuad)vec_b.q;
                moby_fuse_linked_objects(moby,state->home,&vec_a,0,0);
            }
        }
        break;
    case 9:
        if(!state->has_noticed) {PlayMobySound(3,0,moby);state->has_noticed=1;}
        vec_a.q=0;vec_a.f[0]=6.0f;vec_a.f[3]=1.0f;
        transform_vector(&vec_a,&vec_a,g_linked_effect_records[0]+state->home_cuboid*128);
        moby_l01_turn_toward_target_pal(moby,&vec_a);
        if(path_check_point_reached(moby)) {state->move.area_path=state->path;moby_set_state(moby,5,2);}
        break;
    }
    sweeper_bot_update_warning_light_pal(moby);
}
