#include "include_asm.h"

#include "common.h"
#include "pvars/damosel_enemy2.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "structs/hit_info.h"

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
extern int math_is_value_within_step_us2(char *,float);
extern void *ribbon_trail_create(u8 *,u8 *,u8 *,u8,u8,float,float,float,float,short,short,int,int,int,int,int);
extern int actuator_play_pattern(unsigned int);

/* Per-frame update of the boss-like enemy: checks the hero distance and facing, then runs its state machine (idle, chase, attack, charge, hurt) and finishes with the shared timers (USA v2.00). */
void enemy_update_state_machine_us2(Moby *moby)
{
    float delta[4] __attribute__((aligned(16))),point[4] __attribute__((aligned(16))),local[4] __attribute__((aligned(16)));
    DamoselEnemy2Vars *vars=moby->pvars;
    int facing,selected,index,mask;
    unsigned long flags;
    float distance,range;
    flying_enemy_init_and_update((Moby_003BF9B0 *)moby);
    if (g_boss_part_age_counter>200) return;
    if (boss_is_fight_state_four())
        moby_queue_hit_default_push((int)moby,(int)moby,0x10000,(int)moby->position,(float)g_enemy_effect_param);
    selected=g_selected_moby==moby;
    facing=0;
    vars->unk_326=0;
    if (selected && (unsigned int)(moby->state-9)>2)
        moby_clear_selected((char *)moby);
    if (moby->state!=13) {
        vars->height=gravity_get_center_distance(moby->position);
        FastVecSub(delta,(&g_hero.motion),moby->position);
        if (moby_measure_step_angle((char *)moby,(VecQuad *)delta,0)<=0.7853982f) facing=1;
        distance=fast_vec_dist((&g_hero.motion),moby->position);
        range=g_enemy_range;
        vars->distance=distance;
        vars->sees_hero=0;
        if (distance<range)
            vars->sees_hero=IsPathClear(moby,moby->position,(&g_hero.motion));
        qcopy(vars->goal, moby->position);
        mothership_project_point_onto_surface(vars->goal,0.0f);
    }
    if (moby->behavior==3) {
        flags=moby_dispatch_action_by_kind(moby,(SDataCallDispatchContext *)&vars->reaction.fade.timer);
        if (vars->sound!=-1) {
            snd_stop_voice(vars->sound); vars->sound=-1;
        }
        if (moby->next_seq==8 && FastVecLength(vars->reaction.velocity)>0.0f) {
            if (vars->height<g_mothership_surface_radius) mothership_project_point_onto_surface(moby->position,0.0f);
            *(VecQuad *)local=0; local[2]=vars->reaction.height;
            *(VecQuad *)point=*(VecQuad *)local;
            matrix_mul_vec3(point,point,moby->rot_rows);
            FastVecAdd(point,point,moby->position);
            vec_scale_to_length(delta,vars->reaction.velocity,4.0f);
            FastVecAdd(point,point,delta);
            coll_sweep_from_object(moby,point,0x90000,0,1,0,5.0f,100.0f,0.0f);
        }
        if ((vars->reaction.flags&1) && vars->was_hit==0) {
            snd_play_from_class_bank(5,0,(char *)moby,0x7E5);
            SpawnExplosion(((char *)vars->target_moby)+0x10,1,35,20,20,20,45,1,2.5f,20.0f,1,0,0,0);
            vars->was_hit=1;
            if ((void *)vars->info.attacker==(char *)g_hero.moby) {
                qcopy(delta, moby->position);
                mothership_project_point_onto_surface((char *)delta,0.0f);
                index=boss_pick_random_ready_attack();
                if (index!=-1) stored_object_forward((int)(&g_hero.motion),index);
            }
            qcopy(moby->position, (&g_hero.motion));
            mothership_project_point_onto_surface(moby->position,(-g_mothership_surface_radius)*2.0f);
        }
        if ((flags & 1UL) == 1UL) moby_reset_idle_clear_links((char *)moby);
        else if (flag_set_first_pending(moby) && moby->next_seq==8) {
            snd_start_in_slot(31,0,0);
            moby_play_anim_and_link((char *)moby,8,0,4,2,1.0f);
            vars->info.hit_timer=25; vars->timer_2A6=0;
            SpawnExplosion(((char *)vars->target_moby)+0x10,0,10,15,15,15,15,0,1.0f,20.0f,0,0,0,0);
        } else if ((flags & 2UL) == 2UL) moby_set_state(moby,5,0);
    }
    switch (moby->state) {
    case 5:
        if (flag_set_second_pending(moby)) {
            moby_play_anim_and_link((char *)moby,3,0,4,3,1.0f);
            if (vars->sound!=-1) { snd_stop_voice(vars->sound); vars->sound=-1; }
        }
        if (moby->state_time>8) moby_set_state(moby,7,1);
        else if (moby->state_time>=11) {
            mask=0;
            if (moby->next_seq!=3) mask|=1;
            if (((u8 *)((char *)vars->target_moby))[0x43]!=3) mask|=2;
            if (mask) moby_play_anim_and_link((char *)moby,3,0,20,mask,1.0f);
            moby_call_helper_with_blocks((char *)moby);
        }
        break;
    case 1:
        if (flag_set_second_pending(moby)) enemy_reset_calm((char *)moby);
        else if (moby->state_time>=6) moby_set_state(moby,3,0);
        break;
    case 2:
        moby->collision=0;
        if (flag_set_second_pending(moby)) {
            enemy_reset_calm((char *)moby);
            moby_play_anim_and_link((char *)moby,9,0,0,1,1.0f);
            moby_play_anim_and_link((char *)moby,1,0,0,2,1.0f);
            enemy_snap_to_ground((char *)moby,1);
            vars->beam_charges=1; vars->beam_level=(float)g_beam_level_limit;
        }
        gfx_add_draw_callback_first(gfx_draw_pulsing_beam,moby);
        break;
    case 6:
        enemy_relocate_near_hero((char *)moby); break;
    case 3:
        if (flag_set_second_pending(moby) && moby->next_seq!=1)
            moby_play_anim_and_link((char *)moby,1,0,4,3,1.0f);
        moby_call_helper_with_blocks((char *)moby);
        if (vars->move.ground_frames) {
            moby_set_state(moby,5,0);
            moby_play_anim_and_link((char *)moby,3,0,10,3,1.0f);
        } else {
            FastVecScale(point,moby->rot_rows[2],-3.0f);
            FastVecAdd(point,point,moby->position);
            FastVecScale(delta,moby->rot_rows[2],0.2f);
            FastVecAdd(delta,delta,moby->position);
            if (CollLine(delta,point,18,0,0) && fast_vec_dist(g_coll_line_hit_point_2,moby->position)<4.0f)
                moby_set_state(moby,4,0);
        }
        break;
    case 4:
        if (flag_set_second_pending(moby) && moby->next_seq!=2)
            moby_play_anim_and_link((char *)moby,2,0,6,3,1.0f);
        else if ((moby->anim_flags&MOBY_ANIM_ENDED) || moby_get_anim_value((char *)moby)>12.0f) {
            moby_set_state(moby,5,0);
            moby_play_anim_and_link((char *)moby,3,0,20,3,1.0f);
        }
        moby_call_helper_with_blocks((char *)moby);
        break;
    case 7:
        if (flag_set_second_pending(moby)) {
            vars->unk_250=200;
            vars->attack_delay=g_enemy_timer_float_base+math_random_float_range(0.0f,g_enemy_timer_float_base*0.5f);
            vars->target=(char *)(&g_hero.motion);
        }
        if (!moby->in_view) vars->attack_delay=g_enemy_timer_float_idle;
        else if (vars->attack_delay==g_enemy_timer_float_idle)
            vars->attack_delay=g_enemy_timer_float_base+math_random_float_range(0.0f,g_enemy_timer_float_base*0.5f);
        if (vars->unk_250==0) moby_set_state(moby,5,0);
        else if (vars->sees_hero && facing && vars->distance<g_enemy_facing_limit)
            moby_set_state(moby,8,2);
        else UpdatePathFollowing(moby);
        break;
    case 8:
        if (flag_set_first_pending(moby)) vars->attack_delay=g_enemy_timer_float_base+math_random_float_range(0.0f,g_enemy_timer_float_base*0.5f);
        if (((u8 *)((char *)vars->target_moby))[0x43]!=4) {
            moby_play_anim_and_link((char *)moby,4,0,10,2,1.0f);
            *(float *)((u8 *)(vars->target_moby) + 0x48)=g_mothership_state_param_b;
        }
        if (!vars->sees_hero || vars->distance>g_enemy_attack_time_limit) {
            moby_set_state(moby,5,0); vars->unk_250=0;
        } else if (vars->distance>g_enemy_chase_time_limit ||
                   ((unsigned int)(moby->next_seq-5)<2 && vars->distance>g_enemy_chase_time_limit-2.0f)) {
            vars->target=(char *)(&g_hero.motion); UpdatePathFollowing(moby);
        } else {
            moby_play_anim_and_link((char *)moby,3,0,10,1,1.0f); moby_call_helper_with_blocks((char *)moby);
        }
        if (math_is_value_within_step_us2(vars->target_moby,28.0f)) hero_launch_hit_effect((char *)moby,g_mothership_effect_radius+g_mothership_effect_radius,(int)g_hero.motion.body_center,0);
        else if (math_is_value_within_step_us2(vars->target_moby,14.0f)) hero_launch_hit_effect((char *)moby,g_mothership_effect_radius+g_mothership_effect_radius,(int)g_hero.motion.body_center,1);
        break;
    case 9:
        if (flag_set_first_pending(moby)) {
            moby_play_anim_and_link((char *)moby,6,0,12,1,g_enemy_state_anim_blend);
            moby_play_anim_and_link((char *)moby,8,0,12,2,4.0f);
            moby_stop_effects((char *)moby);
            vars->beam=ribbon_trail_create(vars->start_pos,moby,vars->target_pos,50,70,0.7f,0.85f,0.5f,1.2f,30,5,0x7F7F7F,0x7F7F7F,0,-1,0);
            vars->beam_glow=ribbon_trail_create(vars->start_pos,moby,vars->target_pos,50,70,1.9f,2.05f,0.5f,1.2f,10,2,0x3F00000,0x3F0000,0,-1,0);
            vars->attack_delay=g_enemy_timer_float_alt;
            vars->sound=snd_play_from_class_bank(4,4,(char *)moby,0x7E5);
        }
        if (!vars->sees_hero || vars->distance>g_enemy_attack_time_limit) {
            moby_set_state(moby,5,0); vars->unk_250=0; break;
        }
        moby_transform_joint_to_world(vars->target_moby,1,vars->start_pos);
        moby_transform_joint_to_world(vars->target_moby,0,vars->target_pos);
        if ((int)moby->state_time>g_enemy_high_health_threshold) {
            vars->target=(char *)(&g_hero.motion);
            if (vars->distance<g_enemy_min_state_time) moby_set_state(moby,10,2);
            UpdatePathFollowing(moby);
        }
        break;
    case 10:
        if (!vars->sees_hero || vars->distance>g_enemy_retreat_time_limit) { moby_set_state(moby,5,0); break; }
        moby_transform_joint_to_world(vars->target_moby,1,vars->start_pos);
        moby_transform_joint_to_world(vars->target_moby,0,vars->target_pos);
        if (flag_set_first_pending(moby)) {
            moby_stop_effects((char *)moby);
            vars->beam=ribbon_trail_create(vars->start_pos,moby,(u8 *)g_boss_hit_point,95,80,4.0f,4.25f,0.7f,1.3f,35,5,0x5F0000,0x5F2020,0,-1,0);
            vars->beam_glow=ribbon_trail_create(vars->target_pos,moby,(u8 *)g_boss_hit_point,95,80,4.0f,4.25f,0.7f,1.3f,35,5,0x5F0000,0x5F2020,0,-1,0);
            break;
        }
        if ((int)moby->state_time<=g_enemy_low_health_threshold) break;
        FastVecAdd(delta,vars->start_pos,vars->target_pos);
        FastVecScale(delta,delta,0.5f);
        if (fast_vec_dist(delta,g_boss_hit_point)<g_enemy_arrive_distance) {
            vec_scale_to_length(point,((char *)vars->target_moby)+0xE0,0.25f);
            FastVecAdd(point,point,((char *)vars->target_moby)+0xC0);
            FastVecScale(point,point,15.0f); point[3]=HIT_PUSH_MARK;
            moby_queue_hit((int)g_hero.moby,(int)moby,0x10007,(int)moby->position,(int)point,g_mothership_impact_param);
            actuator_play_pattern(43);
            SpawnExplosion(g_boss_hit_point,1,10,10,10,10,45,0,1.2f,20.0f,0,1,0,0);
            vars->can_flee=1;
        }
        moby_set_state(moby,11,2);
        break;
    case 11:
        if (flag_set_first_pending(moby)) {
            if (vars->sound!=-1) { snd_stop_voice(vars->sound); vars->sound=-1; }
        } else if ((int)moby->state_time>g_enemy_flee_health_threshold) { moby_clear_selected((char *)moby); moby_set_state(moby,5,0); } else {
            if ((int)moby->state_time>=g_enemy_flee_health_threshold-5 && vars->can_flee) {
                snd_start_in_slot(29,0,0); vars->can_flee=0; actuator_play_pattern(43);
            }
        }
        break;
    case 12:
    case 13:
        break;
    }
    moby_tick_timers((char *)moby);
    if (moby->state!=13) { child_update_orientation((char *)moby); tether_update_glow((char *)moby); }
}
