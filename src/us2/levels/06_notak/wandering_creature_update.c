#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"
extern float g_creature_wander_time_a __attribute__((sda));
extern float g_creature_wander_time_b __attribute__((sda));
extern int g_game_l06_frame_counter;
extern void notak_enemy_update(char *);
extern int flag_set_second_pending(char *);
extern int flag_set_first_pending(char *);
extern void moby_set_controller_speed_limits(char *, float, float, float, float);
extern int math_random_int_below(int);
extern int math_random_int_range(int, int);
extern void moby_set_state(char *, int, int);
extern void anim_start_blended(char *, int, int, int);
extern int moby_dispatch_action_by_kind(char *, char *);
extern void moby_l06_explode_and_remove(char *);
extern float math_random_angle(void);
extern float math_random_float_range(float, float);
extern float FastCos(float);
extern float FastSin(float);
extern void FastVecAdd(char *, char *, char *);
extern int actor_set_glow_effect(char *, char *, int);
extern int moby_count_group_side_from_object(char *, int, int);
extern void actor_aim_head_at_hero(char *);
extern float fast_arc_tan(float, float);
extern int moby_start_effect_from_entry(char *, float);
extern int math_is_value_within_step_us2(char *, float);
extern int coll_test_hit_at_bone(char *, int, int, int, int, int, float, float, float);
extern void vec_scale_to_length(char *, char *, float);
extern void actor_tick_timers_effects(char *);
extern void marker_update_pulse(char *);

/* Updates a walking creature: it picks animations, wanders, turns toward its target and switches between its states (USA v2.00). */
void wandering_l06_creature_update_us2(Moby *obj)
{
    char *st = obj->pvars;
    char tmp[16];
    float angle, speed;
    int flags, anim;
    notak_enemy_update(obj);
    if (!obj || obj->state == 0xFE || obj->state == 0xFD) return;
    switch (obj->behavior) {
    case 0:
        if (flag_set_second_pending(obj)) {
            moby_set_controller_speed_limits(obj, 0.005f, 0.06666667f, 0.0034906589f, 0.41887909f);
            *(float *)(st + 0x124) = 0.006666667f;
            *(float *)(st + 0x134) = 0.5f;
        }
        *(float *)(st + 0x1D0) = g_creature_wander_time_b * 0.016666667f;
        if (*(short *)(st + 0x314) == 1) {
            if (math_random_int_below(5) == 0) {
                moby_set_state(obj,5,2);
            } else {
                moby_set_state(obj,6,2);
            }
        } else if (*(short *)(st + 0x316)) {
            moby_set_state(obj,3,1);
            *(short *)(st + 0x316) = 0;
            if (*(short *)(st + 0x310) < 300) *(short *)(st + 0x310) = math_random_int_range(480,600);
        }
        break;
    case 1:
        if (flag_set_second_pending(obj)) {
            moby_set_controller_speed_limits(obj, 0.005f, 0.06666667f, 0.0034906589f, 0.41887909f);
            *(float *)(st + 0x134) = 0.05f;
        }
        *(float *)(st + 0x1D0) = g_creature_wander_time_a * 0.016666667f;
        if (*(short *)(st + 0x314) == 1) moby_set_state(obj,6,2);
        else if (!*(short *)(st + 0x310)) moby_set_state(obj,1,0);
        break;
    case 2:
        if (flag_set_second_pending(obj)) {
            moby_set_controller_speed_limits(obj, 0.005f, 0.06666667f, 0.0034906589f, 0.41887909f);
            *(float *)(st + 0x124) = 0.006666667f;
            *(float *)(st + 0x134) = 0.05f;
        }
        *(float *)(st + 0x1D0) = g_creature_wander_time_a * 0.016666667f;
        if (*(short *)(st + 0x314) == 1) break;
        else {
            moby_set_state(obj,3,1);
            *(short *)(st + 0x310) = math_random_int_range(580,600);
        }
        break;
    case 3:
        flags = moby_dispatch_action_by_kind(obj,st+0x50);
        if (flags & 1) moby_l06_explode_and_remove(obj);
        else if (flags & 2) {
            if (*(short *)(st + 0x314) == 1) {
                moby_set_state(obj,6,2);
            } else {
                moby_set_state(obj,3,1);
                *(short *)(st + 0x310) = math_random_int_range(580,600);
            }
        }
        break;
    }
    switch (obj->state) {
    case 1:
        if (flag_set_first_pending(obj)) {
            anim = math_random_int_below(4) == 0;
            if (obj->next_seq != anim) anim_start_blended(obj,anim,0,10);
            *(short *)(st + 0x312) = math_random_int_range(60,120);
        }
        if (obj->next_seq == 1) {
            if (obj->anim_flags & 2) anim_start_blended(obj,0,0,20);
        } else if (!*(short *)(st + 0x312)) moby_set_state(obj,2,-1);
        break;
    case 2:
        if (flag_set_first_pending(obj)) {
            if (obj->next_seq != 6) anim_start_blended(obj,6,0,20);
            angle = math_random_angle();
            speed = math_random_float_range(2.0f,5.0f);
            *(float *)(st + 0x2F0) = FastCos(angle)*speed;
            *(float *)(st + 0x2F4) = FastSin(angle)*speed;
            *(float *)(st + 0x2F8) = 0;
            FastVecAdd(st+0x2F0,st+0x2F0,st+0x2E0);
        }
        actor_set_glow_effect(obj,st+0x2F0,0);
        if (obj->state_time>30 && (*(float *)(st + 0x1CC)<=0.5f || obj->state_time>180)) moby_set_state(obj,1,-1);
        break;
    case 3:
        if (flag_set_first_pending(obj)) {
            if (obj->next_seq != math_random_int_below(2)+4) anim_start_blended(obj,math_random_int_below(2)+4,0,10);
        }
        break;
    case 4:
        if (flag_set_first_pending(obj) && obj->next_seq!=6) anim_start_blended(obj,6,0,10);
        if (actor_set_glow_effect(obj,st+0x2E0,0)&0x80) moby_set_state(obj,3,-1);
        break;
    case 5:
        if (flag_set_first_pending(obj)) {
            if (obj->next_seq != math_random_int_below(2)+2) anim_start_blended(obj,math_random_int_below(2)+2,0,10);
        }
        if (obj->anim_flags&2) moby_set_state(obj,6,-1);
        break;
    case 6:
        if (flag_set_first_pending(obj) && obj->next_seq!=6) anim_start_blended(obj,6,0,5);
        if (!(obj->state_time&3)) *(float *)(st + 0x31C) = (float)moby_count_group_side_from_object(obj,*(int *)(st + 0x200),-1)*0.087266475f;
        actor_set_glow_effect(obj,st+0x1F0,1);
        actor_aim_head_at_hero(obj);
        if (*(float *)(st + 0x1CC)<=1.25f) moby_set_state(obj,7,-1);
        break;
    case 7:
        if (flag_set_first_pending(obj)) {
            *(float *)(st + 0x320) = fast_arc_tan(*(float *)(st + 0x1F0)-obj->position[0],*(float *)(st + 0x1F4)-obj->position[1]);
            if (obj->next_seq!=8) anim_start_blended(obj,8,3,6);
        }
        moby_start_effect_from_entry(obj,*(float *)(st + 0x320));
        if (math_is_value_within_step_us2(obj,13.0f)) coll_test_hit_at_bone(obj,1,0x4000001,0,1,0,0.75f,(float)*(unsigned char *)(st + 0x34),1.0f);
        if (obj->anim_flags&2) moby_set_state(obj,6,-1);
        break;
    case 10:
        if (flag_set_first_pending(obj)) {
            if (obj->next_seq!=10) anim_start_blended(obj,10,0,5);
            *(int *)(st + 0x1BC) = g_game_l06_frame_counter;
        }
        vec_scale_to_length(tmp,st+0x1A0,1.0f);
        actor_set_glow_effect(obj,tmp,0);
        if (*(float *)(st + 0x190)>=obj->position[2]) {
            moby_set_state(obj,5,2);
            *(int *)(st + 0x138) &= ~0x11;
        }
        break;
    }
    actor_tick_timers_effects(obj);
    if (obj->in_view) marker_update_pulse(obj);
}
