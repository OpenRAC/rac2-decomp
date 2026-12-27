#include "enums/text_id_pal.h"
#include "names.h"
/* space_tourist_update_l12_pal, the PAL copy of space_tourist_update_l12: the same C, where frame counts and
 * timers shrink by 5/6 (the random ones at run time) and speeds grow by 6/5. */
#include "common.h"
#include "units.h"
#include "pal_frames.h"
#include "structs/moby.h"
#include "pvars/space_tourist.h"
#include "vector_math.h"
#include "game/audio.h"
#include "game/moby.h"
#include "structs/cuboid.h"
#include "enums/skill_point.h"

typedef struct WaypointPath { s32 points[10]; } WaypointPath;
extern void todano_creature_update_pal(void *);
extern void joint_pair_advance_counter_pal(void *);
extern int subtitle_request_voice_line_pal(s32,s32);
extern void anim_start_blended_pal(void *,s32,s32,s32);
extern void part_spawn_explosion_with_sparks_pal(void *,void *,s32,f32,f32);
extern void SetDeathBits_pal(void *,s32,s32);
extern int ComputeRegionRouteHeading(void *,void *,void *,void *,s32,f32,f32,void *,void *);
extern u8 *squirrel_alert_for_object_pal(s32,void *);
extern s32 fast_dec_word_timer(void *);
extern s32 moby_move_to_target_temp_limits_pal(void *,void *,s32,f32,f32,f32);
extern s32 IsPointInCuboid(void *,s32);
extern void msg_box_show_short_text_id_pal(s32,s32);
extern int gate_compute_sight_points(void *,void *,void *);
extern int moby_step_at_own_position_factor_pal(void *,f32);
extern s32 g_tourist_hit_count __attribute__((sda));
extern s32 g_tourist_wait_counter __attribute__((sda));
extern Cuboid *g_cuboids_l12 MACRO_ADDR;
extern s32 g_moby_pool_start_l12 MACRO_ADDR;
/* Per-entry flag table; other code indexes it too. An element access keeps the
 * store two words long, so it stays out of the call's delay slot, as in retail. */
extern u8 g_skill_points[] MACRO_ADDR;
extern s32 g_scene_trigger_flag_l12;
#define ANIM(o,n,t) { if ((o)[0x43]!=(n)) anim_start_blended_pal(o,n,0,t); }
/* Waypoint-following state machine for a level 12 object: walks a path of 0x80-byte
 * waypoints, looks at targets, and counts hits in g_tourist_hit_count (50/100/150/200). */
void space_tourist_update_l12_pal(Moby *creature) {
    SpaceTouristVars *vars=creature->pvars;
    f32 step[4] __attribute__((aligned(16)));
    f32 angle,angle2,speed,yaw,pitch;
    Moby *target;
    s32 hit;
    todano_creature_update_pal(creature);
    if (creature->behavior != 1) {
        if (creature->behavior==3) {
            hit=moby_update_hit_reaction(creature,&vars->reaction.fade.timer);
            if (hit&1) {
                g_tourist_hit_count++;
                if (g_tourist_hit_count==50) subtitle_request_voice_line_pal(0xA2D,0x84);
                else if (g_tourist_hit_count==100) subtitle_request_voice_line_pal(0xA2E,0x85);
                else if (g_tourist_hit_count==150) subtitle_request_voice_line_pal(0xA2F,0x86);
                else if (g_tourist_hit_count==200) subtitle_request_voice_line_pal(0xA30,0x87);
                moby_set_state(creature,TOURIST_IS_GONE,0);
                ANIM(((u8 *)creature),4,17);
                g_tourist_wait_counter++;
                part_spawn_explosion_with_sparks_pal(creature,creature->position,-1,1.0f,0.0f);
                SetDeathBits_pal(creature,0,3);
                vars->reaction.flags=0;
                vars->info.health=vars->info.max_health;
                { ((s32)creature->collision)=0; creature->flags=(creature->flags|0x41)&0xEFFF; };
            } else if (hit&2) moby_set_state(creature,TOURIST_LOOKS_AT_SIGHT,1);
        }
    }
    switch(creature->state) {
    case TOURIST_COMES_IN:
        g_tourist_wait_counter=0;
        vars->is_scared=0;
        FastVecSub(step,vars->goal,creature->position);
        speed=0.120000005f;
        if (FastVecLength(step)>speed) { vec_scale_to_length(step,step,speed); goto add; }
        moby_set_state(creature,TOURIST_WALKS_ALONG_ROUTE,-1);
        ANIM(((u8 *)creature),4,17);
        goto add;
    case TOURIST_WALKS_ALONG_ROUTE: {
        WaypointPath *path=(WaypointPath *)(&vars->unk_518);
        matrix_mul_vec3(step,vars->seat_offset,&g_cuboids_l12[path->points[vars->path_point]]);
        FastVecAdd(step,step,g_cuboids_l12[path->points[vars->path_point]].position);
        ComputeRegionRouteHeading(creature->position,step,&angle,vars->route_nodes,vars->route_end,0.0f,vars->target_node,&vars->route_node,&vars->route_next);
        if (vars->current_point && vars->current_point==vars->path_point-1) {
            speed=0.060000002f;
            if (!vars->is_scared) {
                vars->is_scared=squirrel_alert_for_object_pal(vars->group_id,creature);
                if (vars->is_scared) { moby_set_state(creature,TOURIST_IS_SCARED,2); ANIM(((u8 *)creature),5,8); }
            }
        } else speed=vars->speed;
        if (!fast_dec_word_timer(&vars->sidestep_frames)) angle=FastAddRotations(angle,vars->sidestep_angle);
        if (!vars->sidestep_frames && vars->move.blocked_frames>50) {
            vars->sidestep_frames=50;
            vars->sidestep_angle=math_random_signed_float_range(90.0f,135.0f)*DEG(1);
        }
        if (moby_move_to_target_temp_limits_pal(creature,step,1,angle,speed,-1.0f)&0x80) {
            moby_set_state(creature,TOURIST_LOOKS_AT_SIGHT,-1);
            ANIM(((u8 *)creature),1,17);
            if (vars->current_point && vars->current_point==vars->path_point) vars->stay_frames=PAL_FRAMES(math_random_int_range(80,180));
            else vars->stay_frames=PAL_FRAMES(math_random_int_range(10,160));
        }
        if (creature->position[2]<50.0f) moby_set_state(creature,TOURIST_IS_GONE,0);
        if (vars->move.blocked_frames>167) {
            moby_set_state(creature,TOURIST_IS_GONE,0);
            ANIM(((u8 *)creature),4,17);
            part_spawn_explosion_with_sparks_pal(creature,creature->position,-1,1.0f,0.0f);
            SetDeathBits_pal(creature,0,3);
            vars->info.health=vars->info.max_health;
            { ((s32)creature->collision)=0; creature->flags=(creature->flags|0x41)&0xEFFF; };
        } else if (vars->target_node>=0.5f && vars->move.target_distance<4.0f) vars->target_node=0.4f;
        if (vars->path_point!=vars->last_point && vars->stay_frames>17) vars->stay_frames=17;
        break;
    }
    case TOURIST_RUNS_AWAY:
        ComputeRegionRouteHeading(creature->position,vars->goal,&angle2,vars->route_nodes,vars->route_end,0.0f,vars->target_node,&vars->route_node,&vars->route_next);
        if (!fast_dec_word_timer(&vars->sidestep_frames)) angle2=FastAddRotations(angle2,vars->sidestep_angle);
        moby_move_to_target_temp_limits_pal(creature,vars->goal,1,angle2,vars->speed,-1.0f);
        if (creature->position[2]<50.0f) moby_set_state(creature,TOURIST_IS_GONE,0);
        if (!vars->sidestep_frames && vars->move.blocked_frames>50) {
            vars->sidestep_frames=50;
            vars->sidestep_angle=math_random_signed_float_range(90.0f,135.0f)*DEG(1);
        }
        if (IsPointInCuboid(creature->position,vars->cuboid_index)) { moby_set_state(creature,TOURIST_LEAVES,-1); ANIM(((u8 *)creature),3,17); }
        break;
    case TOURIST_LOOKS_AT_SIGHT: {
        if (vars->path_point!=vars->last_point && fast_dec_word_timer(&vars->stay_frames)) {
            if (vars->last_point>=6) {
                if (!g_tourist_wait_counter && !g_skill_points[SKILL_POINT_YOURE_MY_HERO]) {
                    g_skill_points[SKILL_POINT_YOURE_MY_HERO]=1;
                    snd_play_from_global_bank(1,0,0);
                    msg_box_show_short_text_id_pal(TEXT_YOU_GOT_A_SKILL_POINT,-1);
                    g_scene_trigger_flag_l12=1;
                }
                gate_compute_sight_points((Moby *)(g_moby_pool_start_l12+(vars->route_target<<8)),vars->goal,vars->route_position);
                moby_set_state(creature,TOURIST_RUNS_AWAY,-1);
                ANIM(((u8 *)creature),4,17);
            } else {
                vars->path_point=vars->last_point;
                moby_set_state(creature,TOURIST_WALKS_ALONG_ROUTE,-1);
                ANIM(((u8 *)creature),4,17);
                vars->target_node=math_random_float_range(0.5f,0.7f);
            }
            break;
        }
        if (creature->state_time<2 || fast_dec_word_timer(&vars->idle_frames)) {
            if ((u32)((vars->path_point)-1)<4 && (creature->state_time<2 || math_random_int_below(2))) {
                qcopy(&vars->look_x,g_cuboids_l12[(*(s32 *)((u8 *)((u8 *)vars+((u32)((vars->path_point)-1)<<2))+0x530))].position);
            } else {
                target=(Moby *)((vars->goal_index<<8)+g_moby_pool_start_l12);
                if ((target->flags^1)&1) { qcopy(&vars->look_x,target->position); vars->look_z+=0.5f; }
                else {
                    f32 randomYaw=math_random_angle();
                    vars->look_x=FastCos(randomYaw);
                    vars->look_y=FastSin(randomYaw);
                    vars->look_z=0;
                    vars->look_z+=math_random_float_range(vars->look_z,0.5f);
                    FastVecAdd(&vars->look_x,&vars->look_x,creature->position);
                }
            }
            vars->idle_frames=PAL_FRAMES(math_random_int_range(60,120));
        }
        FastVecSub(step,&vars->look_x,creature->position);
        yaw=fast_arc_tan(step[0],step[1]);
        pitch=-fast_arc_tan(vec_length_xy(step),step[2]);
        moby_step_at_own_position_factor_pal(creature,yaw);
        vars->joint0_turn.goal[1]=vars->joint1_turn.goal[1]=pitch*0.5f;
        break;
    }
    case TOURIST_EXPLODES:
        if (creature->state_time>=5) {
            { ((s32)creature->collision)=0; creature->flags=(creature->flags|0x41)&0xEFFF; };
            part_spawn_explosion_with_sparks_pal(creature,creature->position,-1,1.0f,0.0f);
            moby_set_state(creature,TOURIST_IS_GONE,0);
        }
    case TOURIST_LEAVES:
        FastVecSub(step,vars->route_position,creature->position);
        speed=0.120000005f;
        if (FastVecLength(step)>speed) {
            vec_scale_to_length(step,step,speed);
        } else {
            moby_set_state(creature,TOURIST_IS_GONE,0);
            ANIM(((u8 *)creature),4,17);
            creature->parts_left=1<<math_random_int_below(6);
            { ((s32)creature->collision)=0; creature->flags=(creature->flags|0x41)&0xEFFF; };
        }
add:
        FastVecAdd(creature->position,creature->position,step);
        break;
    case TOURIST_IS_SCARED:
        if (creature->anim_flags&2) { moby_set_state(creature,TOURIST_WALKS_ALONG_ROUTE,1); ANIM(((u8 *)creature),7,8); }
        break;
    case TOURIST_IS_GONE:
        { ((s32)creature->collision)=0; creature->flags=(creature->flags|0x41)&0xEFFF; };
        break;
    }
    joint_pair_advance_counter_pal(creature);
}
