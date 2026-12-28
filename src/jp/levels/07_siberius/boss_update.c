#include "common.h"
#include "enums/level.h"
#include "structs/cuboid.h"
#include "globals/request_queue.h"
#include "units.h"
#include "enums/game_mode.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "pvars/siberius_boss.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/camera.h"
#include "game/hero.h"
#include "game/audio.h"
#include "game/animation.h"

extern int moby_anim_passes_jp(struct Moby *moby, float mark);
extern void SetDeathBits_jp(struct Moby *moby, int flags, int);

extern u8 g_boss_started_flag NOT_SDA;
extern RequestQueue g_request_queue_l07 NOT_SDA;
extern Cuboid *g_cuboids_l07[] __attribute__((sda));
extern Moby *g_moby_pool_start_l07[] __attribute__((sda));
extern f32 g_boss_turn_rate_2_l07;
extern s32 g_boss_active_flag;
extern s32 g_boss_frame_offset;
extern s32 g_current_game_mode_l07;
extern void UpdatePhasedDamageState(u8 *);
extern void boss_setup_camera(u8 *);
extern void boss_start_move_tier(u8 *,s32,s32);
extern void boss_move_toward_target(u8 *,f32);
extern void boss_select_idle_anim(u8 *);
extern s32 enemy_choose_action(u8 *);
extern void moby_start_timer_state(u8 *,s32,s32);
extern void moby_store_attached_pos(u8 *,void *);
extern void boss_select_attack_anim(u8 *);
extern void boss_fire_beam_attack(u8 *);
extern void joint_query_pose_effect(u8 *);
extern void group_spawn_member_effect(u8 *);
extern void group_launch_members(u8 *);
extern void boss_reset_with_children(u8 *);
extern s32 coll_sweep_from_object(u8 *, void *, f32, s32, f32, f32, s32, s32, s32);
extern void path_reset_follower_to_point(u8 *);
extern void siberius_gun_update_aim_jp(u8 *);

/* Updates the boss. It runs the boss's states: waiting, intro, walking, several attacks, taking hits and the final death, and keeps its parts up to date every frame. */
void boss_update_jp(Moby *moby)
{
    f32 pos[4];
    f32 rot[4];
    SiberiusBossVars *vars = moby->pvars;
    UpdatePhasedDamageState(moby);
    switch (moby->behavior) {
    case 0:
    case 1:
        if (moby->state != SIBERIUS_BOSS_COMES_IN && moby->state != SIBERIUS_BOSS_LEAVES) boss_setup_camera(moby);
        if (moby->behavior == 0) g_boss_turn_rate_2_l07 = DEG(40);
        break;
    case 2:
        if (vars->camera) {
            cam_end_override(vars->camera);
            vars->camera=0;
        }
        break;
    }
    switch (moby->state) {
    case SIBERIUS_BOSS_WAITS:
        if (IsPointInCuboid(g_hero.motion.pos,vars->cuboid_index)) {
            g_boss_active_flag=1;
            if (!g_boss_started_flag) {
                if (req_push_queue(&g_request_queue_l07,0x4f)) {
                    req_launch_queued(&g_request_queue_l07);
                    moby_set_state(moby,SIBERIUS_BOSS_STARTS_FIGHT,-1);
                    goto start_path;
                }
            }
            boss_start_move_tier(moby,0,2);
            qcopy_nc(vars->move_goal,g_cuboids_l07[0][vars->mount_index].position);
            vars->move_goal[2]+=1.5f;
start_path:
            script_queue_keyed_request(vars->request_key,-1);
        }
        break;
    case SIBERIUS_BOSS_STARTS_FIGHT:
        if (!game_is_either_mode_two()) {
            g_boss_started_flag=1;
            vec_scale_to_length(pos,(u8 *)&g_cuboids_l07[0][vars->mount_index]+0x10,8.0f);
            FastVecAdd(pos,pos,g_cuboids_l07[0][vars->mount_index].position);
            qzero_nc(rot);
            rot[2]=fast_arc_tan(g_cuboids_l07[0][vars->mount_index].position[0]-pos[0],g_cuboids_l07[0][vars->mount_index].position[1]-pos[1]);
            hero_reset_position_and_direction(pos,rot,0,1);
            boss_start_move_tier(moby,0,2);
            qcopy_nc(vars->move_goal,g_cuboids_l07[0][vars->mount_index].position);
            vars->move_goal[2]+=1.5f;
        }
        break;
    case SIBERIUS_BOSS_COMES_IN:
        boss_move_toward_target(moby,-1.0f);
        if (moby->state_time>=121) moby_set_state(moby,SIBERIUS_BOSS_STANDS,-1);
        break;
    case SIBERIUS_BOSS_STANDS:
        if (moby_enters_state(moby)) {
            boss_select_idle_anim(moby);
            vars->hit_delay=60;
        }
        boss_move_toward_target(moby,-1.0f);
        if (!vars->hit_delay) {
            vars->next_action=enemy_choose_action(moby);
            moby_set_state(moby,SIBERIUS_BOSS_PREPARES_ATTACK,-1);
        }
        break;
    case SIBERIUS_BOSS_PREPARES_ATTACK:
        if (moby_enters_state(moby)) boss_select_idle_anim(moby);
        boss_move_toward_target(moby,-1.0f);
        if (moby->state_time==vars->handler_a-vars->length)
            moby_start_timer_state((void *)vars->child,vars->length,vars->length+10);
        else if (moby->state_time==vars->handler_a-g_boss_frame_offset)
            moby_store_attached_pos(moby,vars->aim.position);
        else if (vars->handler_a<moby->state_time)
            moby_set_state(moby,vars->next_action,-1);
        if (vars->next_action==7) {
            s32 n = FloatToInt(45.3f);
            if (moby->state_time==vars->handler_a-n) PlayMobySound(8,0,moby);
        }
        break;
    case SIBERIUS_BOSS_ATTACKS_WITH_POSE: case SIBERIUS_BOSS_FIRES_BEAM: case SIBERIUS_BOSS_LAUNCHES_GROUP: case SIBERIUS_BOSS_SPAWNS_GROUP_MEMBER:
        if (moby_enters_state(moby)) boss_select_attack_anim(moby);
        boss_move_toward_target(moby,-1.0f);
        if (moby->seq==moby->next_seq) {
            if (moby_anim_passes_jp(moby,1.0f)) {
                switch (moby->state) {
                case SIBERIUS_BOSS_FIRES_BEAM: boss_fire_beam_attack(moby); break;
                case SIBERIUS_BOSS_ATTACKS_WITH_POSE: joint_query_pose_effect(moby); break;
                case SIBERIUS_BOSS_SPAWNS_GROUP_MEMBER: group_spawn_member_effect(moby); break;
                case SIBERIUS_BOSS_LAUNCHES_GROUP: group_launch_members(moby); break;
                }
            } else if (moby->anim_flags&MOBY_ANIM_ENDED) {
                if (fast_dec_word_timer(&vars->wait_frames)) moby_set_state(moby,SIBERIUS_BOSS_STANDS,-1);
                else moby_set_state(moby,SIBERIUS_BOSS_PREPARES_ATTACK,-1);
            }
        }
        break;
    case SIBERIUS_BOSS_LAUGHS:
        if (moby_enters_state(moby)) {
            if (moby->next_seq!=7) anim_start_blended(moby,7,0,20);
        }
        boss_move_toward_target(moby,-1.0f);
        if (moby->anim_flags&MOBY_ANIM_ENDED) moby_set_state(moby,SIBERIUS_BOSS_LEAVES,-1);
        break;
    case SIBERIUS_BOSS_LEAVES:
        if (moby_enters_state(moby)) {
            if (moby->next_seq!=4) anim_start_blended(moby,4,0,20);
            vars->move_speed=PER_SEC(65);
        }
        boss_move_toward_target(moby,vars->move_speed);
        ApproachValue(&vars->move_speed,0.0f,PER_SEC_SQ(20));
        ApproachValue(&vars->move_goal[2],18.0f,PER_SEC(2));
        if (!moby->in_view) {
            moby_set_state(moby,SIBERIUS_BOSS_WAITS,2);
            boss_reset_with_children(moby);
        }
        break;
    case SIBERIUS_BOSS_IS_HIT:
        if (moby_enters_state(moby)) {
            if (moby->next_seq!=7) anim_start_blended(moby,7,0,20);
            vars->move_goal[2]+=1.0f;
            vars->turn_side=600;
            if (vars->info.health==0.0f && !moby->death_count) SetDeathBits_jp(moby,10,3);
        }
        boss_move_toward_target(moby,-1.0f);
        if (vars->info.health<=0.0f) {
            g_hero.reach_distance=40.0f;
            coll_sweep_from_object(moby, g_cuboids_l07[0][vars->mount_index].position, 50.0f, 0x10000, 100.0f, 0.0f, 0, 1, 0);
        }
        if (moby->anim_flags&MOBY_ANIM_ENDED) {
            if (vars->info.health<=0.0f) moby_set_state(moby,SIBERIUS_BOSS_ENDS_FIGHT,2);
            else {
                switch(vars->tier) {
                case 3: break;
                case 4: path_reset_follower_to_point(&g_moby_pool_start_l07[0][vars->linked_moby]); break;
                case 5: path_reset_follower_to_point(&g_moby_pool_start_l07[0][vars->linked_moby_2]); break;
                }
                moby_set_state(moby,SIBERIUS_BOSS_STANDS,-1);
                vars->turn_side=0;
            }
        }
        break;
    case SIBERIUS_BOSS_ENDS_FIGHT:
        if (req_push_queue(&g_request_queue_l07,0x50)) {
            req_push_queue(&g_request_queue_l07,0x51);
            req_push_queue(&g_request_queue_l07,8);
            req_push_queue(&g_request_queue_l07,0x52);
            req_launch_queued(&g_request_queue_l07);
            moby_set_state(moby,SIBERIUS_BOSS_WAITS_FOR_SCENE,-1);
        }
        break;
    case SIBERIUS_BOSS_WAITS_FOR_SCENE:
        if (((moby->flags^1)&1) && g_current_game_mode_l07==GAME_MODE_CUTSCENE) boss_reset_with_children(moby);
        coll_sweep_from_object(moby, g_cuboids_l07[0][vars->mount_index].position, 50.0f, 0x10000, 100.0f, 0.0f, 0, 1, 0);
        if (!game_is_either_mode_two() && g_current_game_mode_l07!=GAME_MODE_CUTSCENE && g_current_game_mode_l07!=GAME_MODE_MOVIE && g_hero.state.control_mode!=HERO_MODE_DYING) {
            level_set_visited(8);
            level_leave_for(LEVEL_TABORA,1);
        }
        break;
    }
    siberius_gun_update_aim_jp(moby);
}
