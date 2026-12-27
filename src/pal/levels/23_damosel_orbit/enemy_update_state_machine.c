#include "names.h"
/* enemy_update_state_machine_pal, the PAL copy of enemy_update_state_machine: the same C, where rename flying_enemy_init_and_update becomes flying_enemy_init_and_update_pal; rename SpawnExplosion becomes SpawnExplosion_pal; rename moby_play_anim_and_link becomes moby_play_anim_and_link_pal; rename enemy_reset_calm becomes enemy_reset_calm_pal; rename enemy_snap_to_ground becomes enemy_snap_to_ground_pal; rename enemy_relocate_near_hero becomes enemy_relocate_near_hero_pal; rename moby_update_collision_controller becomes moby_call_helper_with_blocks_pal; rename UpdatePathFollowing becomes path_following_update_pal; rename moby_anim_passes becomes moby_anim_passes_pal; rename hero_launch_hit_effect becomes hero_launch_hit_effect_pal; rename child_update_orientation becomes child_update_orientation_pal; rename tether_update_glow becomes tether_update_glow_pal; .... */
#include "common.h"
#include "units.h"
#include "pal_frames.h"
#include "pvars/damosel_enemy2.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "structs/hit_info.h"
#include "vector_math.h"
#include "game/audio.h"
#include "game/collision.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "game/render.h"

typedef struct {
    u8 reserved_00[0x18]; u8 enabled,count,kind;
    u8 reserved_1b[0x65]; u8 payload[1];
} SDataCallDispatchContext;

/* enemy_update_state_machine_pal is a unit of its own: it reads $gp (hence -g8) and has a switch.
   Two return types decide its bytes, and both are the callees' real ones:
   - moby_call_helper_with_blocks_pal returns int: it leaves coll_update_controller's status in v0, which that function
     sets on every path. A call's unused result still occupies v0 for a local set by the next insn,
     so the f110 test right after the call loads into v1 as retail does.
   - moby_queue_hit is void moby_queue_hit.c: a result would change the post-reload ranking of
     its argument setup. */

typedef struct Moby_003BF9B0 Moby_003BF9B0;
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
extern void flying_enemy_init_and_update_pal(Moby_003BF9B0 *);
extern int boss_is_fight_state_four(void),boss_pick_random_ready_attack(void);
extern int coll_sweep_from_object(void *,void *,int,int,int,int,float,float,float);
extern u8 *SpawnExplosion_pal(void *,int,int,int,int,int,int,int,float,float,int,int,int,void *);
extern void moby_clear_selected(char *),moby_stop_effects(char *);
extern void moby_reset_idle_clear_links(char *),enemy_reset_calm_pal(char *);
extern void enemy_relocate_near_hero_pal(char *),tether_update_glow_pal(char *);
extern void child_update_orientation_pal(char *),moby_tick_timers(char *);
extern void gfx_draw_pulsing_beam(void *);
extern void enemy_snap_to_ground_pal(char *,int);
extern void path_following_update_pal(u8 *);
extern int IsPathClear(void *,void *,void *);
extern void mothership_project_point_onto_surface(char *,float);
extern void moby_play_anim_and_link_pal(char *,int,int,int,int,float);
extern void hero_launch_hit_effect_pal(char *,float,f32 *,int);
extern int moby_call_helper_with_blocks_pal(char *);
extern int moby_anim_passes_pal(char *,float);
extern void *ribbon_trail_create(u8 *,u8 *,u8 *,u8,u8,float,float,float,float,short,short,int,int,int,int,int);

/* Runs the enemy's state machine: updates its distance to the hero, then handles its states (idle, charge, beam attack, retreat). (PAL) */
void enemy_update_state_machine_pal(Moby *object)
{
    float difference[4] __attribute__((aligned(16))),point[4] __attribute__((aligned(16))),local[4] __attribute__((aligned(16)));
    DamoselEnemy2Vars *vars=object->pvars;
    int facing,selected,index,mask;
    unsigned long flags;
    float distance,range;
    flying_enemy_init_and_update_pal((Moby_003BF9B0 *)object);
    if (g_boss_part_age_counter>200) return;
    if (boss_is_fight_state_four())
        moby_queue_hit_default_push(object,object,0x10000,object->position,(float)g_enemy_effect_param);
    selected=g_selected_moby==object;
    facing=0;
    vars->unk_326=0;
    if (selected && (unsigned int)(object->state-9)>2)
        moby_clear_selected(object);
    if (object->state!=DAMOSEL_WALKER_IS_OFF) {
        vars->height=gravity_get_center_distance(object->position);
        FastVecSub(difference,g_hero.motion.pos,object->position);
        if (moby_measure_step_angle(object,(VecQuad *)difference,0)<=(PI / 4)) facing=1;
        distance=fast_vec_dist(g_hero.motion.pos,object->position);
        range=g_enemy_range;
        vars->distance=distance;
        vars->sees_hero=0;
        if (distance<range)
            vars->sees_hero=IsPathClear(object,object->position,g_hero.motion.pos);
        qcopy(vars->goal, object->position);
        mothership_project_point_onto_surface(vars->goal,0.0f);
    }
    if (object->behavior==DAMOSEL_WALKER_WAS_HIT) {
        flags=moby_dispatch_action_by_kind(object,(SDataCallDispatchContext *)&vars->reaction.fade.timer);
        if (vars->sound!=-1) {
            snd_stop_voice(vars->sound); vars->sound=-1;
        }
        if (object->next_seq==8 && FastVecLength(vars->reaction.velocity)>0.0f) {
            if (vars->height<g_mothership_surface_radius) mothership_project_point_onto_surface(object->position,0.0f);
            *(VecQuad *)local=0; local[2]=vars->reaction.height;
            vec_copy(point, local);
            matrix_mul_vec3(point,point,object->rot_rows);
            FastVecAdd(point,point,object->position);
            vec_scale_to_length(difference,vars->reaction.velocity,4.0f);
            FastVecAdd(point,point,difference);
            coll_sweep_from_object(object, point, 0x90000, 0, 1, 0, 5.0f, 100.0f, 0.0f);
        }
        if ((vars->reaction.flags&1) && vars->was_hit==0) {
            snd_play_from_class_bank(5,0,(char *)object,0x7E5);
            SpawnExplosion_pal(((char *)vars->target_moby)+0x10,1,35,20,20,20,45,1,2.5f,20.0f,1,0,0,0);
            vars->was_hit=1;
            if ((void *)vars->info.attacker==g_hero.moby) {
                qcopy(difference, object->position);
                mothership_project_point_onto_surface(difference,0.0f);
                index=boss_pick_random_ready_attack();
                if (index!=-1) stored_object_forward(g_hero.motion.pos,index);
            }
            qcopy(object->position, g_hero.motion.pos);
            mothership_project_point_onto_surface(object->position,(-g_mothership_surface_radius)*2.0f);
        }
        if ((flags & 1UL) == 1UL) moby_reset_idle_clear_links(object);
        else if (moby_enters_state(object) && object->next_seq==8) {
            snd_start_in_slot(31,0,0);
            moby_play_anim_and_link_pal((char *)object,8,0,3,2,1.0f);
            vars->info.hit_timer=21; vars->timer_2A6=0;
            SpawnExplosion_pal(((char *)vars->target_moby)+0x10,0,10,15,15,15,15,0,1.0f,20.0f,0,0,0,0);
        } else if ((flags & 2UL) == 2UL) moby_set_state(object,DAMOSEL_WALKER_STANDS,DAMOSEL_WALKER_IS_CALM);
    }
    switch (object->state) {
    case DAMOSEL_WALKER_STANDS:
        if (moby_enters_behavior(object)) {
            moby_play_anim_and_link_pal((char *)object,3,0,3,3,1.0f);
            if (vars->sound!=-1) { snd_stop_voice(vars->sound); vars->sound=-1; }
        }
        if (object->state_time>7) moby_set_state(object,DAMOSEL_WALKER_WALKS,DAMOSEL_WALKER_FOLLOWS_HERO);
        else if (object->state_time>=9) {
            mask=0;
            if (object->next_seq!=3) mask|=1;
            if (((u8 *)((char *)vars->target_moby))[0x43]!=3) mask|=2;
            if (mask) moby_play_anim_and_link_pal((char *)object,3,0,17,mask,1.0f);
            moby_call_helper_with_blocks_pal((char *)object);
        }
        break;
    case DAMOSEL_WALKER_STARTS:
        if (moby_enters_behavior(object)) enemy_reset_calm_pal((char *)object);
        else if (object->state_time>=5) moby_set_state(object,DAMOSEL_WALKER_FALLS,DAMOSEL_WALKER_IS_CALM);
        break;
    case DAMOSEL_WALKER_APPEARS:
        object->collision=0;
        if (moby_enters_behavior(object)) {
            enemy_reset_calm_pal((char *)object);
            moby_play_anim_and_link_pal((char *)object,9,0,0,1,1.0f);
            moby_play_anim_and_link_pal((char *)object,1,0,0,2,1.0f);
            enemy_snap_to_ground_pal((char *)object,1);
            vars->beam_charges=1; vars->beam_level=(float)g_beam_level_limit;
        }
        gfx_add_draw_callback_first(gfx_draw_pulsing_beam,object);
        break;
    case DAMOSEL_WALKER_IS_MOVED_NEAR_HERO:
        enemy_relocate_near_hero_pal((char *)object); break;
    case DAMOSEL_WALKER_FALLS:
        if (moby_enters_behavior(object) && object->next_seq!=1)
            moby_play_anim_and_link_pal((char *)object,1,0,3,3,1.0f);
        moby_call_helper_with_blocks_pal((char *)object);
        if (vars->move.ground_frames) {
            moby_set_state(object,DAMOSEL_WALKER_STANDS,DAMOSEL_WALKER_IS_CALM);
            moby_play_anim_and_link_pal((char *)object,3,0,8,3,1.0f);
        } else {
            FastVecScale(point,object->rot_rows[2],-3.0f);
            FastVecAdd(point,point,object->position);
            FastVecScale(difference,object->rot_rows[2],0.2f);
            FastVecAdd(difference,difference,object->position);
            if (CollLine(difference,point,18,0,0) && fast_vec_dist(g_coll_line_hit_point_2,object->position)<4.0f)
                moby_set_state(object,DAMOSEL_WALKER_LANDS,DAMOSEL_WALKER_IS_CALM);
        }
        break;
    case DAMOSEL_WALKER_LANDS:
        if (moby_enters_behavior(object) && object->next_seq!=2)
            moby_play_anim_and_link_pal((char *)object,2,0,5,3,1.0f);
        else if ((object->anim_flags&MOBY_ANIM_ENDED) || moby_get_anim_value((char *)object)>12.0f) {
            moby_set_state(object,DAMOSEL_WALKER_STANDS,DAMOSEL_WALKER_IS_CALM);
            moby_play_anim_and_link_pal((char *)object,3,0,17,3,1.0f);
        }
        moby_call_helper_with_blocks_pal((char *)object);
        break;
    case DAMOSEL_WALKER_WALKS:
        if (moby_enters_behavior(object)) {
            vars->unk_250=167;
            vars->attack_delay=g_enemy_timer_float_base+math_random_float_range(0.0f,g_enemy_timer_float_base*0.5f);
            vars->target=(char *)g_hero.motion.pos;
        }
        if (!object->in_view) vars->attack_delay=g_enemy_timer_float_idle;
        else if (vars->attack_delay==g_enemy_timer_float_idle)
            vars->attack_delay=g_enemy_timer_float_base+math_random_float_range(0.0f,g_enemy_timer_float_base*0.5f);
        if (vars->unk_250==0) moby_set_state(object,DAMOSEL_WALKER_STANDS,DAMOSEL_WALKER_IS_CALM);
        else if (vars->sees_hero && facing && vars->distance<g_enemy_facing_limit)
            moby_set_state(object,DAMOSEL_WALKER_SHOOTS,DAMOSEL_WALKER_FIGHTS);
        else path_following_update_pal(object);
        break;
    case DAMOSEL_WALKER_SHOOTS:
        if (moby_enters_state(object)) vars->attack_delay=g_enemy_timer_float_base+math_random_float_range(0.0f,g_enemy_timer_float_base*0.5f);
        if (((u8 *)((char *)vars->target_moby))[0x43]!=4) {
            moby_play_anim_and_link_pal((char *)object,4,0,8,2,1.0f);
            *(float *)((u8 *)(vars->target_moby) + 0x48)=g_mothership_state_param_b;
        }
        if (!vars->sees_hero || vars->distance>g_enemy_attack_time_limit) {
            moby_set_state(object,DAMOSEL_WALKER_STANDS,DAMOSEL_WALKER_IS_CALM); vars->unk_250=0;
        } else if (vars->distance>g_enemy_chase_time_limit ||
                   ((unsigned int)(object->next_seq-5)<2 && vars->distance>g_enemy_chase_time_limit-2.0f)) {
            vars->target=(char *)g_hero.motion.pos; path_following_update_pal(object);
        } else {
            moby_play_anim_and_link_pal((char *)object,3,0,8,1,1.0f); moby_call_helper_with_blocks_pal((char *)object);
        }
        if (moby_anim_passes_pal(vars->target_moby,28.0f)) hero_launch_hit_effect_pal((char *)object,g_mothership_effect_radius+g_mothership_effect_radius,g_hero.motion.body_center,0);
        else if (moby_anim_passes_pal(vars->target_moby,14.0f)) hero_launch_hit_effect_pal((char *)object,g_mothership_effect_radius+g_mothership_effect_radius,g_hero.motion.body_center,1);
        break;
    case DAMOSEL_WALKER_AIMS_BEAM:
        if (moby_enters_state(object)) {
            moby_play_anim_and_link_pal((char *)object,6,0,10,1,g_enemy_state_anim_blend);
            moby_play_anim_and_link_pal((char *)object,8,0,10,2,4.0f);
            moby_stop_effects((char *)object);
            vars->beam=ribbon_trail_create(vars->start_pos,object,vars->target_pos,50,70,0.7f,0.85f,0.5f,1.2f,30,5,0x7F7F7F,0x7F7F7F,0,-1,0);
            vars->beam_glow=ribbon_trail_create(vars->start_pos,object,vars->target_pos,50,70,1.9f,2.05f,0.5f,1.2f,10,2,0x3F00000,0x3F0000,0,-1,0);
            vars->attack_delay=g_enemy_timer_float_alt;
            vars->sound=snd_play_from_class_bank(4,4,(char *)object,0x7E5);
        }
        if (!vars->sees_hero || vars->distance>g_enemy_attack_time_limit) {
            moby_set_state(object,DAMOSEL_WALKER_STANDS,DAMOSEL_WALKER_IS_CALM); vars->unk_250=0; break;
        }
        moby_transform_joint_to_world(vars->target_moby,1,vars->start_pos);
        moby_transform_joint_to_world(vars->target_moby,0,vars->target_pos);
        if ((int)object->state_time>g_enemy_high_health_threshold) {
            vars->target=(char *)g_hero.motion.pos;
            if (vars->distance<g_enemy_min_state_time) moby_set_state(object,DAMOSEL_WALKER_FIRES_BEAM,DAMOSEL_WALKER_FIGHTS);
            path_following_update_pal(object);
        }
        break;
    case DAMOSEL_WALKER_FIRES_BEAM:
        if (!vars->sees_hero || vars->distance>g_enemy_retreat_time_limit) { moby_set_state(object,DAMOSEL_WALKER_STANDS,DAMOSEL_WALKER_IS_CALM); break; }
        moby_transform_joint_to_world(vars->target_moby,1,vars->start_pos);
        moby_transform_joint_to_world(vars->target_moby,0,vars->target_pos);
        if (moby_enters_state(object)) {
            moby_stop_effects((char *)object);
            vars->beam=ribbon_trail_create(vars->start_pos,object,(u8 *)g_boss_hit_point,95,80,4.0f,4.25f,0.7f,1.3f,35,5,0x5F0000,0x5F2020,0,-1,0);
            vars->beam_glow=ribbon_trail_create(vars->target_pos,object,(u8 *)g_boss_hit_point,95,80,4.0f,4.25f,0.7f,1.3f,35,5,0x5F0000,0x5F2020,0,-1,0);
            break;
        }
        if ((int)object->state_time<=g_enemy_low_health_threshold) break;
        FastVecAdd(difference,vars->start_pos,vars->target_pos);
        FastVecScale(difference,difference,0.5f);
        if (fast_vec_dist(difference,g_boss_hit_point)<g_enemy_arrive_distance) {
            vec_scale_to_length(point,((char *)vars->target_moby)+0xE0,0.25f);
            FastVecAdd(point,point,((char *)vars->target_moby)+0xC0);
            FastVecScale(point,point,15.0f); point[3]=HIT_PUSH_MARK;
            moby_queue_hit(g_hero.moby,object,0x10007,object->position,point,g_mothership_impact_param);
            actuator_play_pattern(43);
            SpawnExplosion_pal(g_boss_hit_point,1,10,10,10,10,45,0,1.2f,20.0f,0,1,0,0);
            vars->can_flee=1;
        }
        moby_set_state(object,DAMOSEL_WALKER_ENDS_BEAM,DAMOSEL_WALKER_FIGHTS);
        break;
    case DAMOSEL_WALKER_ENDS_BEAM:
        if (moby_enters_state(object)) {
            if (vars->sound!=-1) { snd_stop_voice(vars->sound); vars->sound=-1; }
        } else if ((int)object->state_time>PAL_FRAMES(g_enemy_flee_health_threshold)) { moby_clear_selected((char *)object); moby_set_state(object,DAMOSEL_WALKER_STANDS,DAMOSEL_WALKER_IS_CALM); } else {
            if ((int)object->state_time>=PAL_FRAMES(g_enemy_flee_health_threshold-5) && vars->can_flee) {
                snd_start_in_slot(29,0,0); vars->can_flee=0; actuator_play_pattern(43);
            }
        }
        break;
    case DAMOSEL_WALKER_IS_HIT:
    case DAMOSEL_WALKER_IS_OFF:
        break;
    }
    moby_tick_timers((char *)object);
    if (object->state!=DAMOSEL_WALKER_IS_OFF) { child_update_orientation_pal((char *)object); tether_update_glow_pal((char *)object); }
}
