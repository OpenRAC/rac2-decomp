#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"
#include "pvars/hopping_enemy.h"
#include "structs/hero.h"
extern float g_hopping_enemy_hop_rate __attribute__((sda));
extern float g_hopping_enemy_alt_hop_rate __attribute__((sda));
extern float g_hopping_enemy_random_range[] __attribute__((sda));
extern float D_L12_001B21C8_gp[] SDATA(D_L12_001B21C8);
extern int g_frame_l12_counter[] __attribute__((sda));
extern void hopping_enemy_init_react(void *);
extern int flag_set_second_pending(void *);
extern int flag_set_first_pending(void *);
extern void moby_set_controller_speed_limits(void *,float,float,float,float);
extern int math_random_int_range(int,int);
extern int math_random_int_below(int);
extern int FastDecTimer(void *);
extern void moby_set_state(void *,int,int);
extern void anim_start_blended(void *,int,int,int);
extern int moby_dispatch_action_by_kind(void *,void *);
extern void hopping_enemy_play_death_blast(void *);
extern int coll_point_inside_region(void *,int);
extern void vec_clear_128(void *);
extern float FastVecDot(void *,void *);
extern float fast_vec_dist(void *,void *);
extern float vec_distance_xy(void *,void *);
extern float math_random_angle(void);
extern float math_random_float_range(float,float);
extern float FastCos(float);
extern float FastSin(float);
extern void FastVecAdd(void *,void *,void *);
extern void path_clamp_move_to_area(void *,void *,void *,int,float);
extern int moby_step_shared_movement(void *,void *,int);
extern int moby_check_target_point_from_offset(void *,void *);
extern int moby_count_group_side_from_object(void *,int,int);
extern void moby_turn_toward_target_limited(void *);
extern float fast_arc_tan(float,float);
extern int moby_start_effect_from_entry(void *,float);
extern int math_is_value_within_step_us2(void *,float);
extern int coll_test_hit_at_bone(void *,int,int,int,int,int,float,float,float);
extern int coll_sweep_from_object(void *,void *,int,int,int,int,float,float,float);
extern void vec_scale_to_length(void *,void *,float);
extern void part_spawn_falling_puff(void *);
extern void hopping_enemy_tick_timers(void *);
extern void pulsing_group_update(void *);

/* Updates a hopping enemy: idles, hops towards the hero and reacts to hits, depending on its state (v2.00 copy). */
void hopping_enemy_update_us2(Moby *moby) {
    HoppingEnemyVars *vars = moby->pvars;
    /* The aligned local preserves the old position or a temporary vector. */
    typedef int Quad __attribute__((mode(TI)));
    Quad vec;
    int flags;
    float angle, speed;
    hopping_enemy_init_react(moby);
    switch (moby->behavior) {
    case HOPPING_ENEMY_IS_CALM:
        if (flag_set_second_pending(moby)) {
            moby_set_controller_speed_limits(moby,0.005f,0.06666667f,0.006981317885220051f,0.4188791f);
            vars->move.anim_base_speed=g_hopping_enemy_alt_hop_rate*0.016666668f;
            vars->move.braking=0.006666667f;
            vars->move.arrive_distance=0.5f;
            vars->react_timer=math_random_int_range(0,30);
        }
        if (vars->sees_hero==1 && FastDecTimer(&vars->react_timer)) {
            if (math_random_int_below(3)) moby_set_state(moby,HOPPING_ENEMY_CHASES,HOPPING_ENEMY_FIGHTS);
            else moby_set_state(moby,HOPPING_ENEMY_NOTICES,HOPPING_ENEMY_FIGHTS);
        } else if (vars->is_alert) {
            if (math_random_int_below(2)) moby_set_state(moby,HOPPING_ENEMY_LOOKS_LONGER,HOPPING_ENEMY_IS_ALERT);
            else moby_set_state(moby,HOPPING_ENEMY_LOOKS,HOPPING_ENEMY_IS_ALERT);
            vars->is_alert=0;
            if (vars->alert_timer<300) vars->alert_timer=math_random_int_range(480,600);
        }
        break;
    case HOPPING_ENEMY_IS_ALERT:
        if (flag_set_second_pending(moby)) {
            moby_set_controller_speed_limits(moby,0.005f,0.06666667f,0.017453294f,1.0471977f);
            vars->move.anim_base_speed=g_hopping_enemy_hop_rate*0.016666668f;
            vars->move.arrive_distance=0.05f;
        }
        if (vars->sees_hero==1) moby_set_state(moby,HOPPING_ENEMY_CHASES,HOPPING_ENEMY_FIGHTS);
        else if (vars->alert_timer==0) moby_set_state(moby,HOPPING_ENEMY_STANDS,HOPPING_ENEMY_IS_CALM);
        break;
    case HOPPING_ENEMY_FIGHTS:
        if (flag_set_second_pending(moby)) {
            moby_set_controller_speed_limits(moby,0.005f,0.06666667f,0.017453294f,1.0471977f);
            vars->move.anim_base_speed=g_hopping_enemy_hop_rate*0.016666668f;
            vars->move.braking=0.006666667f;
            vars->move.arrive_distance=0.05f;
            vars->react_timer=math_random_int_range(0,30);
        }
        if (vars->sees_hero!=1 && FastDecTimer(&vars->react_timer)) {
            moby_set_state(moby,HOPPING_ENEMY_CHOOSES,HOPPING_ENEMY_IS_ALERT);
            vars->alert_timer=math_random_int_range(580,600);
        }
        break;
    case HOPPING_ENEMY_IS_HIT:
        vec=*(Quad *)moby->position;
        flags=moby_dispatch_action_by_kind(moby,&vars->reaction);
        if (flags&1) hopping_enemy_play_death_blast(moby);
        else if (!coll_point_inside_region(moby->position,vars->area)) {
            qcopy(moby->position,&vec);
            vec_clear_128(vars->reaction.velocity);
        } else if (flags&2) {
            if (vars->sees_hero==1) moby_set_state(moby,HOPPING_ENEMY_CHASES,HOPPING_ENEMY_FIGHTS);
            else {
                moby_set_state(moby,HOPPING_ENEMY_CHOOSES,HOPPING_ENEMY_IS_ALERT);
                vars->alert_timer=math_random_int_range(580,600);
            }
        }
        break;
    }
    switch (moby->state) {
    case HOPPING_ENEMY_STANDS:
        if (!moby->in_view) break;
        if (flag_set_first_pending(moby)) {
            int choice=!math_random_int_below(4);
            if (moby->next_seq!=choice) anim_start_blended(moby,choice,0,10);
            vars->idle_timer=math_random_int_range(60,120);
        }
        if (moby->next_seq==1) {
            if (moby->anim_flags&2) anim_start_blended(moby,0,0,20);
        } else if (vars->idle_timer==0) {
            if (!vars->on_sphere || FastVecDot(vars->up,g_hero.gravity_dir)>0.8f) moby_set_state(moby,HOPPING_ENEMY_STROLLS,-1);
        }
        break;
    case HOPPING_ENEMY_STROLLS:
        if (flag_set_first_pending(moby)) {
            if (moby->next_seq!=6) anim_start_blended(moby,6,0,20);
            angle=math_random_angle(); speed=math_random_float_range(2,5);
            vars->goal[0]=FastCos(angle)*speed;
            vars->goal[1]=FastSin(angle)*speed;
            vars->goal[2]=0;
            FastVecAdd(vars->goal,vars->goal,vars->home);
            if (vars->area_path!=-1) {
                vec=*(Quad *)vars->home;
                path_clamp_move_to_area(&vec,vars->goal,vars->goal,vars->area_path,1.5f);
            }
        }
        moby_step_shared_movement(moby,vars->goal,0);
        if (moby->state_time>30 && (vars->move.target_distance<=0.5f || moby->state_time>180)) moby_set_state(moby,HOPPING_ENEMY_STANDS,-1);
        break;
    case HOPPING_ENEMY_CHOOSES:
        if (flag_set_first_pending(moby)) {
            if (moby->next_seq!=math_random_int_below(2)+4) anim_start_blended(moby,math_random_int_below(2)+4,0,10);
        }
        if (fast_vec_dist(moby->position,g_hero.motion.pos)<D_L12_001B21C8_gp[0]) moby_set_state(moby,HOPPING_ENEMY_BACKS_OFF,-1);
        else if (moby->anim_flags&2) {
            switch (math_random_int_below(3)) {
            case 0:moby_set_state(moby,HOPPING_ENEMY_LOOKS,-1);break;
            case 1:moby_set_state(moby,HOPPING_ENEMY_LOOKS_LONGER,-1);break;
            case 2:moby_set_state(moby,HOPPING_ENEMY_HOPS_AWAY,-1);break;
            }
        }
        break;
    case HOPPING_ENEMY_LOOKS:
        if (flag_set_first_pending(moby)) {
            if (moby->next_seq!=math_random_int_below(2)+2) anim_start_blended(moby,math_random_int_below(2)+2,0,10);
        }
        moby_check_target_point_from_offset(moby,&vars->aim);
        if (moby->anim_flags&2) moby_set_state(moby,HOPPING_ENEMY_CHOOSES,-1);
        break;
    case HOPPING_ENEMY_LOOKS_LONGER:
        if (flag_set_first_pending(moby) && moby->next_seq!=12) anim_start_blended(moby,12,0,10);
        moby_check_target_point_from_offset(moby,&vars->aim);
        if (moby->anim_flags&2) moby_set_state(moby,HOPPING_ENEMY_CHOOSES,-1);
        break;
    case HOPPING_ENEMY_BACKS_OFF:
        if (flag_set_first_pending(moby)) {
            if (moby->next_seq!=6) anim_start_blended(moby,6,0,10);
            vars->hop_distance=math_random_float_range(D_L12_001B21C8_gp[0],g_hopping_enemy_random_range[1])+0.5f;
        }
        if ((moby_step_shared_movement(moby,vars->home,0)&128) || vec_distance_xy(moby->position,g_hero.motion.pos)>vars->hop_distance) {
            if (math_random_int_below(2)) moby_set_state(moby,HOPPING_ENEMY_LOOKS,-1);
            else moby_set_state(moby,HOPPING_ENEMY_LOOKS_LONGER,-1);
        }
        break;
    case HOPPING_ENEMY_HOPS_AWAY:
        if (flag_set_first_pending(moby)) {
            if (moby->next_seq!=6) anim_start_blended(moby,6,0,20);
            angle=math_random_angle(); speed=math_random_float_range(2,5);
            vars->goal[0]=FastCos(angle)*speed;
            vars->goal[1]=FastSin(angle)*speed;
            vars->goal[2]=0;
            FastVecAdd(vars->goal,vars->goal,vars->home);
            if (vars->area_path!=-1) {
                vec=*(Quad *)vars->home;
                path_clamp_move_to_area(&vec,vars->goal,vars->goal,vars->area_path,1.5f);
            }
        }
        moby_step_shared_movement(moby,vars->goal,0);
        if (moby->state_time>30 && (vars->move.target_distance<=0.5f || moby->state_time>180)) moby_set_state(moby,HOPPING_ENEMY_CHOOSES,-1);
        break;
    case HOPPING_ENEMY_NOTICES:
        if (flag_set_first_pending(moby)) {
            if (moby->next_seq!=math_random_int_below(2)+2) anim_start_blended(moby,math_random_int_below(2)+2,0,10);
        }
        if (moby->anim_flags&2) moby_set_state(moby,HOPPING_ENEMY_CHASES,-1);
        break;
    case HOPPING_ENEMY_CHASES:
        if (flag_set_first_pending(moby) && moby->next_seq!=6) anim_start_blended(moby,6,0,5);
        if (!(moby->state_time&3)) vars->side=(float)moby_count_group_side_from_object(moby,(int)g_hero.moby,-1)*0.087266475f;
        moby_step_shared_movement(moby,&vars->aim,1);
        moby_turn_toward_target_limited(moby);
        if (vars->move.target_distance<=1.25f) moby_set_state(moby,HOPPING_ENEMY_BITES,-1);
        break;
    case HOPPING_ENEMY_BITES:
        if (flag_set_first_pending(moby)) {
            vars->hero_yaw=fast_arc_tan(vars->aim.position[0]-moby->position[0],vars->aim.position[1]-moby->position[1]);
            if (moby->next_seq!=8) anim_start_blended(moby,8,2,10);
        }
        moby_start_effect_from_entry(moby,vars->hero_yaw);
        if (math_is_value_within_step_us2(moby,13.0f)) coll_test_hit_at_bone(moby,1,0x4000001,0,1,0,0.75f,(float)vars->info.damage,1.0f);
        if (moby->anim_flags&2) moby_set_state(moby,HOPPING_ENEMY_CHASES,-1);
        break;
    case HOPPING_ENEMY_KNOCKED:
        if (flag_set_first_pending(moby)) {
            if (moby->next_seq!=10) anim_start_blended(moby,10,0,5);
            vars->move.last_frame=g_frame_l12_counter[0];
        }
        vec_scale_to_length(&vec,vars->move.velocity,1.0f);
        moby_step_shared_movement(moby,&vec,0);
        part_spawn_falling_puff(moby);
        coll_sweep_from_object(moby,moby->position,0x4000000,0,1,0,0.6f,(float)vars->info.damage,1.0f);
        if (vars->move.ground_height>=moby->position[2]) {
            if (vars->sees_hero==1) moby_set_state(moby,HOPPING_ENEMY_NOTICES,HOPPING_ENEMY_FIGHTS);
            else moby_set_state(moby,HOPPING_ENEMY_STROLLS,HOPPING_ENEMY_IS_CALM);
            vars->move.flags&=~0x11;
        }
        break;
    case HOPPING_ENEMY_EXPLODES: hopping_enemy_play_death_blast(moby); break;
    }
    hopping_enemy_tick_timers(moby);
    if (moby->in_view) pulsing_group_update(moby);
}
