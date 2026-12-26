#include "names.h"
/* func_PAL_L07_003FB840, the PAL copy of func_L07_003F7048: the same C, where rename func_L07_003F7BF0 becomes func_PAL_L07_003FC408; rename func_L07_003F8780 becomes func_PAL_L07_003FCFE0; rename func_L00_002B9D60 becomes func_PAL_L00_002B9CD8; rename func_L07_003F80B8 becomes func_PAL_L07_003FC8D0; rename func_L07_003F9028 becomes func_PAL_L07_003FD928; rename func_L07_003F8908 becomes func_PAL_L07_003FD168; rename func_L07_003F9088 becomes func_PAL_L07_003FD988; rename func_002AEB60 becomes func_PAL_002AF6C0; rename func_L07_003F8CD0 becomes func_PAL_L07_003FD5D0; rename func_002A7470 becomes func_PAL_002A7E68; rename func_002A6C58 becomes func_PAL_002A7650; rename func_L07_003F8D90 becomes func_PAL_L07_003FD690; .... */
#include "common.h"
#include "pvars/siberius_boss.h"
#include "structs/moby.h"
#include "structs/hero.h"

extern u8 g_boss_started_flag NOT_SDA;
extern u8 g_boss_request_queue[] NOT_SDA;
typedef struct { u8 pad[0x30]; f32 pos[4]; u8 rest[0x40]; } PathRec;
extern PathRec *g_shooter_mount_table[] __attribute__((sda));
extern u8 *g_moby_l07_array[] __attribute__((sda));
extern f32 g_boss_l07_turn_rate_2;
extern s32 g_boss_active_flag;
extern s32 g_boss_frame_offset;
extern s32 g_game_l07_mode_state;
extern void UpdatePhasedDamageState_pal(u8 *);
extern void boss_setup_screen_effect_pal(u8 *);
extern void cam_end_override(u8 *);
extern s32 IsPointInCuboid(void *,s32);
extern s32 req_push_queue(void *,s32);
extern s32 req_launch_queued(void *);
extern void moby_set_state(u8 *,s32,s32);
extern void boss_start_move_tier(u8 *,s32,s32);
extern void script_queue_keyed_request(s32,s32);
extern s32 game_is_either_mode_two(void);
extern void vec_scale_to_length(void *,void *,f32);
extern void FastVecAdd(void *,void *,void *);
extern f32 fast_arc_tan(f32,f32);
extern void hero_reset_position_and_direction_pal(void *,void *,s32,s32);
extern void boss_move_toward_target_pal(u8 *,f32);
extern s32 flag_set_first_pending(u8 *);
extern void boss_select_idle_anim_pal(u8 *);
extern s32 enemy_choose_action_pal(u8 *);
extern void moby_start_timer_state(u8 *,s32,s32);
extern void moby_store_attached_pos(u8 *,void *);
extern s32 FloatToInt(f32);
extern int PlayMobySound(s32,s32,u8 *);
extern void boss_select_attack_anim_pal(u8 *);
extern s32 math_is_value_within_step_pal(u8 *,f32);
extern void boss_fire_beam_attack(u8 *);
extern void joint_query_pose_effect(u8 *);
extern void group_spawn_member_effect(u8 *);
extern void group_launch_members_pal(u8 *);
extern s32 fast_dec_word_timer(void *);
extern void anim_start_blended_pal(u8 *,s32,s32,s32);
extern f32 ApproachValue(f32 *,f32,f32);
extern void boss_reset_with_children(u8 *);
extern void SetDeathBits_pal(u8 *,s32,s32);
extern s32 coll_sweep_from_object(u8 *,void *,s32,f32,f32,f32,s32,s32,s32);
extern void path_reset_follower_to_point(u8 *);
extern void moby_mark_flag_and_append_to_list(s32);
extern void data_set_small_value_and_refresh(s32,s32);
extern void siberius_gun_update_aim_pal(u8 *);

/* Updates the boss. It runs the boss's states: waiting, intro, walking, several attacks, taking hits and the final death, and keeps its parts up to date every frame. */
void boss_update_pal(Moby *moby)
{
    f32 position[4];
    f32 rotation[4];
    SiberiusBossVars *vars = moby->pvars;
    UpdatePhasedDamageState_pal(moby);
    switch (moby->behavior) {
    case 0:
    case 1:
        if (moby->state != 3 && moby->state != 11) boss_setup_screen_effect_pal(moby);
        if (moby->behavior == 0) g_boss_l07_turn_rate_2 = 0.6981318f;
        break;
    case 2:
        if (vars->camera) {
            cam_end_override(vars->camera);
            vars->camera=0;
        }
        break;
    }
    switch (moby->state) {
    case 1:
        if (IsPointInCuboid(&g_hero.motion,vars->cuboid_index)) {
            g_boss_active_flag=1;
            if (!g_boss_started_flag) {
                if (req_push_queue(g_boss_request_queue,0x4f)) {
                    req_launch_queued(g_boss_request_queue);
                    moby_set_state(moby,2,-1);
                    goto start_path;
                }
            }
            boss_start_move_tier(moby,0,2);
            qcopy_nc(vars->move_goal,g_shooter_mount_table[0][vars->mount_index].pos);
            vars->move_goal[2]+=1.5f;
start_path:
            script_queue_keyed_request(vars->request_key,-1);
        }
        break;
    case 2:
        if (!game_is_either_mode_two()) {
            g_boss_started_flag=1;
            vec_scale_to_length(position,(u8 *)&g_shooter_mount_table[0][vars->mount_index]+0x10,8.0f);
            FastVecAdd(position,position,g_shooter_mount_table[0][vars->mount_index].pos);
            qzero_nc(rotation);
            rotation[2]=fast_arc_tan(g_shooter_mount_table[0][vars->mount_index].pos[0]-position[0],g_shooter_mount_table[0][vars->mount_index].pos[1]-position[1]);
            hero_reset_position_and_direction_pal(position,rotation,0,1);
            boss_start_move_tier(moby,0,2);
            qcopy_nc(vars->move_goal,g_shooter_mount_table[0][vars->mount_index].pos);
            vars->move_goal[2]+=1.5f;
        }
        break;
    case 3:
        boss_move_toward_target_pal(moby,-1.0f);
        if (moby->state_time>=101) moby_set_state(moby,4,-1);
        break;
    case 4:
        if (flag_set_first_pending(moby)) {
            boss_select_idle_anim_pal(moby);
            vars->hit_delay=50;
        }
        boss_move_toward_target_pal(moby,-1.0f);
        if (!vars->hit_delay) {
            vars->next_action=enemy_choose_action_pal(moby);
            moby_set_state(moby,5,-1);
        }
        break;
    case 5:
        if (flag_set_first_pending(moby)) boss_select_idle_anim_pal(moby);
        boss_move_toward_target_pal(moby,-1.0f);
        if (moby->state_time==vars->handler_a-vars->length)
            moby_start_timer_state((u8 *)vars->child,vars->length,vars->length+10);
        else if (moby->state_time==vars->handler_a-(((int)(g_boss_frame_offset) * 5 + 2) / 6))
            moby_store_attached_pos(moby,vars->aim.position);
        else if (vars->handler_a<moby->state_time)
            moby_set_state(moby,vars->next_action,-1);
        if (vars->next_action==7) {
            s32 frame = FloatToInt(38.083336f);
            if (moby->state_time==vars->handler_a-frame) PlayMobySound(8,0,moby);
        }
        break;
    case 6: case 7: case 8: case 9:
        if (flag_set_first_pending(moby)) boss_select_attack_anim_pal(moby);
        boss_move_toward_target_pal(moby,-1.0f);
        if (moby->seq==moby->next_seq) {
            if (math_is_value_within_step_pal(moby,1.0f)) {
                switch (moby->state) {
                case 7: boss_fire_beam_attack(moby); break;
                case 6: joint_query_pose_effect(moby); break;
                case 9: group_spawn_member_effect(moby); break;
                case 8: group_launch_members_pal(moby); break;
                }
            } else if (moby->anim_flags&2) {
                if (fast_dec_word_timer(&vars->wait_frames)) moby_set_state(moby,4,-1);
                else moby_set_state(moby,5,-1);
            }
        }
        break;
    case 10:
        if (flag_set_first_pending(moby)) {
            if (moby->next_seq!=7) anim_start_blended_pal(moby,7,0,17);
        }
        boss_move_toward_target_pal(moby,-1.0f);
        if (moby->anim_flags&2) moby_set_state(moby,11,-1);
        break;
    case 11:
        if (flag_set_first_pending(moby)) {
            if (moby->next_seq!=4) anim_start_blended_pal(moby,4,0,17);
            vars->move_speed=1.3000001f;
        }
        boss_move_toward_target_pal(moby,vars->move_speed);
        ApproachValue((f32 *)&vars->move_speed,0.0f,0.008f);
        ApproachValue((f32 *)&vars->move_goal[2],18.0f,0.040000003f);
        if (!moby->in_view) {
            moby_set_state(moby,1,2);
            boss_reset_with_children(moby);
        }
        break;
    case 12:
        if (flag_set_first_pending(moby)) {
            if (moby->next_seq!=7) anim_start_blended_pal(moby,7,0,17);
            vars->move_goal[2]+=1.0f;
            vars->turn_side=500;
            if (vars->info.health==0.0f && !moby->unk_7F) SetDeathBits_pal(moby,10,3);
        }
        boss_move_toward_target_pal(moby,-1.0f);
        if (vars->info.health<=0.0f) {
            g_hero.reach_distance=40.0f;
            coll_sweep_from_object(moby,g_shooter_mount_table[0][vars->mount_index].pos,0x10000,50.0f,100.0f,0.0f,0,1,0);
        }
        if (moby->anim_flags&2) {
            if (vars->info.health<=0.0f) moby_set_state(moby,13,2);
            else {
                switch(vars->tier) {
                case 3: break;
                case 4: path_reset_follower_to_point(g_moby_l07_array[0]+(vars->linked_moby<<8)); break;
                case 5: path_reset_follower_to_point(g_moby_l07_array[0]+(vars->linked_moby_2<<8)); break;
                }
                moby_set_state(moby,4,-1);
                vars->turn_side=0;
            }
        }
        break;
    case 13:
        if (req_push_queue(g_boss_request_queue,0x50)) {
            req_push_queue(g_boss_request_queue,0x51);
            req_push_queue(g_boss_request_queue,8);
            req_push_queue(g_boss_request_queue,0x52);
            req_launch_queued(g_boss_request_queue);
            moby_set_state(moby,14,-1);
        }
        break;
    case 14:
        if (((moby->flags^1)&1) && g_game_l07_mode_state==2) boss_reset_with_children(moby);
        coll_sweep_from_object(moby,g_shooter_mount_table[0][vars->mount_index].pos,0x10000,50.0f,100.0f,0.0f,0,1,0);
        if (!game_is_either_mode_two() && g_game_l07_mode_state!=2 && g_game_l07_mode_state!=1 && g_hero.state.control_mode!=HERO_MODE_DYING) {
            moby_mark_flag_and_append_to_list(8);
            data_set_small_value_and_refresh(8,1);
        }
        break;
    }
    siberius_gun_update_aim_pal(moby);
}
