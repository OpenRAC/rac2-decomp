#include "common.h"
#include "structs/moby.h"
#include "pvars/receiver_bot.h"
#include "structs/hero.h"

/* func_PAL_L18_0042C768, the PAL copy of func_L18_00427BE0: the same C, where the frame counts take the 50 Hz scale. */

/* Typed views cover the fields this update reads; unknown fields retain their offsets. */
typedef union {
    u16 uh[0x150];
    u32 ui[0xA8];
} HistoryView;
typedef union {
    u8 b[0x20];
    float f[8];
} PositionView;
extern HistoryView g_statistics_table;
/* This flag is save-block byte +0x4F (absolute 0x001A7A47). Keeping its
 * enclosing block preserves the two-instruction load and empty branch slot. */
extern u8 g_player_bolts[] __attribute__((sda));
extern unsigned g_frame_counter[] __attribute__((sda));
extern int g_current_map_index[] __attribute__((sda));
extern u8 g_moby_group_flags[];
extern PositionView g_camera_l18_position;
extern int g_hero_frozen_flag __attribute__((sda));
extern int D_001A79F0_gp SDATA(D_001A79F0);
extern int g_receiver_targeting_frames __attribute__((sda));
extern float g_receiver_targeting_distance __attribute__((sda));
extern float g_enemy_smooth_time;
extern int shooter_init_pal(void *);
extern void DeleteMoby(void *);
extern float fast_vec_dist(void *, void *);
extern void moby_update_ground_check(void *);
extern void moby_update_eased_node(void *,void *,int,float,float);
extern int moby_apply_damage_to_object_pal(void *,void *,int);
extern void moby_apply_pending_speed_limits_pal(void *);
extern void shooter_flag_group(void *,int);
extern void SetDeathBits_pal(void *,int,int);
extern void spawner_activate_nearest_enemy_pal(void *);
extern void moby_set_state(void *,int,int);
/* EE argument banks preserve the pointer/index/point/force and range/height
 * orders while this declaration places the range pair before the optional point. */
extern int weapon_select_aim_target(void *, int, float, float, void *, int);
extern int flag_is_third_pending_set(void *);
extern void level_store_value_pair_pal(int,int);
extern void SetCamera5Pose(void *,void *,int,int,int);
extern void object_copy_vector_to_selected(void *);
extern void cam_set_state_rotation(void *);
extern s32 hero_l18_set_move_state_pal(int,int);
extern float vec_distance_xy(void *,void *);
extern void moby_set_flag_bit(void *,int);
extern void moby_start_or_forward_anim_pal(void *,int,int,float);
extern int TryClaimNotice(int,int,int);
/* Refreshes targeting and combat reactions, including the player capture transition (PAL: 50 Hz frame counts). */
void receiver_bot_update_targeting_pal(Moby *moby) {
    ReceiverBotVars *vars = moby->pvars;
    int hit;
    if (!moby->behavior) {
        vars->sound = -1;
        if (shooter_init_pal(moby)) {
            DeleteMoby(moby);
            return;
        }
    }
    if (moby->in_view && fast_vec_dist(moby->position, &g_camera_l18_position) < 24.0f) {
        moby_update_ground_check(moby);
        moby->shadow_range = 22;
    }
    if (!(vars->spawn_kind & 0x80) || moby->oclass != MOBY_CLASS_RECEIVER_BOT) {
        vars->head_turn.scale = 0.0f;
        moby_update_eased_node(moby, &vars->head_turn,4,1.0f,1.0f);
    } else if (g_player_bolts[0x4F]) {
        vars->head_turn.scale = 0.5f / g_enemy_smooth_time;
        moby_update_eased_node(moby,&vars->head_turn,4,1.0f,1.0f);
    }
    if (moby->behavior != RECEIVER_BOT_IS_CONTROLLED && moby->command != 1 && moby->behavior != RECEIVER_BOT_IS_TAKEN && !g_hero_frozen_flag && g_hero.state.current != HERO_STATE_STAND_STILL) {
        hit = moby_apply_damage_to_object_pal(moby,&vars->reaction,0);
        if (hit) {
            moby_apply_pending_speed_limits_pal(moby);
            shooter_flag_group(moby,moby->group);
            if (hit == 4) {
                SetDeathBits_pal(moby,0,3);
                spawner_activate_nearest_enemy_pal(moby);
                moby_set_state(moby,RECEIVER_BOT_EXPLODES,RECEIVER_BOT_ENDS);
            }
        }
        vars->target_was_bot = vars->target_is_bot;
        weapon_select_aim_target(moby, vars->sight_area_now, 0.0f, 0.0f, 0, 0);
        {
            int id = vars->aim.moby->oclass;
            vars->target_is_bot = id == 0xEC0 /* moby class 3776 */ || id == 0xED4 /* moby class 3796 */ || id == MOBY_CLASS_RECEIVER_BOT;
        }
        if (!moby->command && moby->behavior != RECEIVER_BOT_IS_TAKEN && flag_is_third_pending_set(moby)) {
            moby->update_dist = 255;
            level_store_value_pair_pal(0,0);
            moby_apply_pending_speed_limits_pal(moby);
            SetCamera5Pose(&g_camera_l18_position,g_camera_l18_position.b+0x10,1,0,0);
            object_copy_vector_to_selected(&g_camera_l18_position);
            cam_set_state_rotation(g_camera_l18_position.b+0x10);
            if (g_hero.state.current == HERO_STATE_LOOK || g_hero.state.current == HERO_STATE_LOOK_WITH_WEAPON)
                hero_l18_set_move_state_pal(HERO_STATE_IDLE, 1);
            g_hero.move_lock_timer = ((s32)(20) * 5 + 2) / 6;
            vars->camera_speed = (vec_distance_xy(moby->position,&g_camera_l18_position)-g_receiver_targeting_distance) / (((s32)(g_receiver_targeting_frames) * 5 + 2) / 6);
            if (g_statistics_table.uh[0x294/2] < 65535)
                ++g_statistics_table.uh[0x294/2];
            if (((s32)(g_frame_counter[0]) * 5 + 2) / 6 > g_statistics_table.ui[0x298/4])
                g_statistics_table.ui[0x298/4] = ((s32)(g_frame_counter[0]) * 5 + 2) / 6;
            g_statistics_table.ui[0x29C/4] = (g_statistics_table.ui[0x29C/4] | (1 << g_current_map_index[0])) | 0x80000000;
            moby_set_flag_bit(moby,0);
            vars->take_over_timer = ((s32)(g_receiver_targeting_frames) * 5 + 2) / 6;
            moby_start_or_forward_anim_pal(moby,16,0,10.0f);
            g_hero_frozen_flag = 1;
            TryClaimNotice(6,0,20);
            moby_set_state(moby,0,RECEIVER_BOT_IS_TAKEN);
        }
    }
    moby->hit_slot = MOBY_NO_HIT;
    if (!vars->move.ground_material)
        moby_set_state(moby, RECEIVER_BOT_EXPLODES, RECEIVER_BOT_ENDS);
    if (vars->dies_with_mission && (g_moby_group_flags[moby->mission+(D_001A79F0_gp<<4)] & 0x80))
        moby_set_state(moby, RECEIVER_BOT_EXPLODES, RECEIVER_BOT_ENDS);
    if (vars->info.morph == 2) {
        moby_apply_pending_speed_limits_pal(moby);
        shooter_flag_group(moby,moby->group);
        spawner_activate_nearest_enemy_pal(moby);
        moby_set_state(moby,RECEIVER_BOT_GOES,RECEIVER_BOT_ENDS);
    }
}
