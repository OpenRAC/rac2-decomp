#include "names.h"
/* guard_update_l14_pal, the PAL copy of guard_update_l14: the same C, with the rates and speeds
 * rescaled for 50 Hz and the random timers written with the 5/6 scale. */
#include "common.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "pvars/aranos_prison_guard.h"

extern float g_guard_frame_scale __attribute__((sda));
extern float g_guard_alt_frame_scale __attribute__((sda));
/* A float pair (lower, upper), read through two address forms as in hopping_enemy_update. */
extern float g_guard_random_range[] __attribute__((sda));
extern float g_guard_random_range_gp[] SDATA(D_L14_001B18B8);
extern int g_level_frame_count_l14[] __attribute__((sda));
extern void guard_update_common_pal(void *);
extern void anim_start_blended_pal(void *,int,int,int);
extern void moby_explode_and_remove_l02_pal(void *);
extern int moby_run_entry_hook_by_mode_pal(void *,void *,int);
extern int math_is_value_within_step_pal(void *,float);
extern int coll_test_hit_at_bone(void *,int,float,float,int,float,int,int,int);
extern int coll_sweep_from_object(void *,void *,float,float,int,float,int,int,int);
extern void part_spawn_falling_puff_pal(void *);
extern void moby_reset_turn_place_pal(void *);
extern void group_marker_update_pulse_pal(void *);

/* Guard enemy update (PAL: rates and timers rescaled for 50 Hz): runs the common guard logic, picks idle, wander, chase, aim, shoot and flee behaviours by state, and keeps the group marker pulsing. */
void guard_update_l14_pal(Moby *moby) {
    AranosPrisonGuardVars *vars = (AranosPrisonGuardVars *)moby->pvars;
    VecQuad vec;
    int flags;
    float angle, speed;
    guard_update_common_pal(moby);
    switch (moby->behavior) {
    case PRISON_GUARD_IS_CALM:
        if (flag_set_second_pending(moby)) {
            moby_set_controller_speed_limits(moby,PAL_ACCEL(0.005f),PAL_SPEED(PER_SEC(4)),PAL_ACCEL(DEG(0.4f)),PAL_SPEED(PER_SEC(DEG(1440))));
            vars->move.anim_base_speed=g_guard_alt_frame_scale*PAL_SPEED(PER_SEC(1));
            vars->move.braking=PAL_ACCEL(0.006666667f);
            vars->move.arrive_distance=0.5f;
            vars->timer=PAL_FRAMES(math_random_int_range(0,30));
        }
        if (vars->sees_target==1 && FastDecTimer(&vars->timer)) {
            if (math_random_int_below(3)) moby_set_state(moby,PRISON_GUARD_CHASES,PRISON_GUARD_FIGHTS);
            else moby_set_state(moby,PRISON_GUARD_NOTICES,PRISON_GUARD_FIGHTS);
        } else if (vars->was_hit) {
            if (math_random_int_below(2)) moby_set_state(moby,PRISON_GUARD_TURNS_AROUND,PRISON_GUARD_IS_ALERT);
            else moby_set_state(moby,PRISON_GUARD_LOOKS_AROUND,PRISON_GUARD_IS_ALERT);
            vars->was_hit=0;
            if (vars->call_delay<250) vars->call_delay=PAL_FRAMES(math_random_int_range(480,600));
        }
        break;
    case PRISON_GUARD_IS_ALERT:
        if (flag_set_second_pending(moby)) {
            moby_set_controller_speed_limits(moby,PAL_ACCEL(0.005f),PAL_SPEED(PER_SEC(4)),PAL_ACCEL(DEG(1)),PAL_SPEED(DEG(60)));
            vars->move.anim_base_speed=g_guard_frame_scale*PAL_SPEED(PER_SEC(1));
            vars->move.arrive_distance=0.05f;
        }
        if (vars->sees_target==1) moby_set_state(moby,PRISON_GUARD_CHASES,PRISON_GUARD_FIGHTS);
        else if (vars->call_delay==0) moby_set_state(moby,PRISON_GUARD_STANDS,PRISON_GUARD_IS_CALM);
        break;
    case PRISON_GUARD_FIGHTS:
        if (flag_set_second_pending(moby)) {
            moby_set_controller_speed_limits(moby,PAL_ACCEL(0.005f),PAL_SPEED(PER_SEC(4)),PAL_ACCEL(DEG(1)),PAL_SPEED(DEG(60)));
            vars->move.anim_base_speed=g_guard_frame_scale*PAL_SPEED(PER_SEC(1));
            vars->move.braking=PAL_ACCEL(0.006666667f);
            vars->move.arrive_distance=0.05f;
            vars->timer=PAL_FRAMES(math_random_int_range(0,30));
        }
        if (vars->sees_target!=1 && FastDecTimer(&vars->timer)) {
            moby_set_state(moby,PRISON_GUARD_PICKS_NEXT,PRISON_GUARD_IS_ALERT);
            vars->call_delay=PAL_FRAMES(math_random_int_range(580,600));
        }
        break;
    case PRISON_GUARD_WAS_HIT:
        flags=moby_dispatch_action_by_kind(moby,&vars->reaction);
        if (flags&1) moby_explode_and_remove_l02_pal(moby);
        else if (flags&2) {
            if (vars->sees_target==1) moby_set_state(moby,PRISON_GUARD_CHASES,PRISON_GUARD_FIGHTS);
            else {
                moby_set_state(moby,PRISON_GUARD_PICKS_NEXT,PRISON_GUARD_IS_ALERT);
                vars->call_delay=PAL_FRAMES(math_random_int_range(580,600));
            }
        }
        break;
    }
    switch (moby->state) {
    case PRISON_GUARD_STANDS:
        if (!moby->in_view) break;
        if (flag_set_first_pending(moby)) {
            int choice=!math_random_int_below(4);
            if (moby->next_seq!=choice) anim_start_blended_pal(moby,choice,0,8);
            vars->idle_frames=PAL_FRAMES(math_random_int_range(60,120));
        }
        if (moby->next_seq==1) {
            if (moby->anim_flags&2) anim_start_blended_pal(moby,0,0,PAL_FRAMES(20));
        } else if (vars->idle_frames==0) {
            if (!vars->walks_on_ship || FastVecDot(vars->up,g_hero.gravity_dir)>0.8f) moby_set_state(moby,PRISON_GUARD_WANDERS,-1);
        }
        break;
    case PRISON_GUARD_WANDERS:
        if (flag_set_first_pending(moby)) {
            if (moby->next_seq!=6) anim_start_blended_pal(moby,6,0,PAL_FRAMES(20));
            angle=math_random_angle(); speed=math_random_float_range(2,5);
            vars->step_target[0]=FastCos(angle)*speed;
            vars->step_target[1]=FastSin(angle)*speed;
            vars->step_target[2]=0.0f;
            FastVecAdd(vars->step_target,vars->step_target,vars->home);
            if (*(int *)&vars->path!=-1) {
                vec=*(VecQuad *)vars->home;
                path_clamp_move_to_area(&vec,vars->step_target,vars->step_target,*(int *)&vars->path,1.5f);
            }
        }
        moby_run_entry_hook_by_mode_pal(moby,vars->step_target,0);
        if (moby->state_time>PAL_FRAMES(30) && (vars->move.target_distance<=0.5f || moby->state_time>PAL_FRAMES(180))) moby_set_state(moby,PRISON_GUARD_STANDS,-1);
        break;
    case PRISON_GUARD_PICKS_NEXT:
        if (flag_set_first_pending(moby)) {
            if (moby->next_seq!=math_random_int_below(2)+4) anim_start_blended_pal(moby,math_random_int_below(2)+4,0,PAL_FRAMES(10));
        }
        if (fast_vec_dist(moby->position,g_hero.motion.pos)<g_guard_random_range_gp[0]) moby_set_state(moby,PRISON_GUARD_BACKS_AWAY,-1);
        else if (moby->anim_flags&2) {
            switch (math_random_int_below(3)) {
            case 0:moby_set_state(moby,PRISON_GUARD_LOOKS_AROUND,-1);break;
            case 1:moby_set_state(moby,PRISON_GUARD_TURNS_AROUND,-1);break;
            case 2:moby_set_state(moby,PRISON_GUARD_WANDERS_ALERT,-1);break;
            }
        }
        break;
    case PRISON_GUARD_LOOKS_AROUND:
        if (flag_set_first_pending(moby)) {
            if (moby->next_seq!=math_random_int_below(2)+2) anim_start_blended_pal(moby,math_random_int_below(2)+2,0,PAL_FRAMES(10));
        }
        moby_check_target_point_from_offset(moby,vars->aim.position);
        if (moby->anim_flags&2) moby_set_state(moby,PRISON_GUARD_PICKS_NEXT,-1);
        break;
    case PRISON_GUARD_TURNS_AROUND:
        if (flag_set_first_pending(moby) && moby->next_seq!=12) anim_start_blended_pal(moby,12,0,8);
        moby_check_target_point_from_offset(moby,vars->aim.position);
        if (moby->anim_flags&2) moby_set_state(moby,PRISON_GUARD_PICKS_NEXT,-1);
        break;
    case PRISON_GUARD_BACKS_AWAY:
        if (flag_set_first_pending(moby)) {
            if (moby->next_seq!=6) anim_start_blended_pal(moby,6,0,PAL_FRAMES(10));
            vars->chase_range=math_random_float_range(g_guard_random_range_gp[0],g_guard_random_range[1])+0.5f;
        }
        if ((moby_run_entry_hook_by_mode_pal(moby,vars->home,0)&128) || vec_distance_xy(moby->position,g_hero.motion.pos)>vars->chase_range) {
            if (math_random_int_below(2)) moby_set_state(moby,PRISON_GUARD_LOOKS_AROUND,-1);
            else moby_set_state(moby,PRISON_GUARD_TURNS_AROUND,-1);
        }
        break;
    case PRISON_GUARD_WANDERS_ALERT:
        if (flag_set_first_pending(moby)) {
            if (moby->next_seq!=6) anim_start_blended_pal(moby,6,0,PAL_FRAMES(20));
            angle=math_random_angle(); speed=math_random_float_range(2,5);
            vars->step_target[0]=FastCos(angle)*speed;
            vars->step_target[1]=FastSin(angle)*speed;
            vars->step_target[2]=0.0f;
            FastVecAdd(vars->step_target,vars->step_target,vars->home);
            if (vars->path!=-1) {
                vec=*(VecQuad *)vars->home;
                path_clamp_move_to_area(&vec,vars->step_target,vars->step_target,vars->path,1.5f);
            }
        }
        moby_run_entry_hook_by_mode_pal(moby,vars->step_target,0);
        if (moby->state_time>PAL_FRAMES(30) && (vars->move.target_distance<=0.5f || moby->state_time>PAL_FRAMES(180))) moby_set_state(moby,PRISON_GUARD_PICKS_NEXT,-1);
        break;
    case PRISON_GUARD_NOTICES:
        if (flag_set_first_pending(moby)) {
            if (moby->next_seq!=math_random_int_below(2)+2) anim_start_blended_pal(moby,math_random_int_below(2)+2,0,PAL_FRAMES(10));
        }
        if (moby->anim_flags&2) moby_set_state(moby,PRISON_GUARD_CHASES,-1);
        break;
    case PRISON_GUARD_CHASES:
        if (flag_set_first_pending(moby) && moby->next_seq!=6) anim_start_blended_pal(moby,6,0,4);
        if (!(moby->state_time&3)) vars->side_angle=(float)moby_count_group_side_from_object(moby,g_hero.moby,-1)*DEG(5);
        moby_run_entry_hook_by_mode_pal(moby,vars->aim.position,1);
        turret_clamp_aim_yaw_pitch(moby);
        if (vars->move.target_distance<=1.25f) moby_set_state(moby,PRISON_GUARD_HITS,-1);
        break;
    case PRISON_GUARD_HITS:
        if (flag_set_first_pending(moby)) {
            vars->attack_angle=fast_arc_tan(vars->aim.position[0]-moby->position[0],vars->aim.position[1]-moby->position[1]);
            if (moby->next_seq!=8) anim_start_blended_pal(moby,8,2,PAL_FRAMES(10));
        }
        moby_start_effect_from_entry(moby,vars->attack_angle);
        if (math_is_value_within_step_pal(moby,13.0f)) {
            Moby *target=vars->aim.moby;
            int play=1;
            if (target && target->oclass==MOBY_CLASS_GADGEBOT && moby->state_time<=49) play=0;
            if (play) coll_test_hit_at_bone(moby,1,0.75f,1.0f,0x4000001,1.0f,0,1,0);
        }
        if ((moby->anim_flags&2) && vec_distance_xy(moby->position,vars->aim.position)>1.25f) moby_set_state(moby,PRISON_GUARD_CHASES,-1);
        break;
    case 14:
        if (flag_set_first_pending(moby)) {
            if (moby->next_seq!=10) anim_start_blended_pal(moby,10,0,5);
            vars->move.last_frame=g_level_frame_count_l14[0];
        }
        vec_scale_to_length(&vec,vars->move.velocity,1.0f);
        moby_run_entry_hook_by_mode_pal(moby,&vec,0);
        part_spawn_falling_puff_pal(moby);
        coll_sweep_from_object(moby, moby->position, 0.6f, 1.0f, 0x4000000, 1.0f, 0, 1, 0);
        if (vars->move.ground_height>=moby->position[2]) {
            if (vars->sees_target==1) moby_set_state(moby,PRISON_GUARD_NOTICES,PRISON_GUARD_FIGHTS);
            else moby_set_state(moby,PRISON_GUARD_WANDERS,PRISON_GUARD_IS_CALM);
            vars->move.flags&=~0x11;
        }
        break;
    case 12: moby_explode_and_remove_l02_pal(moby); break;
    }
    moby_reset_turn_place_pal(moby);
    if (moby->in_view) group_marker_update_pulse_pal(moby);
}
