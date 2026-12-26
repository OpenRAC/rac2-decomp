#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "structs/hit_info.h"

/* The private data of the object, as far as this file uses it. */
typedef struct DamoselEnemy2Vars {
    /* 0x00 */ u8 pad_00[0x26];
    /* 0x26 */ s16 unk_26;
    /* 0x28 */ u8 pad_28[0x10];
    /* 0x38 */ void *unk_38;
    /* 0x3C */ u8 pad_3C[0xD4];
    /* 0x110 */ s16 unk_110;
    /* 0x112 */ u8 pad_112[0x62];
    /* 0x174 */ f32 unk_174;
    /* 0x178 */ u16 unk_178;
    /* 0x17A */ u8 pad_17A[0x46];
    /* 0x1C0 */ f32 unk_1C0[4];
    /* 0x1D0 */ u8 pad_1D0[0x80];
    /* 0x250 */ s32 unk_250;
    /* 0x254 */ u8 pad_254[0x1C];
    /* 0x270 */ f32 unk_270;
    /* 0x274 */ u8 pad_274[0x8];
    /* 0x27C */ f32 distance;
    /* 0x280 */ u8 pad_280[0x20];
    /* 0x2A0 */ void *unk_2A0;
    /* 0x2A4 */ s16 unk_2A4;
    /* 0x2A6 */ s16 unk_2A6;
    /* 0x2A8 */ f32 unk_2A8;
    /* 0x2AC */ u8 pad_2AC[0x54];
    /* 0x300 */ f32 unk_300[4];
    /* 0x310 */ u8 pad_310[0x10];
    /* 0x320 */ void *unk_320;
    /* 0x324 */ s16 unk_324;
    /* 0x326 */ s16 unk_326;
    /* 0x328 */ void *unk_328;
    /* 0x32C */ void *unk_32C;
    /* 0x330 */ f32 start_pos[4];
    /* 0x340 */ f32 target_pos[4];
    /* 0x350 */ u8 pad_350[0x64];
    /* 0x3B4 */ s32 sound;
    /* 0x3B8 */ f32 unk_3B8;
    /* 0x3BC */ s16 unk_3BC;
    /* 0x3BE */ s16 unk_3BE;
} DamoselEnemy2Vars;

/* func_L23_003BEA00 is a unit of its own: it reads $gp (hence -g8) and has a switch.
   Two return types decide its bytes, and both are the callees' real ones:
   - func_L11_003404E0 returns int: it leaves func_L02_00333480's status in v0, which that function
     sets on every path. A call's unused result still occupies v0 for a local set by the next insn,
     so the f110 test right after the call loads into v1 as retail does.
   - func_002A8F70 is void (002A7750-records.c): a result would change the post-reload ranking of
     its argument setup. */

typedef struct Moby_003BF9B0 Moby_003BF9B0;
typedef struct {
    u8 reserved_00[0x18]; u8 enabled,count,kind;
    u8 reserved_1b[0x65]; u8 payload[1];
} SDataCallDispatchContext;
extern int g_boss_part_age_counter,g_enemy_effect_param;
extern u8 *g_selected_moby;
extern float g_mothership_surface_radius,g_mothership_effect_radius,g_mothership_impact_param;
extern float g_boss_hit_point[4] __attribute__((aligned(16))) MACRO_ADDR;
extern float g_coll_line_hit_point_2[] __attribute__((aligned(16)));
extern float g_mothership_state_param_b;
extern float g_enemy_state_anim_blend __attribute__((sda));
extern int g_beam_level_limit __attribute__((sda));
extern float g_enemy_arrive_distance __attribute__((sda));
extern float g_enemy_timer_float_base __attribute__((sda));
extern float g_enemy_timer_float_alt __attribute__((sda));
extern float g_enemy_timer_float_idle __attribute__((sda));
extern float g_enemy_range __attribute__((sda));
extern float g_enemy_facing_limit __attribute__((sda));
extern float g_enemy_attack_time_limit __attribute__((sda));
extern float g_enemy_chase_time_limit __attribute__((sda));
extern float g_enemy_min_state_time __attribute__((sda));
extern float g_enemy_retreat_time_limit __attribute__((sda));
extern int g_enemy_high_health_threshold __attribute__((sda));
extern int g_enemy_low_health_threshold __attribute__((sda));
extern int g_enemy_flee_health_threshold __attribute__((sda));
extern void flying_enemy_init_and_update(Moby_003BF9B0 *);
extern int boss_is_fight_state_four(void),boss_pick_random_ready_attack(void);
extern void moby_queue_hit_default_push(int,int,int,int,float);
extern void moby_queue_hit(int,int,int,int,int,float);
extern int coll_sweep_from_object(void *,void *,int,int,int,int,float,float,float);
extern u8 *SpawnExplosion(void *,int,int,int,int,int,int,int,float,float,int,int,int,void *);
extern void moby_clear_selected(char *),moby_stop_effects(char *);
extern void moby_reset_idle_clear_links(char *),enemy_reset_calm(char *);
extern void enemy_relocate_near_hero(char *),tether_update_glow(char *);
extern void child_update_orientation(char *),moby_tick_timers(char *);
extern void gfx_draw_pulsing_beam(void *);
extern void enemy_snap_to_ground(char *,int);
extern void UpdatePathFollowing(u8 *);
extern float gravity_get_center_distance(char *);
extern void FastVecSub(void *,void *,void *);
extern float moby_measure_step_angle(char *,VecQuad *,char *);
extern float fast_vec_dist(void *,void *),FastVecLength(void *);
extern int IsPathClear(void *,void *,void *);
extern void mothership_project_point_onto_surface(char *,float);
extern unsigned long moby_dispatch_action_by_kind(void *,SDataCallDispatchContext *);
extern void snd_stop_voice(int);
extern void matrix_mul_vec3(void *,void *,void *);
extern void FastVecAdd(void *,void *,void *);
extern void vec_scale_to_length(void *,void *,float),FastVecScale(void *,void *,float);
extern int snd_play_from_class_bank(int,int,char *,int);
extern void stored_object_forward(int,int);
extern int flag_set_first_pending(u8 *),flag_set_second_pending(u8 *);
extern int snd_start_in_slot(int,int,int);
extern void moby_play_anim_and_link(char *,int,int,int,int,float);
extern void hero_launch_hit_effect(char *,float,int,int);
extern void moby_set_state(u8 *,s32,int);
extern void gfx_add_draw_callback_first(void (*)(void *),void *);
extern int moby_call_helper_with_blocks(char *);
extern int CollLine(void *,void *,int,void *,void *);
extern float moby_get_anim_value(char *),math_random_float_range(float,float);
extern int math_is_value_within_step(char *,float);
extern void *ribbon_trail_create(u8 *,u8 *,u8 *,u8,u8,float,float,float,float,short,short,int,int,int,int,int);
extern int actuator_play_pattern(unsigned int);

/* Per-frame update of the boss-like enemy: checks the hero distance and facing, then runs its state machine (idle, chase, attack, charge, hurt) and finishes with the shared timers. */
void enemy_update_state_machine(Moby *object)
{
    float difference[4] __attribute__((aligned(16))),point[4] __attribute__((aligned(16))),local[4] __attribute__((aligned(16)));
    DamoselEnemy2Vars *state=object->pvars;
    int facing,selected,index,mask;
    unsigned long flags;
    float distance,range;
    flying_enemy_init_and_update((Moby_003BF9B0 *)object);
    if (g_boss_part_age_counter>200) return;
    if (boss_is_fight_state_four())
        moby_queue_hit_default_push((int)object,(int)object,0x10000,(int)object->position,(float)g_enemy_effect_param);
    selected=g_selected_moby==object;
    facing=0;
    state->unk_326=0;
    if (selected && (unsigned int)(object->state-9)>2)
        moby_clear_selected((char *)object);
    if (object->state!=13) {
        state->unk_270=gravity_get_center_distance(object->position);
        FastVecSub(difference,(&g_hero.motion),object->position);
        if (moby_measure_step_angle((char *)object,(VecQuad *)difference,0)<=0.7853982f) facing=1;
        distance=fast_vec_dist((&g_hero.motion),object->position);
        range=g_enemy_range;
        state->distance=distance;
        state->unk_324=0;
        if (distance<range)
            state->unk_324=IsPathClear(object,object->position,(&g_hero.motion));
        qcopy(state->unk_300, object->position);
        mothership_project_point_onto_surface(state->unk_300,0.0f);
    }
    if (object->behavior==3) {
        flags=moby_dispatch_action_by_kind(object,(SDataCallDispatchContext *)((char *)state+0x140));
        if (state->sound!=-1) {
            snd_stop_voice(state->sound); state->sound=-1;
        }
        if (object->next_seq==8 && FastVecLength((char *)state+0x1C0)>0.0f) {
            if (state->unk_270<g_mothership_surface_radius) mothership_project_point_onto_surface(object->position,0.0f);
            *(VecQuad *)local=0; local[2]=state->unk_174;
            *(VecQuad *)point=*(VecQuad *)local;
            matrix_mul_vec3(point,point,object->rot_rows);
            FastVecAdd(point,point,object->position);
            vec_scale_to_length(difference,state->unk_1C0,4.0f);
            FastVecAdd(point,point,difference);
            coll_sweep_from_object(object,point,0x90000,0,1,0,5.0f,100.0f,0.0f);
        }
        if ((state->unk_178&1) && state->unk_2A4==0) {
            snd_play_from_class_bank(5,0,(char *)object,0x7E5);
            SpawnExplosion(((char *)state->unk_2A0)+0x10,1,35,20,20,20,45,1,2.5f,20.0f,1,0,0,0);
            state->unk_2A4=1;
            if (state->unk_38==(char *)g_hero.moby) {
                qcopy(difference, object->position);
                mothership_project_point_onto_surface((char *)difference,0.0f);
                index=boss_pick_random_ready_attack();
                if (index!=-1) stored_object_forward((int)(&g_hero.motion),index);
            }
            qcopy(object->position, (&g_hero.motion));
            mothership_project_point_onto_surface(object->position,(-g_mothership_surface_radius)*2.0f);
        }
        if ((flags & 1UL) == 1UL) moby_reset_idle_clear_links((char *)object);
        else if (flag_set_first_pending(object) && object->next_seq==8) {
            snd_start_in_slot(31,0,0);
            moby_play_anim_and_link((char *)object,8,0,4,2,1.0f);
            state->unk_26=25; state->unk_2A6=0;
            SpawnExplosion(((char *)state->unk_2A0)+0x10,0,10,15,15,15,15,0,1.0f,20.0f,0,0,0,0);
        } else if ((flags & 2UL) == 2UL) moby_set_state(object,5,0);
    }
    switch (object->state) {
    case 5:
        if (flag_set_second_pending(object)) {
            moby_play_anim_and_link((char *)object,3,0,4,3,1.0f);
            if (state->sound!=-1) { snd_stop_voice(state->sound); state->sound=-1; }
        }
        if (object->state_time>8) moby_set_state(object,7,1);
        else if (object->state_time>=11) {
            mask=0;
            if (object->next_seq!=3) mask|=1;
            if (((u8 *)((char *)state->unk_2A0))[0x43]!=3) mask|=2;
            if (mask) moby_play_anim_and_link((char *)object,3,0,20,mask,1.0f);
            moby_call_helper_with_blocks((char *)object);
        }
        break;
    case 1:
        if (flag_set_second_pending(object)) enemy_reset_calm((char *)object);
        else if (object->state_time>=6) moby_set_state(object,3,0);
        break;
    case 2:
        object->collision=0;
        if (flag_set_second_pending(object)) {
            enemy_reset_calm((char *)object);
            moby_play_anim_and_link((char *)object,9,0,0,1,1.0f);
            moby_play_anim_and_link((char *)object,1,0,0,2,1.0f);
            enemy_snap_to_ground((char *)object,1);
            state->unk_3BC=1; state->unk_3B8=(float)g_beam_level_limit;
        }
        gfx_add_draw_callback_first(gfx_draw_pulsing_beam,object);
        break;
    case 6:
        enemy_relocate_near_hero((char *)object); break;
    case 3:
        if (flag_set_second_pending(object) && object->next_seq!=1)
            moby_play_anim_and_link((char *)object,1,0,4,3,1.0f);
        moby_call_helper_with_blocks((char *)object);
        if (state->unk_110) {
            moby_set_state(object,5,0);
            moby_play_anim_and_link((char *)object,3,0,10,3,1.0f);
        } else {
            FastVecScale(point,object->rot_rows[2],-3.0f);
            FastVecAdd(point,point,object->position);
            FastVecScale(difference,object->rot_rows[2],0.2f);
            FastVecAdd(difference,difference,object->position);
            if (CollLine(difference,point,18,0,0) && fast_vec_dist(g_coll_line_hit_point_2,object->position)<4.0f)
                moby_set_state(object,4,0);
        }
        break;
    case 4:
        if (flag_set_second_pending(object) && object->next_seq!=2)
            moby_play_anim_and_link((char *)object,2,0,6,3,1.0f);
        else if ((object->anim_flags&2) || moby_get_anim_value((char *)object)>12.0f) {
            moby_set_state(object,5,0);
            moby_play_anim_and_link((char *)object,3,0,20,3,1.0f);
        }
        moby_call_helper_with_blocks((char *)object);
        break;
    case 7:
        if (flag_set_second_pending(object)) {
            state->unk_250=200;
            state->unk_2A8=g_enemy_timer_float_base+math_random_float_range(0.0f,g_enemy_timer_float_base*0.5f);
            state->unk_320=(char *)(&g_hero.motion);
        }
        if (!object->in_view) state->unk_2A8=g_enemy_timer_float_idle;
        else if (state->unk_2A8==g_enemy_timer_float_idle)
            state->unk_2A8=g_enemy_timer_float_base+math_random_float_range(0.0f,g_enemy_timer_float_base*0.5f);
        if (state->unk_250==0) moby_set_state(object,5,0);
        else if (state->unk_324 && facing && state->distance<g_enemy_facing_limit)
            moby_set_state(object,8,2);
        else UpdatePathFollowing(object);
        break;
    case 8:
        if (flag_set_first_pending(object)) state->unk_2A8=g_enemy_timer_float_base+math_random_float_range(0.0f,g_enemy_timer_float_base*0.5f);
        if (((u8 *)((char *)state->unk_2A0))[0x43]!=4) {
            moby_play_anim_and_link((char *)object,4,0,10,2,1.0f);
            *(float *)((u8 *)(state->unk_2A0) + 0x48)=g_mothership_state_param_b;
        }
        if (!state->unk_324 || state->distance>g_enemy_attack_time_limit) {
            moby_set_state(object,5,0); state->unk_250=0;
        } else if (state->distance>g_enemy_chase_time_limit ||
                   ((unsigned int)(object->next_seq-5)<2 && state->distance>g_enemy_chase_time_limit-2.0f)) {
            state->unk_320=(char *)(&g_hero.motion); UpdatePathFollowing(object);
        } else {
            moby_play_anim_and_link((char *)object,3,0,10,1,1.0f); moby_call_helper_with_blocks((char *)object);
        }
        if (math_is_value_within_step(state->unk_2A0,28.0f)) hero_launch_hit_effect((char *)object,g_mothership_effect_radius+g_mothership_effect_radius,(int)g_hero.motion.body_center,0);
        else if (math_is_value_within_step(state->unk_2A0,14.0f)) hero_launch_hit_effect((char *)object,g_mothership_effect_radius+g_mothership_effect_radius,(int)g_hero.motion.body_center,1);
        break;
    case 9:
        if (flag_set_first_pending(object)) {
            moby_play_anim_and_link((char *)object,6,0,12,1,g_enemy_state_anim_blend);
            moby_play_anim_and_link((char *)object,8,0,12,2,4.0f);
            moby_stop_effects((char *)object);
            state->unk_328=ribbon_trail_create(state->start_pos,object,state->target_pos,50,70,0.7f,0.85f,0.5f,1.2f,30,5,0x7F7F7F,0x7F7F7F,0,-1,0);
            state->unk_32C=ribbon_trail_create(state->start_pos,object,state->target_pos,50,70,1.9f,2.05f,0.5f,1.2f,10,2,0x3F00000,0x3F0000,0,-1,0);
            state->unk_2A8=g_enemy_timer_float_alt;
            state->sound=snd_play_from_class_bank(4,4,(char *)object,0x7E5);
        }
        if (!state->unk_324 || state->distance>g_enemy_attack_time_limit) {
            moby_set_state(object,5,0); state->unk_250=0; break;
        }
        moby_transform_joint_to_world(state->unk_2A0,1,state->start_pos);
        moby_transform_joint_to_world(state->unk_2A0,0,state->target_pos);
        if ((int)object->state_time>g_enemy_high_health_threshold) {
            state->unk_320=(char *)(&g_hero.motion);
            if (state->distance<g_enemy_min_state_time) moby_set_state(object,10,2);
            UpdatePathFollowing(object);
        }
        break;
    case 10:
        if (!state->unk_324 || state->distance>g_enemy_retreat_time_limit) { moby_set_state(object,5,0); break; }
        moby_transform_joint_to_world(state->unk_2A0,1,state->start_pos);
        moby_transform_joint_to_world(state->unk_2A0,0,state->target_pos);
        if (flag_set_first_pending(object)) {
            moby_stop_effects((char *)object);
            state->unk_328=ribbon_trail_create(state->start_pos,object,(u8 *)g_boss_hit_point,95,80,4.0f,4.25f,0.7f,1.3f,35,5,0x5F0000,0x5F2020,0,-1,0);
            state->unk_32C=ribbon_trail_create(state->target_pos,object,(u8 *)g_boss_hit_point,95,80,4.0f,4.25f,0.7f,1.3f,35,5,0x5F0000,0x5F2020,0,-1,0);
            break;
        }
        if ((int)object->state_time<=g_enemy_low_health_threshold) break;
        FastVecAdd(difference,state->start_pos,state->target_pos);
        FastVecScale(difference,difference,0.5f);
        if (fast_vec_dist(difference,g_boss_hit_point)<g_enemy_arrive_distance) {
            vec_scale_to_length(point,((char *)state->unk_2A0)+0xE0,0.25f);
            FastVecAdd(point,point,((char *)state->unk_2A0)+0xC0);
            FastVecScale(point,point,15.0f); point[3]=HIT_PUSH_MARK;
            moby_queue_hit((int)g_hero.moby,(int)object,0x10007,(int)object->position,(int)point,g_mothership_impact_param);
            actuator_play_pattern(43);
            SpawnExplosion(g_boss_hit_point,1,10,10,10,10,45,0,1.2f,20.0f,0,1,0,0);
            state->unk_3BE=1;
        }
        moby_set_state(object,11,2);
        break;
    case 11:
        if (flag_set_first_pending(object)) {
            if (state->sound!=-1) { snd_stop_voice(state->sound); state->sound=-1; }
        } else if ((int)object->state_time>g_enemy_flee_health_threshold) { moby_clear_selected((char *)object); moby_set_state(object,5,0); } else {
            if ((int)object->state_time>=g_enemy_flee_health_threshold-5 && state->unk_3BE) {
                snd_start_in_slot(29,0,0); state->unk_3BE=0; actuator_play_pattern(43);
            }
        }
        break;
    case 12:
    case 13:
        break;
    }
    moby_tick_timers((char *)object);
    if (object->state!=13) { child_update_orientation((char *)object); tether_update_glow((char *)object); }
}
