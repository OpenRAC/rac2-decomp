#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"
#include "pvars/receiver_bot.h"
#include "structs/hero.h"
typedef union {
    u16 uh[0x150];
    u32 ui[0xA8];
} HistoryView;
typedef union {
    u8 b[0x20];
    float f[8];
} PositionView;
extern HistoryView g_statistics_table;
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
extern int shooter_init(void *);
extern void DeleteMoby(void *);
extern float fast_vec_dist(void *, void *);
extern void moby_update_ground_check(void *);
extern void moby_update_eased_node(void *,void *,int,float,float);
extern int moby_apply_damage_to_object(void *,void *,int);
extern void moby_apply_pending_speed_limits(void *);
extern void shooter_flag_group(void *,int);
extern void SetDeathBits_us2(void *,int,int);
extern void spawner_activate_nearest_enemy(void *);
extern void moby_set_state(void *,int,int);
extern int weapon_select_aim_target(void *, int, float, float, void *, int);
extern int flag_is_third_pending_set(void *);
extern void level_store_value_pair_us2(int,int);
extern void SetCamera5Pose(void *,void *,int,int,int);
extern void object_copy_vector_to_selected(void *);
extern void cam_set_state_rotation(void *);
extern s32 hero_l18_set_move_state_us2(int,int);
extern float vec_distance_xy(void *,void *);
extern void moby_set_flag_bit(void *,int);
extern void moby_start_or_forward_anim(void *,int,int,float);
extern int TryClaimNotice(int,int,int);

/* Refreshes targeting and combat reactions, including the player capture transition. */
void receiver_bot_update_targeting_us2(Moby *o) {
    ReceiverBotVars *s = o->pvars;
    int hit;
    if (!o->behavior) {
        s->sound = -1;
        if (shooter_init(o)) {
            DeleteMoby(o);
            return;
        }
    }
    if (o->in_view && fast_vec_dist(o->position, &g_camera_l18_position) < 24.0f) {
        moby_update_ground_check(o);
        o->shadow_range = 22;
    }
    if (!(s->spawn_kind & 0x80) || o->oclass != 0xEE1) {
        s->head_turn.scale = 0.0f;
        moby_update_eased_node(o, &s->head_turn,4,1.0f,1.0f);
    } else if (g_player_bolts[0x4F]) {
        s->head_turn.scale = 0.5f / g_enemy_smooth_time;
        moby_update_eased_node(o,&s->head_turn,4,1.0f,1.0f);
    }
    if (o->behavior != RECEIVER_BOT_IS_CONTROLLED && o->command != 1 && o->behavior != RECEIVER_BOT_IS_TAKEN && !g_hero_frozen_flag && g_hero.state.current != HERO_STATE_STAND_STILL) {
        hit = moby_apply_damage_to_object(o,&s->reaction,0);
        if (hit) {
            moby_apply_pending_speed_limits(o);
            shooter_flag_group(o,o->group);
            if (hit == 4) {
                SetDeathBits_us2(o,0,3);
                spawner_activate_nearest_enemy(o);
                moby_set_state(o,RECEIVER_BOT_EXPLODES,RECEIVER_BOT_ENDS);
            }
        }
        s->target_was_bot = s->target_is_bot;
        weapon_select_aim_target(o, s->sight_area_now, 0.0f, 0.0f, 0, 0);
        {
            int id = s->aim.moby->oclass;
            s->target_is_bot = id == 0xEC0 || id == 0xED4 || id == 0xEE1;
        }
        if (!o->command && o->behavior != RECEIVER_BOT_IS_TAKEN && flag_is_third_pending_set(o)) {
            o->update_dist = 255;
            level_store_value_pair_us2(0,0);
            moby_apply_pending_speed_limits(o);
            SetCamera5Pose(&g_camera_l18_position,g_camera_l18_position.b+0x10,1,0,0);
            object_copy_vector_to_selected(&g_camera_l18_position);
            cam_set_state_rotation(g_camera_l18_position.b+0x10);
            if (g_hero.state.current == HERO_STATE_LOOK || g_hero.state.current == HERO_STATE_LOOK_WITH_WEAPON)
                hero_l18_set_move_state_us2(HERO_STATE_IDLE, 1);
            g_hero.move_lock_timer = 20;
            s->camera_speed = (vec_distance_xy(o->position,&g_camera_l18_position)-g_receiver_targeting_distance) / g_receiver_targeting_frames;
            if (g_statistics_table.uh[0x294/2] < 65535)
                ++g_statistics_table.uh[0x294/2];
            if (g_frame_counter[0] > g_statistics_table.ui[0x298/4])
                g_statistics_table.ui[0x298/4] = g_frame_counter[0];
            g_statistics_table.ui[0x29C/4] = (g_statistics_table.ui[0x29C/4] | (1 << g_current_map_index[0])) | 0x80000000;
            moby_set_flag_bit(o,0);
            s->take_over_timer = *(u16 *)&g_receiver_targeting_frames;
            moby_start_or_forward_anim(o,16,0,10.0f);
            g_hero_frozen_flag = 1;
            TryClaimNotice(6,0,20);
            moby_set_state(o,0,RECEIVER_BOT_IS_TAKEN);
        }
    }
    o->hit_slot = MOBY_NO_HIT;
    if (!s->move.ground_material)
        moby_set_state(o, RECEIVER_BOT_EXPLODES, RECEIVER_BOT_ENDS);
    if (s->dies_with_mission && (g_moby_group_flags[o->mission+(D_001A79F0_gp<<4)] & 0x80))
        moby_set_state(o, RECEIVER_BOT_EXPLODES, RECEIVER_BOT_ENDS);
    if (s->info.morph == 2) {
        moby_apply_pending_speed_limits(o);
        shooter_flag_group(o,o->group);
        spawner_activate_nearest_enemy(o);
        moby_set_state(o,RECEIVER_BOT_GOES,RECEIVER_BOT_ENDS);
    }
}
