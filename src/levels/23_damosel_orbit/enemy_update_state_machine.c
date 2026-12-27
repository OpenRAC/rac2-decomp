#include "common.h"
#include "units.h"
#include "pvars/damosel_enemy2.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "structs/hit_info.h"
#include "vector_math.h"
#include "game/audio.h"
#include "game/collision.h"
#include "game/math.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "game/render.h"

/* enemy_update_state_machine is a unit of its own: it reads $gp (hence -g8) and has a switch.
   Two return types decide its bytes, and both are the callees' real ones:
   - moby_update_collision_controller returns int: it leaves coll_update_controller's status in v0, which that function
     sets on every path. A call's unused result still occupies v0 for a local set by the next insn,
     so the f110 test right after the call loads into v1 as retail does.
   - moby_queue_hit is void moby_queue_hit.c: a result would change the post-reload ranking of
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
extern int coll_sweep_from_object(void *, void *, float, int, float, float, int, int, int);
extern u8 *SpawnExplosion(void *, float, int, int, int, int, int, int, int, int, int, int, void *, float);
extern void moby_clear_selected(char *),moby_stop_effects(char *);
extern void moby_reset_idle_clear_links(char *),enemy_reset_calm(char *);
extern void enemy_relocate_near_hero(char *),tether_update_glow(char *);
extern void child_update_orientation(char *),moby_tick_timers(char *);
extern void gfx_draw_pulsing_beam(void *);
extern void enemy_snap_to_ground(char *,int);
extern void UpdatePathFollowing(u8 *);
extern int IsPathClear(void *,void *,void *);
extern void mothership_project_point_onto_surface(char *,float);
extern void hero_launch_hit_effect(char *,float,f32 *,int);
extern void *ribbon_trail_create(u8 *,u8 *,u8 *,u8,u8,float,float,float,float,short,short,int,int,int,int,int);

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
        moby_queue_hit_default_push(object,object,0x10000,object->position,(float)g_enemy_effect_param);
    selected=g_selected_moby==object;
    facing=0;
    state->unk_326=0;
    if (selected && (unsigned int)(object->state-9)>2)
        moby_clear_selected(object);
    if (object->state!=DAMOSEL_WALKER_IS_OFF) {
        state->height=gravity_get_center_distance(object->position);
        FastVecSub(difference,g_hero.motion.pos,object->position);
        if (moby_measure_step_angle(object,(VecQuad *)difference,0)<=(PI / 4)) facing=1;
        distance=fast_vec_dist(g_hero.motion.pos,object->position);
        range=g_enemy_range;
        state->distance=distance;
        state->sees_hero=0;
        if (distance<range)
            state->sees_hero=IsPathClear(object,object->position,g_hero.motion.pos);
        qcopy(state->goal, object->position);
        mothership_project_point_onto_surface(state->goal,0.0f);
    }
    if (object->behavior==DAMOSEL_WALKER_WAS_HIT) {
        flags=moby_dispatch_action_by_kind(object,(SDataCallDispatchContext *)&state->reaction.fade.timer);
        if (state->sound!=-1) {
            snd_stop_voice(state->sound); state->sound=-1;
        }
        if (object->next_seq==8 && FastVecLength(state->reaction.velocity)>0.0f) {
            if (state->height<g_mothership_surface_radius) mothership_project_point_onto_surface(object->position,0.0f);
            *(VecQuad *)local=0; local[2]=state->reaction.height;
            vec_copy(point, local);
            matrix_mul_vec3(point,point,object->rot_rows);
            FastVecAdd(point,point,object->position);
            vec_scale_to_length(difference,state->reaction.velocity,4.0f);
            FastVecAdd(point,point,difference);
            coll_sweep_from_object(object, point, 5.0f, 0x90000, 100.0f, 0.0f, 0, 1, 0);
        }
        if ((state->reaction.flags&1) && state->was_hit==0) {
            snd_play_from_class_bank(5,0,object,0x7E5);
            SpawnExplosion(state->target_moby->position, 2.5f, 1, 35, 20, 20, 20, 45, 1, 1, 0, 0, 0, 20.0f);
            state->was_hit=1;
            if ((void *)state->info.attacker==g_hero.moby) {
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
            moby_play_anim_and_link(object,8,0,4,2,1.0f);
            state->info.hit_timer=25; state->timer_2A6=0;
            SpawnExplosion(state->target_moby->position, 1.0f, 0, 10, 15, 15, 15, 15, 0, 0, 0, 0, 0, 20.0f);
        } else if ((flags & 2UL) == 2UL) moby_set_state(object,DAMOSEL_WALKER_STANDS,DAMOSEL_WALKER_IS_CALM);
    }
    switch (object->state) {
    case DAMOSEL_WALKER_STANDS:
        if (moby_enters_behavior(object)) {
            moby_play_anim_and_link(object,3,0,4,3,1.0f);
            if (state->sound!=-1) { snd_stop_voice(state->sound); state->sound=-1; }
        }
        if (object->state_time>8) moby_set_state(object,DAMOSEL_WALKER_WALKS,DAMOSEL_WALKER_FOLLOWS_HERO);
        else if (object->state_time>=11) {
            mask=0;
            if (object->next_seq!=3) mask|=1;
            if (state->target_moby->next_seq!=3) mask|=2;
            if (mask) moby_play_anim_and_link(object,3,0,20,mask,1.0f);
            moby_update_collision_controller(object);
        }
        break;
    case DAMOSEL_WALKER_STARTS:
        if (moby_enters_behavior(object)) enemy_reset_calm(object);
        else if (object->state_time>=6) moby_set_state(object,DAMOSEL_WALKER_FALLS,DAMOSEL_WALKER_IS_CALM);
        break;
    case DAMOSEL_WALKER_APPEARS:
        object->collision=0;
        if (moby_enters_behavior(object)) {
            enemy_reset_calm(object);
            moby_play_anim_and_link(object,9,0,0,1,1.0f);
            moby_play_anim_and_link(object,1,0,0,2,1.0f);
            enemy_snap_to_ground(object,1);
            state->beam_charges=1; state->beam_level=(float)g_beam_level_limit;
        }
        gfx_add_draw_callback_first(gfx_draw_pulsing_beam,object);
        break;
    case DAMOSEL_WALKER_IS_MOVED_NEAR_HERO:
        enemy_relocate_near_hero(object); break;
    case DAMOSEL_WALKER_FALLS:
        if (moby_enters_behavior(object) && object->next_seq!=1)
            moby_play_anim_and_link(object,1,0,4,3,1.0f);
        moby_update_collision_controller(object);
        if (state->move.ground_frames) {
            moby_set_state(object,DAMOSEL_WALKER_STANDS,DAMOSEL_WALKER_IS_CALM);
            moby_play_anim_and_link(object,3,0,10,3,1.0f);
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
            moby_play_anim_and_link(object,2,0,6,3,1.0f);
        else if ((object->anim_flags&2) || moby_get_anim_value(object)>12.0f) {
            moby_set_state(object,DAMOSEL_WALKER_STANDS,DAMOSEL_WALKER_IS_CALM);
            moby_play_anim_and_link(object,3,0,20,3,1.0f);
        }
        moby_update_collision_controller(object);
        break;
    case DAMOSEL_WALKER_WALKS:
        if (moby_enters_behavior(object)) {
            state->unk_250=200;
            state->attack_delay=g_enemy_timer_float_base+math_random_float_range(0.0f,g_enemy_timer_float_base*0.5f);
            state->target=(char *)g_hero.motion.pos;
        }
        if (!object->in_view) state->attack_delay=g_enemy_timer_float_idle;
        else if (state->attack_delay==g_enemy_timer_float_idle)
            state->attack_delay=g_enemy_timer_float_base+math_random_float_range(0.0f,g_enemy_timer_float_base*0.5f);
        if (state->unk_250==0) moby_set_state(object,DAMOSEL_WALKER_STANDS,DAMOSEL_WALKER_IS_CALM);
        else if (state->sees_hero && facing && state->distance<g_enemy_facing_limit)
            moby_set_state(object,DAMOSEL_WALKER_SHOOTS,DAMOSEL_WALKER_FIGHTS);
        else UpdatePathFollowing(object);
        break;
    case DAMOSEL_WALKER_SHOOTS:
        if (moby_enters_state(object)) state->attack_delay=g_enemy_timer_float_base+math_random_float_range(0.0f,g_enemy_timer_float_base*0.5f);
        if (state->target_moby->next_seq!=4) {
            moby_play_anim_and_link(object,4,0,10,2,1.0f);
            state->target_moby->anim_speed=g_mothership_state_param_b;
        }
        if (!state->sees_hero || state->distance>g_enemy_attack_time_limit) {
            moby_set_state(object,DAMOSEL_WALKER_STANDS,DAMOSEL_WALKER_IS_CALM); state->unk_250=0;
        } else if (state->distance>g_enemy_chase_time_limit ||
                   ((unsigned int)(object->next_seq-5)<2 && state->distance>g_enemy_chase_time_limit-2.0f)) {
            state->target=(char *)g_hero.motion.pos; UpdatePathFollowing(object);
        } else {
            moby_play_anim_and_link(object,3,0,10,1,1.0f); moby_update_collision_controller(object);
        }
        if (moby_anim_passes(state->target_moby,28.0f)) hero_launch_hit_effect(object,g_mothership_effect_radius+g_mothership_effect_radius,g_hero.motion.body_center,0);
        else if (moby_anim_passes(state->target_moby,14.0f)) hero_launch_hit_effect(object,g_mothership_effect_radius+g_mothership_effect_radius,g_hero.motion.body_center,1);
        break;
    case DAMOSEL_WALKER_AIMS_BEAM:
        if (moby_enters_state(object)) {
            moby_play_anim_and_link(object,6,0,12,1,g_enemy_state_anim_blend);
            moby_play_anim_and_link(object,8,0,12,2,4.0f);
            moby_stop_effects(object);
            state->beam=ribbon_trail_create(state->start_pos,object,state->target_pos,50,70,0.7f,0.85f,0.5f,1.2f,30,5,0x7F7F7F,0x7F7F7F,0,-1,0);
            state->beam_glow=ribbon_trail_create(state->start_pos,object,state->target_pos,50,70,1.9f,2.05f,0.5f,1.2f,10,2,0x3F00000,0x3F0000,0,-1,0);
            state->attack_delay=g_enemy_timer_float_alt;
            state->sound=snd_play_from_class_bank(4,4,object,0x7E5);
        }
        if (!state->sees_hero || state->distance>g_enemy_attack_time_limit) {
            moby_set_state(object,DAMOSEL_WALKER_STANDS,DAMOSEL_WALKER_IS_CALM); state->unk_250=0; break;
        }
        moby_transform_joint_to_world(state->target_moby,1,state->start_pos);
        moby_transform_joint_to_world(state->target_moby,0,state->target_pos);
        if ((int)object->state_time>g_enemy_high_health_threshold) {
            state->target=(char *)g_hero.motion.pos;
            if (state->distance<g_enemy_min_state_time) moby_set_state(object,DAMOSEL_WALKER_FIRES_BEAM,DAMOSEL_WALKER_FIGHTS);
            UpdatePathFollowing(object);
        }
        break;
    case DAMOSEL_WALKER_FIRES_BEAM:
        if (!state->sees_hero || state->distance>g_enemy_retreat_time_limit) { moby_set_state(object,DAMOSEL_WALKER_STANDS,DAMOSEL_WALKER_IS_CALM); break; }
        moby_transform_joint_to_world(state->target_moby,1,state->start_pos);
        moby_transform_joint_to_world(state->target_moby,0,state->target_pos);
        if (moby_enters_state(object)) {
            moby_stop_effects(object);
            state->beam=ribbon_trail_create(state->start_pos,object,g_boss_hit_point,95,80,4.0f,4.25f,0.7f,1.3f,35,5,0x5F0000,0x5F2020,0,-1,0);
            state->beam_glow=ribbon_trail_create(state->target_pos,object,g_boss_hit_point,95,80,4.0f,4.25f,0.7f,1.3f,35,5,0x5F0000,0x5F2020,0,-1,0);
            break;
        }
        if ((int)object->state_time<=g_enemy_low_health_threshold) break;
        FastVecAdd(difference,state->start_pos,state->target_pos);
        FastVecScale(difference,difference,0.5f);
        if (fast_vec_dist(difference,g_boss_hit_point)<g_enemy_arrive_distance) {
            vec_scale_to_length(point,state->target_moby->rot_rows[2],0.25f);
            FastVecAdd(point,point,state->target_moby->rot_rows[0]);
            FastVecScale(point,point,15.0f); point[3]=HIT_PUSH_MARK;
            moby_queue_hit(g_hero.moby,object,0x10007,object->position,point,g_mothership_impact_param);
            actuator_play_pattern(43);
            SpawnExplosion(g_boss_hit_point, 1.2f, 1, 10, 10, 10, 10, 45, 0, 0, 1, 0, 0, 20.0f);
            state->can_flee=1;
        }
        moby_set_state(object,DAMOSEL_WALKER_ENDS_BEAM,DAMOSEL_WALKER_FIGHTS);
        break;
    case DAMOSEL_WALKER_ENDS_BEAM:
        if (moby_enters_state(object)) {
            if (state->sound!=-1) { snd_stop_voice(state->sound); state->sound=-1; }
        } else if ((int)object->state_time>g_enemy_flee_health_threshold) { moby_clear_selected(object); moby_set_state(object,DAMOSEL_WALKER_STANDS,DAMOSEL_WALKER_IS_CALM); } else {
            if ((int)object->state_time>=g_enemy_flee_health_threshold-5 && state->can_flee) {
                snd_start_in_slot(29,0,0); state->can_flee=0; actuator_play_pattern(43);
            }
        }
        break;
    case DAMOSEL_WALKER_IS_HIT:
    case DAMOSEL_WALKER_IS_OFF:
        break;
    }
    moby_tick_timers(object);
    if (object->state!=DAMOSEL_WALKER_IS_OFF) { child_update_orientation(object); tether_update_glow(object); }
}
