#include "common.h"
#include "globals/request_queue.h"
#include "units.h"
#include "enums/game_mode.h"
#include "game/gameplay.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/moby.h"
#include "game/camera.h"
#include "game/hero.h"
#include "game/audio.h"
#include "game/animation.h"

#include "pvars/siberius_boss.h"
#include "structs/moby.h"
#include "structs/hero.h"
extern u8 g_boss_started_flag NOT_SDA;
extern RequestQueue g_request_queue_l07 NOT_SDA;
typedef struct { u8 pad[0x30]; f32 pos[4]; u8 rest[0x40]; } PathRec;
extern PathRec *g_cuboids_l07[] __attribute__((sda));
extern Moby *g_moby_pool_start_l07[] __attribute__((sda));
extern f32 g_boss_l07_turn_rate_2;
extern s32 g_boss_active_flag;
extern s32 g_boss_frame_offset;
extern s32 g_current_game_mode_l07;
extern void UpdatePhasedDamageState(u8 *);
extern void boss_setup_screen_effect(u8 *);
extern void boss_start_move_tier(u8 *,s32,s32);
extern void boss_move_toward_target(u8 *,f32);
extern void boss_select_idle_anim(u8 *);
extern s32 enemy_choose_action(u8 *);
extern void moby_start_timer_state(u8 *,s32,s32);
extern void moby_store_attached_pos(u8 *,void *);
extern void boss_select_attack_anim(u8 *);
extern s32 math_is_value_within_step_us2(u8 *,f32);
extern void boss_fire_beam_attack(u8 *);
extern void joint_query_pose_effect(u8 *);
extern void group_spawn_member_effect(u8 *);
extern void group_launch_members(u8 *);
extern void boss_reset_with_children(u8 *);
extern void SetDeathBits_us2(u8 *,s32,s32);
extern s32 coll_sweep_from_object(u8 *,void *,s32,f32,f32,f32,s32,s32,s32);
extern void path_reset_follower_to_point(u8 *);
extern void siberius_gun_update_aim(u8 *);

/* Updates the boss. It runs the boss's states: waiting, intro, walking, several attacks, taking hits and the final death (USA v2.00). */
void boss_update_us2(Moby *boss)
{
    f32 pos[4];
    f32 rot[4];
    SiberiusBossVars *state = boss->pvars;
    UpdatePhasedDamageState(boss);
    switch (boss->behavior) {
    case 0:
    case 1:
        if (boss->state != 3 && boss->state != 11) boss_setup_screen_effect(boss);
        if (boss->behavior == 0) g_boss_l07_turn_rate_2 = DEG(40);
        break;
    case 2:
        if (state->camera) {
            cam_end_override(state->camera);
            state->camera=0;
        }
        break;
    }
    switch (boss->state) {
    case 1:
        if (IsPointInCuboid(g_hero.motion.pos,state->cuboid_index)) {
            g_boss_active_flag=1;
            if (!g_boss_started_flag) {
                if (req_push_queue(&g_request_queue_l07,0x4f)) {
                    req_launch_queued(&g_request_queue_l07);
                    moby_set_state(boss,2,-1);
                    goto start_path;
                }
            }
            boss_start_move_tier(boss,0,2);
            qcopy_nc(state->move_goal,g_cuboids_l07[0][state->mount_index].pos);
            state->move_goal[2]+=1.5f;
start_path:
            script_queue_keyed_request(state->request_key,-1);
        }
        break;
    case 2:
        if (!game_is_either_mode_two()) {
            g_boss_started_flag=1;
            vec_scale_to_length(pos,(u8 *)&g_cuboids_l07[0][state->mount_index]+0x10,8.0f);
            FastVecAdd(pos,pos,g_cuboids_l07[0][state->mount_index].pos);
            qzero_nc(rot);
            rot[2]=fast_arc_tan(g_cuboids_l07[0][state->mount_index].pos[0]-pos[0],g_cuboids_l07[0][state->mount_index].pos[1]-pos[1]);
            hero_reset_position_and_direction(pos,rot,0,1);
            boss_start_move_tier(boss,0,2);
            qcopy_nc(state->move_goal,g_cuboids_l07[0][state->mount_index].pos);
            state->move_goal[2]+=1.5f;
        }
        break;
    case 3:
        boss_move_toward_target(boss,-1.0f);
        if (boss->state_time>=121) moby_set_state(boss,4,-1);
        break;
    case 4:
        if (flag_set_first_pending(boss)) {
            boss_select_idle_anim(boss);
            state->hit_delay=60;
        }
        boss_move_toward_target(boss,-1.0f);
        if (!state->hit_delay) {
            state->next_action=enemy_choose_action(boss);
            moby_set_state(boss,5,-1);
        }
        break;
    case 5:
        if (flag_set_first_pending(boss)) boss_select_idle_anim(boss);
        boss_move_toward_target(boss,-1.0f);
        if (boss->state_time==state->handler_a-state->length)
            moby_start_timer_state((u8 *)state->child,state->length,state->length+10);
        else if (boss->state_time==state->handler_a-g_boss_frame_offset)
            moby_store_attached_pos(boss,state->aim.position);
        else if (state->handler_a<boss->state_time)
            moby_set_state(boss,state->next_action,-1);
        if (state->next_action==7) {
            s32 n = FloatToInt(45.3f);
            if (boss->state_time==state->handler_a-n) PlayMobySound(8,0,boss);
        }
        break;
    case 6: case 7: case 8: case 9:
        if (flag_set_first_pending(boss)) boss_select_attack_anim(boss);
        boss_move_toward_target(boss,-1.0f);
        if (boss->seq==boss->next_seq) {
            if (math_is_value_within_step_us2(boss,1.0f)) {
                switch (boss->state) {
                case 7: boss_fire_beam_attack(boss); break;
                case 6: joint_query_pose_effect(boss); break;
                case 9: group_spawn_member_effect(boss); break;
                case 8: group_launch_members(boss); break;
                }
            } else if (boss->anim_flags&2) {
                if (fast_dec_word_timer(&state->wait_frames)) moby_set_state(boss,4,-1);
                else moby_set_state(boss,5,-1);
            }
        }
        break;
    case 10:
        if (flag_set_first_pending(boss)) {
            if (boss->next_seq!=7) anim_start_blended(boss,7,0,20);
        }
        boss_move_toward_target(boss,-1.0f);
        if (boss->anim_flags&2) moby_set_state(boss,11,-1);
        break;
    case 11:
        if (flag_set_first_pending(boss)) {
            if (boss->next_seq!=4) anim_start_blended(boss,4,0,20);
            state->move_speed=PER_SEC(65);
        }
        boss_move_toward_target(boss,state->move_speed);
        ApproachValue((f32 *)&state->move_speed,0.0f,PER_SEC_SQ(20));
        ApproachValue((f32 *)&state->move_goal[2],18.0f,PER_SEC(2));
        if (!boss->in_view) {
            moby_set_state(boss,1,2);
            boss_reset_with_children(boss);
        }
        break;
    case 12:
        if (flag_set_first_pending(boss)) {
            if (boss->next_seq!=7) anim_start_blended(boss,7,0,20);
            state->move_goal[2]+=1.0f;
            state->turn_side=600;
            if (state->info.health==0.0f && !boss->unk_7F) SetDeathBits_us2(boss,10,3);
        }
        boss_move_toward_target(boss,-1.0f);
        if (state->info.health<=0.0f) {
            g_hero.reach_distance=40.0f;
            coll_sweep_from_object(boss,g_cuboids_l07[0][state->mount_index].pos,0x10000,50.0f,100.0f,0.0f,0,1,0);
        }
        if (boss->anim_flags&2) {
            if (state->info.health<=0.0f) moby_set_state(boss,13,2);
            else {
                switch(state->tier) {
                case 3: break;
                case 4: path_reset_follower_to_point(&g_moby_pool_start_l07[0][state->linked_moby]); break;
                case 5: path_reset_follower_to_point(&g_moby_pool_start_l07[0][state->linked_moby_2]); break;
                }
                moby_set_state(boss,4,-1);
                state->turn_side=0;
            }
        }
        break;
    case 13:
        if (req_push_queue(&g_request_queue_l07,0x50)) {
            req_push_queue(&g_request_queue_l07,0x51);
            req_push_queue(&g_request_queue_l07,8);
            req_push_queue(&g_request_queue_l07,0x52);
            req_launch_queued(&g_request_queue_l07);
            moby_set_state(boss,14,-1);
        }
        break;
    case 14:
        if (((boss->flags^1)&1) && g_current_game_mode_l07==GAME_MODE_CUTSCENE) boss_reset_with_children(boss);
        coll_sweep_from_object(boss,g_cuboids_l07[0][state->mount_index].pos,0x10000,50.0f,100.0f,0.0f,0,1,0);
        if (!game_is_either_mode_two() && g_current_game_mode_l07!=GAME_MODE_CUTSCENE && g_current_game_mode_l07!=GAME_MODE_MOVIE && g_hero.state.control_mode!=HERO_MODE_DYING) {
            moby_mark_flag_and_append_to_list(8);
            data_set_small_value_and_refresh(8,1);
        }
        break;
    }
    siberius_gun_update_aim(boss);
}
