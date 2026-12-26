/* func_US2_L14_00428BC0, the USA v2.00 copy of func_L14_004275E0: the same C, where rename func_002AEB60 becomes func_US2_002AF9C8. */
#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct AranosPrisonGuardVars {
    /* 0x00 */ u8 pad_00[0x124];
    /* 0x124 */ f32 unk_124;
    /* 0x128 */ u8 pad_128[0xC];
    /* 0x134 */ f32 unk_134;
    /* 0x138 */ s32 unk_138;
    /* 0x13C */ u8 pad_13C[0x54];
    /* 0x190 */ f32 unk_190;
    /* 0x194 */ u8 pad_194[0xC];
    /* 0x1A0 */ f32 unk_1A0[4];
    /* 0x1B0 */ u8 pad_1B0[0xC];
    /* 0x1BC */ s32 unk_1BC;
    /* 0x1C0 */ u8 pad_1C0[0xC];
    /* 0x1CC */ f32 unk_1CC;
    /* 0x1D0 */ f32 unk_1D0;
    /* 0x1D4 */ u8 pad_1D4[0x1C];
    /* 0x1F0 */ f32 target[4];
    /* 0x200 */ void *unk_200;
    /* 0x204 */ u8 pad_204[0x14];
    /* 0x218 */ s32 path;
    /* 0x21C */ u8 pad_21C[0xC4];
    /* 0x2E0 */ f32 unk_2E0[4];
    /* 0x2F0 */ f32 unk_2F0;
    /* 0x2F4 */ f32 unk_2F4;
    /* 0x2F8 */ s32 unk_2F8;
    /* 0x2FC */ u8 pad_2FC[0x4];
    /* 0x300 */ f32 unk_300[4];
    /* 0x310 */ s16 unk_310;
    /* 0x312 */ s16 unk_312;
    /* 0x314 */ s16 unk_314;
    /* 0x316 */ s16 unk_316;
    /* 0x318 */ u8 pad_318[0x4];
    /* 0x31C */ f32 unk_31C;
    /* 0x320 */ f32 unk_320;
    /* 0x324 */ u8 pad_324[0x10];
    /* 0x334 */ f32 unk_334;
    /* 0x338 */ s16 unk_338;
    /* 0x33A */ s16 timer;
} AranosPrisonGuardVars;

extern float g_guard_frame_scale __attribute__((sda));
extern float g_guard_alt_frame_scale __attribute__((sda));
/* A float pair (lower, upper), read through two address forms as in func_L12_00426C08. */
extern float g_guard_random_range[] __attribute__((sda));
extern float D_L14_001B18B8_gp[] SDATA(D_L14_001B18B8);
extern int g_frame_tick_counter[] __attribute__((sda));
extern void guard_update_common(void *);
extern int flag_set_second_pending(void *);
extern int flag_set_first_pending(void *);
extern void moby_set_controller_speed_limits(void *,float,float,float,float);
extern int math_random_int_range(int,int);
extern int math_random_int_below(int);
extern int FastDecTimer(void *);
extern void moby_set_state(void *,int,int);
extern void anim_start_blended(void *,int,int,int);
extern int moby_dispatch_action_by_kind(void *,void *);
extern void moby_l02_explode_and_remove(void *);
extern float FastVecDot(void *,void *);
extern float fast_vec_dist(void *,void *);
extern float vec_distance_xy(void *,void *);
extern float math_random_angle(void);
extern float math_random_float_range(float,float);
extern float FastCos(float);
extern float FastSin(float);
extern void FastVecAdd(void *,void *,void *);
extern void path_clamp_move_to_area(void *,void *,void *,int,float);
extern int moby_run_entry_hook_by_mode(void *,void *,int);
extern int moby_check_target_point_from_offset(void *,void *);
extern int moby_count_group_side_from_object(void *,int,int);
extern void turret_clamp_aim_yaw_pitch(void *);
extern float fast_arc_tan(float,float);
extern int moby_start_effect_from_entry(void *,float);
extern int math_is_value_within_step_us2(void *,float);
extern int coll_test_hit_at_bone(void *,int,float,float,int,float,int,int,int);
extern int coll_sweep_from_object(void *,void *,float,float,int,float,int,int,int);
extern void vec_scale_to_length(void *,void *,float);
extern void part_spawn_falling_puff(void *);
extern void moby_reset_turn_place(void *);
extern void group_marker_update_pulse(void *);

/* Prison guard update (USA v2.00): a state machine that idles, wanders, chases and shoots at
   the hero, then turns and resets its place. */
void guard_l14_update_us2(Moby *moby) {
    AranosPrisonGuardVars *vars = moby->pvars;
    typedef int Quad __attribute__((mode(TI)));
    Quad vec;
    int flags;
    float angle, speed;
    guard_update_common(moby);
    switch (moby->behavior) {
    case 0:
        if (flag_set_second_pending(moby)) {
            moby_set_controller_speed_limits(moby,0.005f,0.06666667f,0.006981317885220051f,0.4188791f);
            vars->unk_1D0=g_guard_alt_frame_scale*0.016666668f;
            vars->unk_124=0.006666667f;
            vars->unk_134=0.5f;
            vars->timer=math_random_int_range(0,30);
        }
        if (vars->unk_314==1 && FastDecTimer(&vars->timer)) {
            if (math_random_int_below(3)) moby_set_state(moby,9,2);
            else moby_set_state(moby,8,2);
        } else if (vars->unk_316) {
            if (math_random_int_below(2)) moby_set_state(moby,7,1);
            else moby_set_state(moby,6,1);
            vars->unk_316=0;
            if (vars->unk_310<300) vars->unk_310=math_random_int_range(480,600);
        }
        break;
    case 1:
        if (flag_set_second_pending(moby)) {
            moby_set_controller_speed_limits(moby,0.005f,0.06666667f,0.017453294f,1.0471977f);
            vars->unk_1D0=g_guard_frame_scale*0.016666668f;
            vars->unk_134=0.05f;
        }
        if (vars->unk_314==1) moby_set_state(moby,9,2);
        else if (vars->unk_310==0) moby_set_state(moby,1,0);
        break;
    case 2:
        if (flag_set_second_pending(moby)) {
            moby_set_controller_speed_limits(moby,0.005f,0.06666667f,0.017453294f,1.0471977f);
            vars->unk_1D0=g_guard_frame_scale*0.016666668f;
            vars->unk_124=0.006666667f;
            vars->unk_134=0.05f;
            vars->timer=math_random_int_range(0,30);
        }
        if (vars->unk_314!=1 && FastDecTimer(&vars->timer)) {
            moby_set_state(moby,3,1);
            vars->unk_310=math_random_int_range(580,600);
        }
        break;
    case 3:
        flags=moby_dispatch_action_by_kind(moby,(char *)vars+0x50);
        if (flags&1) moby_l02_explode_and_remove(moby);
        else if (flags&2) {
            if (vars->unk_314==1) moby_set_state(moby,9,2);
            else {
                moby_set_state(moby,3,1);
                vars->unk_310=math_random_int_range(580,600);
            }
        }
        break;
    }
    switch (moby->state) {
    case 1:
        if (!moby->in_view) break;
        if (flag_set_first_pending(moby)) {
            int choice=!math_random_int_below(4);
            if (moby->next_seq!=choice) anim_start_blended(moby,choice,0,10);
            vars->unk_312=math_random_int_range(60,120);
        }
        if (moby->next_seq==1) {
            if (moby->anim_flags&2) anim_start_blended(moby,0,0,20);
        } else if (vars->unk_312==0) {
            if (!vars->unk_338 || FastVecDot(vars->unk_300,g_hero.gravity_dir)>0.8f) moby_set_state(moby,2,-1);
        }
        break;
    case 2:
        if (flag_set_first_pending(moby)) {
            if (moby->next_seq!=6) anim_start_blended(moby,6,0,20);
            angle=math_random_angle(); speed=math_random_float_range(2,5);
            vars->unk_2F0=FastCos(angle)*speed;
            vars->unk_2F4=FastSin(angle)*speed;
            vars->unk_2F8=0;
            FastVecAdd(&vars->unk_2F0,&vars->unk_2F0,vars->unk_2E0);
            if (*(int *)((char *)vars + 0x218)!=-1) {
                vec=*(Quad *)vars->unk_2E0;
                path_clamp_move_to_area(&vec,&vars->unk_2F0,&vars->unk_2F0,*(int *)((char *)vars + 0x218),1.5f);
            }
        }
        moby_run_entry_hook_by_mode(moby,&vars->unk_2F0,0);
        if (moby->state_time>30 && (vars->unk_1CC<=0.5f || moby->state_time>180)) moby_set_state(moby,1,-1);
        break;
    case 3:
        if (flag_set_first_pending(moby)) {
            if (moby->next_seq!=math_random_int_below(2)+4) anim_start_blended(moby,math_random_int_below(2)+4,0,10);
        }
        if (fast_vec_dist(moby->position,g_hero.motion.pos)<D_L14_001B18B8_gp[0]) moby_set_state(moby,4,-1);
        else if (moby->anim_flags&2) {
            switch (math_random_int_below(3)) {
            case 0:moby_set_state(moby,6,-1);break;
            case 1:moby_set_state(moby,7,-1);break;
            case 2:moby_set_state(moby,5,-1);break;
            }
        }
        break;
    case 6:
        if (flag_set_first_pending(moby)) {
            if (moby->next_seq!=math_random_int_below(2)+2) anim_start_blended(moby,math_random_int_below(2)+2,0,10);
        }
        moby_check_target_point_from_offset(moby,vars->target);
        if (moby->anim_flags&2) moby_set_state(moby,3,-1);
        break;
    case 7:
        if (flag_set_first_pending(moby) && moby->next_seq!=12) anim_start_blended(moby,12,0,10);
        moby_check_target_point_from_offset(moby,vars->target);
        if (moby->anim_flags&2) moby_set_state(moby,3,-1);
        break;
    case 4:
        if (flag_set_first_pending(moby)) {
            if (moby->next_seq!=6) anim_start_blended(moby,6,0,10);
            vars->unk_334=math_random_float_range(D_L14_001B18B8_gp[0],g_guard_random_range[1])+0.5f;
        }
        if ((moby_run_entry_hook_by_mode(moby,vars->unk_2E0,0)&128) || vec_distance_xy(moby->position,g_hero.motion.pos)>vars->unk_334) {
            if (math_random_int_below(2)) moby_set_state(moby,6,-1);
            else moby_set_state(moby,7,-1);
        }
        break;
    case 5:
        if (flag_set_first_pending(moby)) {
            if (moby->next_seq!=6) anim_start_blended(moby,6,0,20);
            angle=math_random_angle(); speed=math_random_float_range(2,5);
            vars->unk_2F0=FastCos(angle)*speed;
            vars->unk_2F4=FastSin(angle)*speed;
            vars->unk_2F8=0;
            FastVecAdd(&vars->unk_2F0,&vars->unk_2F0,vars->unk_2E0);
            if (vars->path!=-1) {
                vec=*(Quad *)vars->unk_2E0;
                path_clamp_move_to_area(&vec,&vars->unk_2F0,&vars->unk_2F0,vars->path,1.5f);
            }
        }
        moby_run_entry_hook_by_mode(moby,&vars->unk_2F0,0);
        if (moby->state_time>30 && (vars->unk_1CC<=0.5f || moby->state_time>180)) moby_set_state(moby,3,-1);
        break;
    case 8:
        if (flag_set_first_pending(moby)) {
            if (moby->next_seq!=math_random_int_below(2)+2) anim_start_blended(moby,math_random_int_below(2)+2,0,10);
        }
        if (moby->anim_flags&2) moby_set_state(moby,9,-1);
        break;
    case 9:
        if (flag_set_first_pending(moby) && moby->next_seq!=6) anim_start_blended(moby,6,0,5);
        if (!(moby->state_time&3)) vars->unk_31C=(float)moby_count_group_side_from_object(moby,(int)g_hero.moby,-1)*0.087266475f;
        moby_run_entry_hook_by_mode(moby,vars->target,1);
        turret_clamp_aim_yaw_pitch(moby);
        if (vars->unk_1CC<=1.25f) moby_set_state(moby,10,-1);
        break;
    case 10:
        if (flag_set_first_pending(moby)) {
            vars->unk_320=fast_arc_tan(vars->target[0]-moby->position[0],vars->target[1]-moby->position[1]);
            if (moby->next_seq!=8) anim_start_blended(moby,8,2,10);
        }
        moby_start_effect_from_entry(moby,vars->unk_320);
        if (math_is_value_within_step_us2(moby,13.0f)) {
            Moby *target=vars->unk_200;
            int play=1;
            if (target && target->oclass==0x964 && moby->state_time<=59) play=0;
            if (play) coll_test_hit_at_bone(moby,1,0.75f,1.0f,0x4000001,1.0f,0,1,0);
        }
        if ((moby->anim_flags&2) && vec_distance_xy(moby->position,vars->target)>1.25f) moby_set_state(moby,9,-1);
        break;
    case 14:
        if (flag_set_first_pending(moby)) {
            if (moby->next_seq!=10) anim_start_blended(moby,10,0,5);
            vars->unk_1BC=g_frame_tick_counter[0];
        }
        vec_scale_to_length(&vec,vars->unk_1A0,1.0f);
        moby_run_entry_hook_by_mode(moby,&vec,0);
        part_spawn_falling_puff(moby);
        coll_sweep_from_object(moby,moby->position,0.6f,1.0f,0x4000000,1.0f,0,1,0);
        if (vars->unk_190>=moby->position[2]) {
            if (vars->unk_314==1) moby_set_state(moby,8,2);
            else moby_set_state(moby,2,0);
            vars->unk_138&=~0x11;
        }
        break;
    case 12: moby_l02_explode_and_remove(moby); break;
    }
    moby_reset_turn_place(moby);
    if (moby->in_view) group_marker_update_pulse(moby);
}
