#include "names.h"
/* func_PAL_L09_0040A580, the PAL copy of func_L09_00405610 in L09_00405610-g8.c: the same C, where the
   timers take the 50 Hz scale, the turn and blend rates change, and callees take their PAL names. */
#include "common.h"
#include "structs/moby.h"
#include "structs/vector.h"

extern int g_dobbo_wander_disabled __attribute__((sda));
extern float g_dobbo_slow_move_speed __attribute__((sda));
extern float g_dobbo_wander_range __attribute__((sda));
extern float D_L09_001B13F8_1[] __attribute__((sda)); /* { lower, upper } bounds, read as a pair */
extern char g_dobbo_target_point[];
extern void dobbo_update_release_record_pal(char *);
extern int flag_set_second_pending(char *);
extern void moby_set_controller_speed_limits(char *, float, float, float, float);
extern int fast_dec_word_timer(void *);
extern int math_random_int_below(int);
extern void moby_set_state(char *, int, int);
extern int math_random_int_range(int, int);
extern int moby_dispatch_action_by_kind(char *, void *);
extern void dobbo_destroy_with_debris_pal(char *);
extern int flag_set_first_pending(char *);
extern void anim_start_blended_pal(char *, int, int, int);
extern void dobbo_start_fast_move_anim_pal(char *, int);
extern void dobbo_start_slow_move_anim_pal(char *, int);
extern float math_random_angle(void);
extern float math_random_float_range(float, float);
extern float FastCos(float);
extern float FastSin(float);
extern void FastVecAdd(void *, void *, void *);
extern void path_clamp_move_to_area(void *, void *, void *, int, float);
extern int dobbo_move_toward_point_pal(char *, void *, int);
extern float fast_vec_dist(void *, void *);
extern float vec_distance_xy(void *, void *);
extern int moby_check_target_point_from_offset(char *, void *);
extern float fast_arc_tan(float, float);
extern int moby_step_at_own_position_factor_pal(char *, float);
extern int moby_count_group_side_from_object(char *, void *, int);
extern void moby_turn_toward_target_limited(char *);
extern int moby_start_effect_from_entry(char *, float);
extern int math_is_value_within_step_pal(char *, float);
extern int coll_test_hit_at_bone(char *, int, int, int, int, int, float, float, float);
extern void dobbo_tick_timers_effects_pal(char *);
extern void dobbo_update_pulsing_tint_pal(char *);


/* Per-frame update of the wandering Dobbo creature (moby class 3472): it walks about, turns to the hero, spits and bursts when hit (PAL: 50 Hz timings). */
void dobbo_wandering_update_pal(Moby *obj)
{
    VecQuad position;
    char *data;
    char *target;
    int flags;
    int animation;
    float angle, speed;
    if (g_dobbo_wander_disabled) return;
    data = obj->pvars;
    dobbo_update_release_record_pal(obj);
    if (!obj || obj->state == 0xFE || obj->state == 0xFD) return;
    switch (obj->behavior) {
    case 0:
        if (flag_set_second_pending(obj)) {
            moby_set_controller_speed_limits(obj,0.0016000001f,0.040000003f,0.010053098f,0.5026549f);
            *(float *)(data + 0x124)=0.0096f;
            *(float *)(data + 0x134)=0.5f;
        }
        if (*(s16 *)(data + 0x334)==1 && fast_dec_word_timer(data+0x35C)) {
            if (!math_random_int_below(4)) moby_set_state(obj,9,2);
            else moby_set_state(obj,8,2);
        } else if (*(s16 *)(data + 0x336)) {
            if (!math_random_int_below(1)) moby_set_state(obj,7,1);
            else moby_set_state(obj,6,1);
            *(s16 *)(data + 0x336)=0;
            if (*(s16 *)(data + 0x330)<250) *(s16 *)(data + 0x330)=(((int)(math_random_int_range(480,600)) * 5 + 2) / 6);
        }
        break;
    case 1:
        if (flag_set_second_pending(obj)) {
            moby_set_controller_speed_limits(obj,0.0032000002f,0.10000001f,0.010053098f,0.5026549f);
            *(float *)(data + 0x1D0)=g_dobbo_slow_move_speed*0.020000001f;
            *(float *)(data + 0x134)=0.05f;
        }
        if (*(s16 *)(data + 0x334)==1) moby_set_state(obj,9,2);
        else if (!*(s16 *)(data + 0x330)) moby_set_state(obj,1,0);
        break;
    case 2:
        if (flag_set_second_pending(obj)) {
            moby_set_controller_speed_limits(obj,0.0048f,0.10000001f,0.010053098f,0.5026549f);
            *(float *)(data + 0x1D0)=g_dobbo_slow_move_speed*0.020000001f;
            *(float *)(data + 0x124)=0.0096f;
            *(float *)(data + 0x134)=0.05f;
            *(s32 *)(data + 0x35C)=(((int)(math_random_int_range(0,30)) * 5 + 2) / 6);
        }
        if (*(s16 *)(data + 0x334)!=1 && fast_dec_word_timer(data+0x35C)) {
            moby_set_state(obj,3,1);
            *(s16 *)(data + 0x330)=(((int)(math_random_int_range(580,600)) * 5 + 2) / 6);
        }
        break;
    case 3:
        flags=moby_dispatch_action_by_kind(obj,data+0x50);
        if (flags&1) dobbo_destroy_with_debris_pal(obj);
        else if (flags&2) {
            if (*(s16 *)(data + 0x334)==1) moby_set_state(obj,9,2);
            else {
                moby_set_state(obj,3,1);
                *(s16 *)(data + 0x330)=(((int)(math_random_int_range(580,600)) * 5 + 2) / 6);
            }
        }
        break;
    }
    switch (obj->state) {
    case 1:
        if (!obj->in_view) break;
        if (flag_set_first_pending(obj)) {
            animation=!math_random_int_below(4);
            if (obj->next_seq!=animation) anim_start_blended_pal(obj,animation,0,17);
            *(s16 *)(data + 0x332)=(((int)(math_random_int_range(60,120)) * 5 + 2) / 6);
        }
        if (obj->next_seq==1) {
            if (obj->anim_flags&2) anim_start_blended_pal(obj,0,0,17);
        } else if (!*(s16 *)(data + 0x332)) moby_set_state(obj,2,-1);
        break;
    case 2:
        if (flag_set_first_pending(obj)) {
            dobbo_start_fast_move_anim_pal(obj,20);
            angle=math_random_angle(); speed=math_random_float_range(2.0f,5.0f);
            *(float *)(data + 0x310)=FastCos(angle)*speed;
            *(float *)(data + 0x314)=FastSin(angle)*speed;
            *(s32 *)(data + 0x318)=0;
            FastVecAdd((data+0x310),(data+0x310),data+0x300);
            if (*(s32 *)(data + 0x234)!=-1) {
                position=*(VecQuad *)(data+0x300);
                path_clamp_move_to_area(&position,(data+0x310),(data+0x310),*(s32 *)(data + 0x234),1.5f);
            }
        }
        dobbo_move_toward_point_pal(obj,(data+0x310),0);
        if (obj->state_time>25 && (*(float *)(data + 0x1CC)<=0.5f || obj->state_time>150)) moby_set_state(obj,1,-1);
        break;
    case 3:
        if (flag_set_first_pending(obj)) {
            if (obj->next_seq!=math_random_int_below(2)+4) anim_start_blended_pal(obj,math_random_int_below(2)+4,0,8);
        }
        if (fast_vec_dist(obj->position,g_dobbo_target_point)<g_dobbo_wander_range) moby_set_state(obj,4,-1);
        else if (obj->anim_flags&2) {
            switch (math_random_int_below(3)) {
            case 0: moby_set_state(obj,6,-1); break;
            case 1: moby_set_state(obj,7,-1); break;
            case 2: moby_set_state(obj,5,-1); break;
            }
        }
        break;
    case 6:
        if (flag_set_first_pending(obj)) {
            if (obj->next_seq!=math_random_int_below(2)+2) anim_start_blended_pal(obj,math_random_int_below(2)+2,0,8);
        }
        moby_check_target_point_from_offset(obj,data+0x1F0);
        if (obj->anim_flags&2) moby_set_state(obj,3,-1);
        break;
    case 7:
        if (flag_set_first_pending(obj)) {
            if (obj->next_seq!=12) anim_start_blended_pal(obj,12,0,8);
        }
        moby_check_target_point_from_offset(obj,data+0x1F0);
        if (obj->anim_flags&2) moby_set_state(obj,3,-1);
        break;
    case 4:
        if (flag_set_first_pending(obj)) {
            dobbo_start_slow_move_anim_pal(obj,10);
            *(float *)(data + 0x238)=math_random_float_range(g_dobbo_wander_range,D_L09_001B13F8_1[1])+0.5f;
        }
        if ((dobbo_move_toward_point_pal(obj,data+0x300,0)&0x80) || *(float *)(data + 0x238)<vec_distance_xy(obj->position,g_dobbo_target_point)) {
            if (math_random_int_below(2)) moby_set_state(obj,6,-1);
            else moby_set_state(obj,7,-1);
        }
        break;
    case 5:
        if (flag_set_first_pending(obj)) {
            dobbo_start_slow_move_anim_pal(obj,20);
            angle=math_random_angle(); speed=math_random_float_range(2.0f,5.0f);
            *(float *)(data + 0x310)=FastCos(angle)*speed;
            *(float *)(data + 0x314)=FastSin(angle)*speed;
            *(s32 *)(data + 0x318)=0;
            FastVecAdd((data+0x310),(data+0x310),data+0x300);
            if (*(s32 *)(data + 0x234)!=-1) {
                position=*(VecQuad *)(data+0x300);
                path_clamp_move_to_area(&position,(data+0x310),(data+0x310),*(s32 *)(data + 0x234),1.5f);
            }
        }
        dobbo_move_toward_point_pal(obj,(data+0x310),0);
        if (obj->state_time>25 && (*(float *)(data + 0x1CC)<=0.5f || obj->state_time>150)) moby_set_state(obj,3,-1);
        break;
    case 8:
        if (flag_set_first_pending(obj)) {
            *(float *)(data + 0x114)=0.025551625f;
            *(float *)(data + 0x11C)=1.2775812f;
            if (obj->next_seq!=math_random_int_below(2)+2) anim_start_blended_pal(obj,math_random_int_below(2)+2,0,8);
        }
        target=*(char **)(data+0x200);
        moby_step_at_own_position_factor_pal(obj,fast_arc_tan(*(float *)(target + 0x10)-obj->position[0],*(float *)(target + 0x14)-obj->position[1]));
        flags = obj->anim_flags;
        flags &= 2;
        if (flags) {
            *(float *)(data + 0x114)=0.010053098f;
            *(float *)(data + 0x11C)=0.5026549f;
            moby_set_state(obj,9,-1);
        }
        break;
    case 9:
        if (flag_set_first_pending(obj)) dobbo_start_slow_move_anim_pal(obj,5);
        if (!(obj->state_time&3)) *(float *)(data + 0x33C)=moby_count_group_side_from_object(obj,*(void **)(data+0x200),-1)*0.08726647496f;
        dobbo_move_toward_point_pal(obj,data+0x1F0,1);
        moby_turn_toward_target_limited(obj);
        if (*(float *)(data + 0x1CC)<=1.25f) moby_set_state(obj,10,-1);
        break;
    case 10:
        if (flag_set_first_pending(obj)) {
            *(float *)(data + 0x340)=fast_arc_tan(*(float *)(data + 0x1F0)-obj->position[0],*(float *)(data + 0x1F4)-obj->position[1]);
            if (obj->next_seq!=8) anim_start_blended_pal(obj,8,2,8);
        }
        moby_start_effect_from_entry(obj,*(float *)(data + 0x340));
        if (math_is_value_within_step_pal(obj,13.0f)) coll_test_hit_at_bone(obj,1,0x4000001,0,1,0,0.75f,(float)*(u8 *)(data + 0x34),1.0f);
        if (obj->anim_flags&2) moby_set_state(obj,9,-1);
        break;
    }
    dobbo_tick_timers_effects_pal(obj);
    if (obj->in_view) dobbo_update_pulsing_tint_pal(obj);
}
