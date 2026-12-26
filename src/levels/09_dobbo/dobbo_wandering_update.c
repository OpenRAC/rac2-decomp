#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct WanderingVars {
    /* 0x00 */ u8 pad_00[0x34];
    /* 0x34 */ u8 unk_34;
    /* 0x35 */ u8 pad_35[0xDF];
    /* 0x114 */ f32 unk_114;
    /* 0x118 */ u8 pad_118[0x4];
    /* 0x11C */ f32 unk_11C;
    /* 0x120 */ u8 pad_120[0x4];
    /* 0x124 */ f32 unk_124;
    /* 0x128 */ u8 pad_128[0xC];
    /* 0x134 */ f32 unk_134;
    /* 0x138 */ u8 pad_138[0x94];
    /* 0x1CC */ f32 unk_1CC;
    /* 0x1D0 */ f32 unk_1D0;
    /* 0x1D4 */ u8 pad_1D4[0x1C];
    /* 0x1F0 */ f32 unk_1F0;
    /* 0x1F4 */ f32 unk_1F4;
    /* 0x1F8 */ u8 pad_1F8[0x8];
    /* 0x200 */ void *target_200;
    /* 0x204 */ u8 pad_204[0x30];
    /* 0x234 */ s32 path;
    /* 0x238 */ f32 unk_238;
    /* 0x23C */ u8 pad_23C[0xC4];
    /* 0x300 */ f32 target_300[4];
    /* 0x310 */ f32 unk_310;
    /* 0x314 */ f32 unk_314;
    /* 0x318 */ s32 unk_318;
    /* 0x31C */ u8 pad_31C[0x14];
    /* 0x330 */ s16 unk_330;
    /* 0x332 */ s16 unk_332;
    /* 0x334 */ s16 unk_334;
    /* 0x336 */ s16 unk_336;
    /* 0x338 */ u8 pad_338[0x4];
    /* 0x33C */ f32 unk_33C;
    /* 0x340 */ f32 unk_340;
    /* 0x344 */ u8 pad_344[0x18];
    /* 0x35C */ s32 timer;
} WanderingVars;

typedef int DobboQuad __attribute__((mode(TI)));
extern int g_dobbo_wander_disabled __attribute__((sda));
extern float g_dobbo_slow_move_speed __attribute__((sda));
extern float g_dobbo_wander_range __attribute__((sda));
extern float D_L09_001B13F8_1[] __attribute__((sda)); /* { lower, upper } bounds, read as a pair */
extern char g_dobbo_target_point[];
extern void dobbo_update_release_record(char *);
extern int flag_set_second_pending(char *);
extern void moby_set_controller_speed_limits(char *, float, float, float, float);
extern int fast_dec_word_timer(void *);
extern int math_random_int_below(int);
extern void moby_set_state(char *, int, int);
extern int math_random_int_range(int, int);
extern int moby_dispatch_action_by_kind(char *, void *);
extern void dobbo_destroy_with_debris(char *);
extern int flag_set_first_pending(char *);
extern void anim_start_blended(char *, int, int, int);
extern void dobbo_start_fast_move_anim(char *, int);
extern void dobbo_start_slow_move_anim(char *, int);
extern float math_random_angle(void);
extern float math_random_float_range(float, float);
extern float FastCos(float);
extern float FastSin(float);
extern void FastVecAdd(void *, void *, void *);
extern void path_clamp_move_to_area(void *, void *, void *, int, float);
extern int dobbo_move_toward_point(char *, void *, int);
extern float fast_vec_dist(void *, void *);
extern float vec_distance_xy(void *, void *);
extern int moby_check_target_point_from_offset(char *, void *);
extern float fast_arc_tan(float, float);
extern int moby_step_at_own_position_factor(char *, float);
extern int moby_count_group_side_from_object(char *, void *, int);
extern void moby_turn_toward_target_limited(char *);
extern int moby_start_effect_from_entry(char *, float);
extern int math_is_value_within_step(char *, float);
extern int coll_test_hit_at_bone(char *, int, int, int, int, int, float, float, float);
extern void dobbo_tick_timers_effects(char *);
extern void dobbo_update_pulsing_tint(char *);


/* Per-frame update of the wandering Dobbo creature (moby class 3472): it walks about, turns to the hero, spits and bursts when hit. */
void dobbo_wandering_update(Moby *obj)
{
    DobboQuad position;
    WanderingVars *data;
    char *target;
    int flags;
    int animation;
    float angle, speed;
    if (g_dobbo_wander_disabled) return;
    data = obj->pvars;
    dobbo_update_release_record(obj);
    if (!obj || obj->state == MOBY_FREE || obj->state == MOBY_DELETED) return;
    switch (obj->behavior) {
    case 0:
        if (flag_set_second_pending(obj)) {
            moby_set_controller_speed_limits(obj,0.001111111138f,0.033333335f,0.006981317885f,0.4188790917f);
            data->unk_124=0.006666666828f;
            data->unk_134=0.5f;
        }
        if (data->unk_334==1 && fast_dec_word_timer(&data->timer)) {
            if (!math_random_int_below(4)) moby_set_state(obj,9,2);
            else moby_set_state(obj,8,2);
        } else if (data->unk_336) {
            if (!math_random_int_below(1)) moby_set_state(obj,7,1);
            else moby_set_state(obj,6,1);
            data->unk_336=0;
            if (data->unk_330<300) data->unk_330=math_random_int_range(480,600);
        }
        break;
    case 1:
        if (flag_set_second_pending(obj)) {
            moby_set_controller_speed_limits(obj,0.002222222276f,0.083333336f,0.006981317885f,0.4188790917f);
            data->unk_1D0=g_dobbo_slow_move_speed*0.0166666675f;
            data->unk_134=0.05f;
        }
        if (data->unk_334==1) moby_set_state(obj,9,2);
        else if (!data->unk_330) moby_set_state(obj,1,0);
        break;
    case 2:
        if (flag_set_second_pending(obj)) {
            moby_set_controller_speed_limits(obj,0.003333333414f,0.083333336f,0.006981317885f,0.4188790917f);
            data->unk_1D0=g_dobbo_slow_move_speed*0.0166666675f;
            data->unk_124=0.006666666828f;
            data->unk_134=0.05f;
            data->timer=math_random_int_range(0,30);
        }
        if (data->unk_334!=1 && fast_dec_word_timer(&data->timer)) {
            moby_set_state(obj,3,1);
            data->unk_330=math_random_int_range(580,600);
        }
        break;
    case 3:
        flags=moby_dispatch_action_by_kind(obj,(char *)data+0x50);
        if (flags&1) dobbo_destroy_with_debris(obj);
        else if (flags&2) {
            if (data->unk_334==1) moby_set_state(obj,9,2);
            else {
                moby_set_state(obj,3,1);
                data->unk_330=math_random_int_range(580,600);
            }
        }
        break;
    }
    switch (obj->state) {
    case 1:
        if (!obj->in_view) break;
        if (flag_set_first_pending(obj)) {
            animation=!math_random_int_below(4);
            if (obj->next_seq!=animation) anim_start_blended(obj,animation,0,20);
            data->unk_332=math_random_int_range(60,120);
        }
        if (obj->next_seq==1) {
            if (obj->anim_flags&MOBY_ANIM_ENDED) anim_start_blended(obj,0,0,20);
        } else if (!data->unk_332) moby_set_state(obj,2,-1);
        break;
    case 2:
        if (flag_set_first_pending(obj)) {
            dobbo_start_fast_move_anim(obj,20);
            angle=math_random_angle(); speed=math_random_float_range(2.0f,5.0f);
            data->unk_310=FastCos(angle)*speed;
            data->unk_314=FastSin(angle)*speed;
            data->unk_318=0;
            FastVecAdd(&data->unk_310,&data->unk_310,data->target_300);
            if (*(s32 *)((char *)data + 0x234)!=-1) {
                position=*(DobboQuad *)data->target_300;
                path_clamp_move_to_area(&position,&data->unk_310,&data->unk_310,*(s32 *)((char *)data + 0x234),1.5f);
            }
        }
        dobbo_move_toward_point(obj,&data->unk_310,0);
        if (obj->state_time>30 && (data->unk_1CC<=0.5f || obj->state_time>180)) moby_set_state(obj,1,-1);
        break;
    case 3:
        if (flag_set_first_pending(obj)) {
            if (obj->next_seq!=math_random_int_below(2)+4) anim_start_blended(obj,math_random_int_below(2)+4,0,10);
        }
        if (fast_vec_dist(obj->position,g_dobbo_target_point)<g_dobbo_wander_range) moby_set_state(obj,4,-1);
        else if (obj->anim_flags&MOBY_ANIM_ENDED) {
            switch (math_random_int_below(3)) {
            case 0: moby_set_state(obj,6,-1); break;
            case 1: moby_set_state(obj,7,-1); break;
            case 2: moby_set_state(obj,5,-1); break;
            }
        }
        break;
    case 6:
        if (flag_set_first_pending(obj)) {
            if (obj->next_seq!=math_random_int_below(2)+2) anim_start_blended(obj,math_random_int_below(2)+2,0,10);
        }
        moby_check_target_point_from_offset(obj,&data->unk_1F0);
        if (obj->anim_flags&MOBY_ANIM_ENDED) moby_set_state(obj,3,-1);
        break;
    case 7:
        if (flag_set_first_pending(obj)) {
            if (obj->next_seq!=12) anim_start_blended(obj,12,0,10);
        }
        moby_check_target_point_from_offset(obj,&data->unk_1F0);
        if (obj->anim_flags&MOBY_ANIM_ENDED) moby_set_state(obj,3,-1);
        break;
    case 4:
        if (flag_set_first_pending(obj)) {
            dobbo_start_slow_move_anim(obj,10);
            data->unk_238=math_random_float_range(g_dobbo_wander_range,D_L09_001B13F8_1[1])+0.5f;
        }
        if ((dobbo_move_toward_point(obj,data->target_300,0)&0x80) || data->unk_238<vec_distance_xy(obj->position,g_dobbo_target_point)) {
            if (math_random_int_below(2)) moby_set_state(obj,6,-1);
            else moby_set_state(obj,7,-1);
        }
        break;
    case 5:
        if (flag_set_first_pending(obj)) {
            dobbo_start_slow_move_anim(obj,20);
            angle=math_random_angle(); speed=math_random_float_range(2.0f,5.0f);
            data->unk_310=FastCos(angle)*speed;
            data->unk_314=FastSin(angle)*speed;
            data->unk_318=0;
            FastVecAdd(&data->unk_310,&data->unk_310,data->target_300);
            if (data->path!=-1) {
                position=*(DobboQuad *)data->target_300;
                path_clamp_move_to_area(&position,&data->unk_310,&data->unk_310,data->path,1.5f);
            }
        }
        dobbo_move_toward_point(obj,&data->unk_310,0);
        if (obj->state_time>30 && (data->unk_1CC<=0.5f || obj->state_time>180)) moby_set_state(obj,3,-1);
        break;
    case 8:
        if (flag_set_first_pending(obj)) {
            data->unk_114=0.01774418354f;
            data->unk_11C=1.0646510124f;
            if (obj->next_seq!=math_random_int_below(2)+2) anim_start_blended(obj,math_random_int_below(2)+2,0,10);
        }
        target=data->target_200;
        moby_step_at_own_position_factor(obj,fast_arc_tan(*(float *)(target + 0x10)-obj->position[0],*(float *)(target + 0x14)-obj->position[1]));
        flags = obj->anim_flags;
        flags &= 2;
        if (flags) {
            data->unk_114=0.006981317885f;
            data->unk_11C=0.4188790917f;
            moby_set_state(obj,9,-1);
        }
        break;
    case 9:
        if (flag_set_first_pending(obj)) dobbo_start_slow_move_anim(obj,5);
        if (!(obj->state_time&3)) data->unk_33C=moby_count_group_side_from_object(obj,data->target_200,-1)*0.08726647496f;
        dobbo_move_toward_point(obj,&data->unk_1F0,1);
        moby_turn_toward_target_limited(obj);
        if (data->unk_1CC<=1.25f) moby_set_state(obj,10,-1);
        break;
    case 10:
        if (flag_set_first_pending(obj)) {
            data->unk_340=fast_arc_tan(data->unk_1F0-obj->position[0],data->unk_1F4-obj->position[1]);
            if (obj->next_seq!=8) anim_start_blended(obj,8,2,10);
        }
        moby_start_effect_from_entry(obj,data->unk_340);
        if (math_is_value_within_step(obj,13.0f)) coll_test_hit_at_bone(obj,1,0x4000001,0,1,0,0.75f,(float)data->unk_34,1.0f);
        if (obj->anim_flags&MOBY_ANIM_ENDED) moby_set_state(obj,9,-1);
        break;
    }
    dobbo_tick_timers_effects(obj);
    if (obj->in_view) dobbo_update_pulsing_tint(obj);
}
