#include "include_asm.h"

#include "common.h"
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
extern void UpdatePhasedDamageState(u8 *);
extern void boss_setup_screen_effect(u8 *);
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
extern void hero_reset_position_and_direction(void *,void *,s32,s32);
extern void boss_move_toward_target(u8 *,f32);
extern s32 flag_set_first_pending(u8 *);
extern void boss_select_idle_anim(u8 *);
extern s32 enemy_choose_action(u8 *);
extern void moby_start_timer_state(u8 *,s32,s32);
extern void moby_store_attached_pos(u8 *,void *);
extern s32 FloatToInt(f32);
extern int PlayMobySound(s32,s32,u8 *);
extern void boss_select_attack_anim(u8 *);
extern s32 math_is_value_within_step_us2(u8 *,f32);
extern void boss_fire_beam_attack(u8 *);
extern void joint_query_pose_effect(u8 *);
extern void group_spawn_member_effect(u8 *);
extern void group_launch_members(u8 *);
extern s32 fast_dec_word_timer(void *);
extern void anim_start_blended(u8 *,s32,s32,s32);
extern f32 ApproachValue(f32 *,f32,f32);
extern void boss_reset_with_children(u8 *);
extern void SetDeathBits_us2(u8 *,s32,s32);
extern s32 coll_sweep_from_object(u8 *,void *,s32,f32,f32,f32,s32,s32,s32);
extern void path_reset_follower_to_point(u8 *);
extern void moby_mark_flag_and_append_to_list(s32);
extern void data_set_small_value_and_refresh(s32,s32);
extern void siberius_gun_update_aim(u8 *);

/* Updates the boss. It runs the boss's states: waiting, intro, walking, several attacks, taking hits and the final death (USA v2.00). */
void boss_update_us2(Moby *boss)
{
    f32 pos[4];
    f32 rot[4];
    u8 *state = boss->pvars;
    UpdatePhasedDamageState(boss);
    switch (boss->behavior) {
    case 0:
    case 1:
        if (boss->state != 3 && boss->state != 11) boss_setup_screen_effect(boss);
        if (boss->behavior == 0) g_boss_l07_turn_rate_2 = 0.6981318f;
        break;
    case 2:
        if (*(u8 **)(state + 0x450)) {
            cam_end_override(*(u8 **)(state + 0x450));
            *(u8 **)(state + 0x450)=0;
        }
        break;
    }
    switch (boss->state) {
    case 1:
        if (IsPointInCuboid(&g_hero.motion,*(s32 *)(state + 0x170))) {
            g_boss_active_flag=1;
            if (!g_boss_started_flag) {
                if (req_push_queue(g_boss_request_queue,0x4f)) {
                    req_launch_queued(g_boss_request_queue);
                    moby_set_state(boss,2,-1);
                    goto start_path;
                }
            }
            boss_start_move_tier(boss,0,2);
            qcopy_nc(state+0x3e0,g_shooter_mount_table[0][*(s32 *)(state + 0x174)].pos);
            *(f32 *)(state + 0x3e8)+=1.5f;
start_path:
            script_queue_keyed_request(*(s32 *)(state + 0x18c),-1);
        }
        break;
    case 2:
        if (!game_is_either_mode_two()) {
            g_boss_started_flag=1;
            vec_scale_to_length(pos,(u8 *)&g_shooter_mount_table[0][*(s32 *)(state + 0x174)]+0x10,8.0f);
            FastVecAdd(pos,pos,g_shooter_mount_table[0][*(s32 *)(state + 0x174)].pos);
            qzero_nc(rot);
            rot[2]=fast_arc_tan(g_shooter_mount_table[0][*(s32 *)(state + 0x174)].pos[0]-pos[0],g_shooter_mount_table[0][*(s32 *)(state + 0x174)].pos[1]-pos[1]);
            hero_reset_position_and_direction(pos,rot,0,1);
            boss_start_move_tier(boss,0,2);
            qcopy_nc(state+0x3e0,g_shooter_mount_table[0][*(s32 *)(state + 0x174)].pos);
            *(f32 *)(state + 0x3e8)+=1.5f;
        }
        break;
    case 3:
        boss_move_toward_target(boss,-1.0f);
        if (boss->state_time>=121) moby_set_state(boss,4,-1);
        break;
    case 4:
        if (flag_set_first_pending(boss)) {
            boss_select_idle_anim(boss);
            *(s32 *)(state + 0x42c)=60;
        }
        boss_move_toward_target(boss,-1.0f);
        if (!*(s32 *)(state + 0x42c)) {
            *(s32 *)(state + 0x43c)=enemy_choose_action(boss);
            moby_set_state(boss,5,-1);
        }
        break;
    case 5:
        if (flag_set_first_pending(boss)) boss_select_idle_anim(boss);
        boss_move_toward_target(boss,-1.0f);
        if (boss->state_time==*(s32 *)(state + 0x444)-*(s32 *)(state + 0x448))
            moby_start_timer_state(*(u8 **)(state + 0x414),*(s32 *)(state + 0x448),*(s32 *)(state + 0x448)+10);
        else if (boss->state_time==*(s32 *)(state + 0x444)-g_boss_frame_offset)
            moby_store_attached_pos(boss,state+0x140);
        else if (*(s32 *)(state + 0x444)<boss->state_time)
            moby_set_state(boss,*(s32 *)(state + 0x43c),-1);
        if (*(s32 *)(state + 0x43c)==7) {
            s32 n = FloatToInt(45.3f);
            if (boss->state_time==*(s32 *)(state + 0x444)-n) PlayMobySound(8,0,boss);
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
                if (fast_dec_word_timer(state+0x438)) moby_set_state(boss,4,-1);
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
            *(f32 *)(state + 0x434)=1.0833334f;
        }
        boss_move_toward_target(boss,*(f32 *)(state + 0x434));
        ApproachValue((f32 *)(state+0x434),0.0f,0.0055555557f);
        ApproachValue((f32 *)(state+0x3e8),18.0f,0.033333335f);
        if (!boss->in_view) {
            moby_set_state(boss,1,2);
            boss_reset_with_children(boss);
        }
        break;
    case 12:
        if (flag_set_first_pending(boss)) {
            if (boss->next_seq!=7) anim_start_blended(boss,7,0,20);
            *(f32 *)(state + 0x3e8)+=1.0f;
            *(s32 *)(state + 0x440)=600;
            if (*(f32 *)(state + 0x20)==0.0f && !boss->unk_7F) SetDeathBits_us2(boss,10,3);
        }
        boss_move_toward_target(boss,-1.0f);
        if (*(f32 *)(state + 0x20)<=0.0f) {
            g_hero.reach_distance=40.0f;
            coll_sweep_from_object(boss,g_shooter_mount_table[0][*(s32 *)(state + 0x174)].pos,0x10000,50.0f,100.0f,0.0f,0,1,0);
        }
        if (boss->anim_flags&2) {
            if (*(f32 *)(state + 0x20)<=0.0f) moby_set_state(boss,13,2);
            else {
                switch(*(s32 *)(state + 0x420)) {
                case 3: break;
                case 4: path_reset_follower_to_point(g_moby_l07_array[0]+(*(s32 *)(state + 0x178)<<8)); break;
                case 5: path_reset_follower_to_point(g_moby_l07_array[0]+(*(s32 *)(state + 0x17c)<<8)); break;
                }
                moby_set_state(boss,4,-1);
                *(s32 *)(state + 0x440)=0;
            }
        }
        break;
    case 13:
        if (req_push_queue(g_boss_request_queue,0x50)) {
            req_push_queue(g_boss_request_queue,0x51);
            req_push_queue(g_boss_request_queue,8);
            req_push_queue(g_boss_request_queue,0x52);
            req_launch_queued(g_boss_request_queue);
            moby_set_state(boss,14,-1);
        }
        break;
    case 14:
        if (((boss->flags^1)&1) && g_game_l07_mode_state==2) boss_reset_with_children(boss);
        coll_sweep_from_object(boss,g_shooter_mount_table[0][*(s32 *)(state + 0x174)].pos,0x10000,50.0f,100.0f,0.0f,0,1,0);
        if (!game_is_either_mode_two() && g_game_l07_mode_state!=2 && g_game_l07_mode_state!=1 && g_hero.state.control_mode!=HERO_MODE_DYING) {
            moby_mark_flag_and_append_to_list(8);
            data_set_small_value_and_refresh(8,1);
        }
        break;
    }
    siberius_gun_update_aim(boss);
}
