#include "enums/text_id_pal.h"
#include "names.h"
#include "structs/cuboid.h"
/* UpdateEndakoRespawningEnemy_pal, the PAL copy of UpdateEndakoRespawningEnemy: the same C, where frame counts become 5/6 of
   their value and the 0.1 vector scale becomes 0.12 for 50 Hz. */
#include "common.h"
#include "structs/collision.h"
#include "structs/camera.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "pvars/endako_respawning_enemy.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/audio.h"
#include "game/collision.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "enums/skill_point.h"


extern float g_sweeper_bot_speed_fast SDATA(D_L03_001B1BA4) __attribute__((sda));
extern float g_sweeper_bot_speed_slow SDATA(D_L03_001B1BA0) __attribute__((sda));
extern float g_sweeper_bot_idle_scale SDATA(D_L03_001B1B90) __attribute__((sda));
extern float g_sweeper_bot_turn_range SDATA(D_L03_001B1B98) __attribute__((sda));
extern float g_sweeper_bot_local_offset[4] SDATA(D_L03_001B1BB0) __attribute__((sda));
extern CameraSystem g_camera_l03;
extern Vec4 g_zero_vector_l03 NOT_SDA __attribute__((sda));
/* Two bounds of the spin-angle range, with an absolute view of its upper bound. */
extern float g_sweeper_bot_turn_range_abs[] __asm__("D_L03_001B1B98") __attribute__((sda));
extern int g_bot_hit_count;
extern int g_scene_trigger_flag_l03[] __attribute__((sda));
/* The 32 skill-point flags scanned by count_skill_points. */
extern u8 g_skill_points[32] __attribute__((sda));
/* The same path-table pointer is read absolutely and through GP. */
extern Cuboid *g_cuboids_l03[] __attribute__((sda));
extern u8 *g_linked_effect_records_gp SDATA(D_L03_001B2B0C) __attribute__((sda));
extern CollisionHit g_collision_hit_l03 NOT_SDA;
extern void sweeper_bot_update_core_pal(void *);
extern void moby_set_state(void *,int,int);
extern void anim_start_blended_pal(void *,int,int,int);
extern int moby_update_hit_reaction(void *,void *);
extern void part_spawn_explosion_with_sparks_pal(void *,void *,int,float,float);
extern void part_spawn_masked_debris_pal(void *,int,void *,float,float,float,float,int);
extern void msg_box_show_short_text_id_pal(int,int);
extern void SetDeathBits_pal(void *,int,int);
extern void DeleteMoby(void *);
extern int moby_turn_toward_target_l01_pal(void *,void *);
extern int moby_turn_to_yaw(void *,float);
extern int enemy_aim_toward_target_pal(void *,void *,int,float,float,float);
extern int moby_move_to_target_temp_limits_pal(void *,void *,int,float,float,float);
extern int coll_sweep_from_object(void *,void *,int,int,int,int,float,float,float);
extern void moby_switch(void *,int),sweeper_bot_reset_delays_pal(void *);
extern int moby_fuse_linked_objects(void *,void *,void *,int,int);
extern int path_check_point_reached(void *);
extern void sweeper_bot_update_warning_light_pal(void *);
/* Updates the actor's combat and movement states, including hiding and respawning. */
void UpdateEndakoRespawningEnemy_pal(Moby *moby) {
    EndakoRespawningEnemyVars *vars=moby->pvars;
    Vec4 a,b;
    float speed,scale,angle;
    int hit;
    sweeper_bot_update_core_pal(moby);
    speed=vars->is_fast ? g_sweeper_bot_speed_fast : g_sweeper_bot_speed_slow;
    scale=vars->is_fast ? 1.0f : g_sweeper_bot_idle_scale;
    switch(moby->behavior) {
    case ENDAKO_BOT_IS_CALM:
        if(vars->cuboid_index!=-1) {
            hit=IsPointInCuboid(g_camera_l03.pos,vars->cuboid_index);
            if(!hit) { moby->in_view=0; moby->flags|=MOBY_HIDDEN; return; }
            moby->in_view=1; moby->flags&=~MOBY_HIDDEN;
        }
        if(vars->aim.found!=1) {
            if(vars->was_hit) {
                moby_set_state(moby,ENDAKO_BOT_TURNS,ENDAKO_BOT_IS_ALERT);
                vars->was_hit=0;
                if(vars->idle_delay<250) vars->idle_delay=PAL_FRAMES(math_random_int_range(480,600));
            }
            break;
        }
        /* Fall through to the active-state transition. */
    case ENDAKO_BOT_IS_ALERT:
        if(vars->aim.found==1) {
            moby_set_state(moby,ENDAKO_BOT_AIMS,ENDAKO_BOT_FIGHTS);
            if(moby->next_seq) anim_start_blended_pal(moby,0,0,8);
        } else if(vec_distance_xy(moby->position,g_hero.motion.pos)>24.0f && vars->idle_delay==0) moby_set_state(moby,ENDAKO_BOT_WALKS,ENDAKO_BOT_IS_CALM);
        break;
    case ENDAKO_BOT_FIGHTS:
        if(moby_enters_behavior(moby)) { float upper=g_sweeper_bot_turn_range_abs[1]; vars->turn_side=math_random_signed_float_range(g_sweeper_bot_turn_range,upper)*DEG(1); }
        if(vars->aim.found!=1) {
            moby_set_state(moby,ENDAKO_BOT_TURNS,ENDAKO_BOT_IS_ALERT);
            if(moby->next_seq) anim_start_blended_pal(moby,0,0,8);
            vars->idle_delay=PAL_FRAMES(math_random_int_range(580,600));
        }
        break;
    case ENDAKO_BOT_WAS_HIT:
        hit=moby_update_hit_reaction(moby,&vars->reaction.fade.timer);
        if(hit&1) {
            matrix_mul_vec3(&a,g_sweeper_bot_local_offset,moby->rot_rows);
            FastVecAdd(&a,&a,moby->position);
            PlayMobySound(2,0,moby);
            part_spawn_explosion_with_sparks_pal(moby,&a,-1,0.333f,0.0f);
            FastVecSub(&b,moby->position,g_hero.motion.pos);
            b.f[2]=0;
            vec_scale_to_length(&b,&b,PAL_SPEED(0.1f));
            part_spawn_masked_debris_pal(moby,31,&g_zero_vector_l03,3.0f,6.0f,3.0f,6.0f,255);
            if(g_hero.state.current==HERO_STATE_RIDE) {
                g_bot_hit_count=g_bot_hit_count+1;
                if(g_bot_hit_count>=10 && !g_skill_points[SKILL_POINT_OPERATE_HEAVY_MACHINERY]) {
                    g_skill_points[SKILL_POINT_OPERATE_HEAVY_MACHINERY]=1; snd_play_from_global_bank(1,0,0); msg_box_show_short_text_id_pal(TEXT_YOU_GOT_A_SKILL_POINT,-1); g_scene_trigger_flag_l03[0]=1;
                }
            }
            SetDeathBits_pal(moby,0,3);
            if(vars->respawns) {
                moby_set_state(moby,ENDAKO_BOT_LANDS,ENDAKO_BOT_IS_BROKEN); moby->collision=0; moby->flags=(moby->flags|0x41)&0xefff;
            } else {DeleteMoby(moby);return;}
        } else if(hit&2) {
            if(vars->aim.found==1) moby_set_state(moby,ENDAKO_BOT_CHARGES,ENDAKO_BOT_FIGHTS);
            else {moby_set_state(moby,ENDAKO_BOT_TURNS,ENDAKO_BOT_IS_ALERT); vars->idle_delay=PAL_FRAMES(math_random_int_range(580,600));}
        }
        break;
    }
    switch(moby->state) {
    case ENDAKO_BOT_WALKS:
        if(moby->in_view && moby->state_time>8 && vec_distance_xy(moby->position,g_camera_l03.pos)<50.0f) {
            speed=math_random_float_range(2.0f,5.0f); angle=math_random_angle();
            vars->velocity_x=FastCos(angle)*speed;
            vars->velocity_y=FastSin(angle)*speed; vars->velocity_z=0;
            FastVecAdd(&vars->velocity_x,&vars->velocity_x,vars->home);
            a.q=*(VecQuad *)vars->home;
            path_clamp_move_to_area(&a,&vars->velocity_x,&vars->velocity_x,vars->path,1.5f);
            moby_set_state(moby,ENDAKO_BOT_WALKS_BACK,-1);
        }
        break;
    case ENDAKO_BOT_WALKS_BACK:
        if(moby_enters_state(moby)) vars->move.flags&=~0x10;
        if((moby_turn_toward_target_l01_pal(moby,&vars->velocity_x)&0x80)||moby->state_time>250) moby_set_state(moby,ENDAKO_BOT_WALKS,-1);
        break;
    case ENDAKO_BOT_TURNS:
        {
            float heading;
            if(g_hero.state.current==HERO_STATE_RIDE) {
                Moby *target=g_hero.ship_moby;
                heading=fast_arc_tan(target->position[0]-moby->position[0],target->position[1]-moby->position[1]);
            } else {
                heading=fast_arc_tan(g_hero.motion.pos[0]-moby->position[0],g_hero.motion.pos[1]-moby->position[1]);
            }
            moby_turn_to_yaw(moby,heading);
        }
        if(moby->state_time>8) moby_set_state(moby,ENDAKO_BOT_LOOKS_AROUND,-1);
        break;
    case ENDAKO_BOT_LOOKS_AROUND:
        if(moby_enters_state(moby)) {
            vars->move.flags|=0x10;
            speed=math_random_float_range(2.0f,5.0f); angle=math_random_angle();
            vars->velocity_x=FastCos(angle)*speed;
            vars->velocity_y=FastSin(angle)*speed; vars->velocity_z=0;
            FastVecAdd(&vars->velocity_x,&vars->velocity_x,vars->home);
            a.q=*(VecQuad *)vars->home;
            path_clamp_move_to_area(&a,&vars->velocity_x,&vars->velocity_x,vars->path,1.0f);
        }
        {
            float heading;
            if(g_hero.state.current==HERO_STATE_RIDE) {
                Moby *target=g_hero.ship_moby;
                heading=fast_arc_tan(target->position[0]-moby->position[0],target->position[1]-moby->position[1]);
            } else {
                heading=fast_arc_tan(g_hero.motion.pos[0]-moby->position[0],g_hero.motion.pos[1]-moby->position[1]);
            }
            moby_turn_to_yaw(moby,heading);
        }
        if((moby_turn_toward_target_l01_pal(moby,&vars->velocity_x)&0x80)||moby->state_time>250) moby_set_state(moby,ENDAKO_BOT_TURNS,-1);
        break;
    case ENDAKO_BOT_AIMS:
        if(moby_enters_state(moby)) PlayMobySound(5,0,moby);
        if(fast_dec_word_timer(&vars->timer_2E4) && vars->move.blocked_frames>50) {vars->timer_2E4=50; vars->turn_side=-vars->turn_side;}
        angle=fast_arc_tan(vars->aim.position[0]-moby->position[0],vars->aim.position[1]-moby->position[1]);
        moby_turn_to_yaw(moby,angle);
        enemy_aim_toward_target_pal(moby,vars->aim.position,16,vars->turn_side,-1.0f,-1.0f);
        if(moby->state_time>50 && vec_distance_xy(moby->position,g_hero.motion.pos)<scale*speed) {
            moby_set_state(moby,ENDAKO_BOT_CHARGES,-1);
            if(moby->next_seq!=1) anim_start_blended_pal(moby,1,0,8);
        }
        break;
    case ENDAKO_BOT_CHARGES: {
        if(moby->state_time>37) {
            moby_set_state(moby,ENDAKO_BOT_AIMS,-1); if(moby->next_seq) anim_start_blended_pal(moby,0,0,8);
        } else if(moby->state_time>8) {
            qcopy(&a,moby->position); a.f[2]+=0.25f;
            coll_sweep_from_object(moby,&a,0x4000001,0,1,0,speed*1.25f,(float)vars->info.damage,1.0f);
        }
        {
            float *target=(f32 *)vars->aim.position;
            angle=fast_arc_tan(vars->aim.position[0]-moby->position[0],vars->aim.position[1]-moby->position[1]); moby_turn_to_yaw(moby,angle);
            {
                float x=target[0];
                angle=fast_arc_tan(x-moby->position[0],vars->aim.position[1]-moby->position[1]);
                moby_move_to_target_temp_limits_pal(moby,target,16,angle,-1.0f,-1.0f);
            }
        }
        break;
    }
    case ENDAKO_BOT_LANDS:
        if(moby_is_switched_on(moby) && fast_dec_word_timer(&vars->timer_2D8)) {
            if(vars->home_cuboid!=-1) {
                qcopy(&a,g_linked_effect_records_gp+vars->home_cuboid*128+0x30);
                a.f[2]=coll_probe_ground_height_below(&a,0,0.5f); qcopy(&b,&a);
                b.f[2]+=vars->move.radius+0.1f;
                coll_test_point(&b,0,moby,vars->move.radius);
                if(!(u8 *)g_collision_hit_l03.moby || g_collision_hit_l03.moby->oclass!=MOBY_CLASS_MEGACORP_SWEEPER_BOT) {
                    moby_switch(moby,0); vars->move.area_path=-1; sweeper_bot_reset_delays_pal(moby);moby_set_state(moby,ENDAKO_BOT_LEAVES_START,-1);
                    moby->flags=(moby->flags&~(MOBY_HIDDEN | MOBY_NO_ANIM))|0x1000; moby->collision=moby->pclass->collision;
                    if(moby->next_seq)anim_start_blended_pal(moby,0,0,0);
                    vars->reaction.flags=0;
                    coll_sweep_from_object(moby,&b,0x10001,0,1,0,vars->move.radius,2.0f,1.0f);
                    moby_fuse_linked_objects(moby,&a,g_cuboids_l03[0][vars->home_cuboid].rotation,0,0);
                } else {vars->timer_2D8=PAL_FRAMES(math_random_int_range(10,20));}
            } else if(vec_distance_xy(g_hero.motion.pos,vars->home)>5.0f) {
                moby_switch(moby,0);sweeper_bot_reset_delays_pal(moby); vars->reaction.flags=0;vars->info.health=(float)vars->info.max_health;
                moby_set_state(moby,ENDAKO_BOT_LEAVES_START,-1);
                moby->flags=(moby->flags&~(MOBY_HIDDEN | MOBY_NO_ANIM))|0x1000;moby->collision=moby->pclass->collision;
                if(moby->next_seq)anim_start_blended_pal(moby,0,0,0);
                b.q=0;b.f[2]=math_random_angle();a.q=(VecQuad)b.q;
                moby_fuse_linked_objects(moby,vars->home,&a,0,0);
            }
        }
        break;
    case ENDAKO_BOT_LEAVES_START:
        if(!vars->has_noticed) {PlayMobySound(3,0,moby);vars->has_noticed=1;}
        a.q=0;a.f[0]=6.0f;a.f[3]=1.0f;
        transform_vector(&a,&a,&g_cuboids_l03[0][vars->home_cuboid]);
        moby_turn_toward_target_l01_pal(moby,&a);
        if(path_check_point_reached(moby)) {vars->move.area_path=vars->path;moby_set_state(moby,ENDAKO_BOT_AIMS,ENDAKO_BOT_FIGHTS);}
        break;
    }
    sweeper_bot_update_warning_light_pal(moby);
}
