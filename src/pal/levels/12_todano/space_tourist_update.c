/* func_PAL_L12_003E3BD0, the PAL copy of func_L12_003DF9A0: the same C, where frame counts and
 * timers shrink by 5/6 (the random ones at run time) and speeds grow by 6/5. */
#include "common.h"
#include "structs/moby.h"
#include "pvars/space_tourist.h"
#include "enums/item_id.h"
typedef struct PathWaypoint { u8 transform[0x30]; f32 position[4]; u8 tail[0x40]; } PathWaypoint;
typedef struct PathTarget { u8 prefix[0x10]; f32 position[4]; u8 mid[0x14]; u16 flags; u8 tail[0xCA]; } PathTarget;
typedef struct WaypointPath { s32 points[10]; } WaypointPath;
extern void todano_creature_update_pal(void *);
extern void joint_pair_advance_counter_pal(void *);
extern s32 moby_dispatch_action_by_kind(void *,void *);
extern int subtitle_request_voice_line_pal(s32,s32);
extern void moby_set_state(void *,s32,s32);
extern void anim_start_blended_pal(void *,s32,s32,s32);
extern void part_spawn_explosion_with_sparks_pal(void *,void *,s32,f32,f32);
extern void SetDeathBits_pal(void *,s32,s32);
extern void FastVecSub(void *,void *,void *);
extern f32 FastVecLength(void *);
extern void matrix_mul_vec3(void *,void *,void *);
extern void FastVecAdd(void *,void *,void *);
extern int ComputeRegionRouteHeading(void *,void *,void *,void *,s32,f32,f32,void *,void *);
extern u8 *squirrel_alert_for_object_pal(s32,void *);
extern s32 fast_dec_word_timer(void *);
extern f32 FastAddRotations(f32,f32);
extern f32 math_random_signed_float_range(f32,f32);
extern s32 moby_move_to_target_temp_limits_pal(void *,void *,s32,f32,f32,f32);
extern s32 math_random_int_range(s32,s32);
extern s32 IsPointInCuboid(void *,s32);
extern int snd_play_from_global_bank(int,int,void *);
extern void value_set_entry_by_index_pal(s32,s32);
extern int gate_compute_sight_points(void *,void *,void *);
extern f32 math_random_float_range(f32,f32);
extern s32 math_random_int_below(s32);
extern f32 math_random_angle(void);
extern f32 FastCos(f32);
extern f32 FastSin(f32);
extern f32 fast_arc_tan(f32,f32);
extern f32 vec_length_xy(void *);
extern int moby_step_at_own_position_factor_pal(void *,f32);
extern void vec_scale_to_length(void *,void *,f32);
extern s32 g_tourist_hit_count __attribute__((sda));
extern s32 g_tourist_wait_counter __attribute__((sda));
extern PathWaypoint *g_path_waypoint_table MACRO_ADDR;
extern s32 g_moby_list_start MACRO_ADDR;
/* Per-entry flag table; other code indexes it too. An element access keeps the
 * store two words long, so it stays out of the call's delay slot, as in retail. */
extern u8 g_item_enabled_flags[] MACRO_ADDR;
extern s32 g_tourist_active_flag;
#define ANIM(o,n,t) { if ((o)[0x43]!=(n)) func_PAL_002A7E68(o,n,0,t); }
/* Waypoint-following state machine for a level 12 object: walks a path of 0x80-byte
 * waypoints, looks at targets, and counts hits in D_L12_001B09F0 (50/100/150/200). */
void space_l12_tourist_update_pal(Moby *moby) {
    SpaceTouristVars *vars=moby->pvars;
    f32 vec[4] __attribute__((aligned(16)));
    f32 angle,angle2,speed,yaw,pitch;
    PathTarget *target;
    s32 hit;
    todano_creature_update_pal(moby);
    if (moby->behavior != 1) {
        if (moby->behavior==3) {
            hit=moby_dispatch_action_by_kind(moby,&vars->reaction.fade.timer);
            if (hit&1) {
                g_tourist_hit_count++;
                if (g_tourist_hit_count==50) subtitle_request_voice_line_pal(0xA2D,0x84);
                else if (g_tourist_hit_count==100) subtitle_request_voice_line_pal(0xA2E,0x85);
                else if (g_tourist_hit_count==150) subtitle_request_voice_line_pal(0xA2F,0x86);
                else if (g_tourist_hit_count==200) subtitle_request_voice_line_pal(0xA30,0x87);
                moby_set_state(moby,1,0);
                ANIM(((u8 *)moby),4,17);
                g_tourist_wait_counter++;
                part_spawn_explosion_with_sparks_pal(moby,moby->position,-1,1.0f,0.0f);
                SetDeathBits_pal(moby,0,3);
                (*(s16 *)&vars->reaction.flags)=0;
                (vars->info.health)=(vars->info.max_health);
                { ((s32)moby->collision)=0; (moby->flags)=((moby->flags)|0x41)&0xEFFF; };
            } else if (hit&2) moby_set_state(moby,4,1);
        }
    }
    switch(moby->state) {
    case 2:
        g_tourist_wait_counter=0;
        (vars->is_scared)=0;
        FastVecSub(vec,vars->goal,moby->position);
        speed=0.120000005f;
        if (FastVecLength(vec)>speed) { vec_scale_to_length(vec,vec,speed); goto add; }
        moby_set_state(moby,3,-1);
        ANIM(((u8 *)moby),4,17);
        goto add;
    case 3: {
        WaypointPath *path=(WaypointPath *)((u8 *)vars+0x518);
        matrix_mul_vec3(vec,vars->seat_offset,&g_path_waypoint_table[path->points[(vars->path_point)]]);
        FastVecAdd(vec,vec,g_path_waypoint_table[path->points[(vars->path_point)]].position);
        ComputeRegionRouteHeading(moby->position,vec,&angle,vars->route_nodes,(vars->route_end),0.0f,(vars->target_node),&vars->route_node,&vars->route_next);
        if ((vars->current_point) && (vars->current_point)==(vars->path_point)-1) {
            speed=0.060000002f;
            if (!(vars->is_scared)) {
                (vars->is_scared)=squirrel_alert_for_object_pal((vars->group_id),moby);
                if ((vars->is_scared)) { moby_set_state(moby,7,2); ANIM(((u8 *)moby),5,8); }
            }
        } else speed=(vars->speed);
        if (!fast_dec_word_timer(&vars->sidestep_frames)) angle=FastAddRotations(angle,(vars->sidestep_angle));
        if (!(vars->sidestep_frames) && (vars->move.blocked_frames)>50) {
            (vars->sidestep_frames)=50;
            (vars->sidestep_angle)=math_random_signed_float_range(90.0f,135.0f)*0.01745329424738884f;
        }
        if (moby_move_to_target_temp_limits_pal(moby,vec,1,angle,speed,-1.0f)&0x80) {
            moby_set_state(moby,4,-1);
            ANIM(((u8 *)moby),1,17);
            if ((vars->current_point) && (vars->current_point)==(vars->path_point)) (vars->stay_frames)=((s32)(math_random_int_range(80,180)) * 5 + 2) / 6;
            else (vars->stay_frames)=((s32)(math_random_int_range(10,160)) * 5 + 2) / 6;
        }
        if ((moby->position[2])<50.0f) moby_set_state(moby,1,0);
        if ((vars->move.blocked_frames)>167) {
            moby_set_state(moby,1,0);
            ANIM(((u8 *)moby),4,17);
            part_spawn_explosion_with_sparks_pal(moby,moby->position,-1,1.0f,0.0f);
            SetDeathBits_pal(moby,0,3);
            (vars->info.health)=(vars->info.max_health);
            { ((s32)moby->collision)=0; (moby->flags)=((moby->flags)|0x41)&0xEFFF; };
        } else if ((vars->target_node)>=0.5f && (vars->move.target_distance)<4.0f) (vars->target_node)=0.4f;
        if ((vars->path_point)!=(vars->last_point) && (vars->stay_frames)>17) (vars->stay_frames)=17;
        break;
    }
    case 5:
        ComputeRegionRouteHeading(moby->position,vars->goal,&angle2,vars->route_nodes,(vars->route_end),0.0f,(vars->target_node),&vars->route_node,&vars->route_next);
        if (!fast_dec_word_timer(&vars->sidestep_frames)) angle2=FastAddRotations(angle2,(vars->sidestep_angle));
        moby_move_to_target_temp_limits_pal(moby,vars->goal,1,angle2,(vars->speed),-1.0f);
        if ((moby->position[2])<50.0f) moby_set_state(moby,1,0);
        if (!(vars->sidestep_frames) && (vars->move.blocked_frames)>50) {
            (vars->sidestep_frames)=50;
            (vars->sidestep_angle)=math_random_signed_float_range(90.0f,135.0f)*0.01745329424738884f;
        }
        if (IsPointInCuboid(moby->position,(vars->cuboid_index))) { moby_set_state(moby,6,-1); ANIM(((u8 *)moby),3,17); }
        break;
    case 4: {
        if ((vars->path_point)!=(vars->last_point) && fast_dec_word_timer(&vars->stay_frames)) {
            if ((vars->last_point)>=6) {
                if (!g_tourist_wait_counter && !g_item_enabled_flags[ITEM_WRENCH]) {
                    g_item_enabled_flags[ITEM_WRENCH]=1;
                    snd_play_from_global_bank(1,0,0);
                    value_set_entry_by_index_pal(0x1233,-1);
                    g_tourist_active_flag=1;
                }
                gate_compute_sight_points((PathTarget *)(g_moby_list_start+((vars->route_target)<<8)),vars->goal,vars->route_position);
                moby_set_state(moby,5,-1);
                ANIM(((u8 *)moby),4,17);
            } else {
                (vars->path_point)=(vars->last_point);
                moby_set_state(moby,3,-1);
                ANIM(((u8 *)moby),4,17);
                (vars->target_node)=math_random_float_range(0.5f,0.7f);
            }
            break;
        }
        if ((moby->state_time)<2 || fast_dec_word_timer(&vars->idle_frames)) {
            if ((u32)((vars->path_point)-1)<4 && ((moby->state_time)<2 || math_random_int_below(2))) {
                qcopy(&vars->look_x,g_path_waypoint_table[(*(s32 *)((u8 *)((u8 *)vars+((u32)((vars->path_point)-1)<<2))+0x530))].position);
            } else {
                target=(PathTarget *)(((vars->goal_index)<<8)+g_moby_list_start);
                if ((target->flags^1)&1) { qcopy(&vars->look_x,target->position); (vars->look_z)+=0.5f; }
                else {
                    f32 random_yaw=math_random_angle();
                    (vars->look_x)=FastCos(random_yaw);
                    (vars->look_y)=FastSin(random_yaw);
                    (*(s32 *)&vars->look_z)=0;
                    (vars->look_z)+=math_random_float_range((vars->look_z),0.5f);
                    FastVecAdd(&vars->look_x,&vars->look_x,moby->position);
                }
            }
            (vars->idle_frames)=((s32)(math_random_int_range(60,120)) * 5 + 2) / 6;
        }
        FastVecSub(vec,&vars->look_x,moby->position);
        yaw=fast_arc_tan(vec[0],vec[1]);
        pitch=-fast_arc_tan(vec_length_xy(vec),vec[2]);
        moby_step_at_own_position_factor_pal(moby,yaw);
        (vars->joint0_turn.goal[1])=(vars->joint1_turn.goal[1])=pitch*0.5f;
        break;
    }
    case 8:
        if ((moby->state_time)>=5) {
            { ((s32)moby->collision)=0; (moby->flags)=((moby->flags)|0x41)&0xEFFF; };
            part_spawn_explosion_with_sparks_pal(moby,moby->position,-1,1.0f,0.0f);
            moby_set_state(moby,1,0);
        }
    case 6:
        FastVecSub(vec,vars->route_position,moby->position);
        speed=0.120000005f;
        if (FastVecLength(vec)>speed) {
            vec_scale_to_length(vec,vec,speed);
        } else {
            moby_set_state(moby,1,0);
            ANIM(((u8 *)moby),4,17);
            (moby->parts_left)=1<<math_random_int_below(6);
            { ((s32)moby->collision)=0; (moby->flags)=((moby->flags)|0x41)&0xEFFF; };
        }
add:
        FastVecAdd(moby->position,moby->position,vec);
        break;
    case 7:
        if (moby->anim_flags&2) { moby_set_state(moby,3,1); ANIM(((u8 *)moby),7,8); }
        break;
    case 1:
        { ((s32)moby->collision)=0; (moby->flags)=((moby->flags)|0x41)&0xEFFF; };
        break;
    }
    joint_pair_advance_counter_pal(moby);
}
