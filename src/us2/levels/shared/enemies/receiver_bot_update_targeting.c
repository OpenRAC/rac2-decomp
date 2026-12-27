#include "common.h"
#include "structs/camera.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/animation.h"
#include "game/gameplay.h"
#include "game/camera.h"

#include "moby_classes.h"
#include "structs/moby.h"
#include "pvars/receiver_bot.h"
#include "structs/hero.h"
#include "globals/player_bolts.h"
typedef union {
    u16 uh[0x150];
    u32 ui[0xA8];
} HistoryView;
typedef union {
    u8 b[0x20];
    float f[8];
} PositionView;
extern HistoryView g_statistics_table;
extern PlayerBolts g_player_bolts __attribute__((sda));
extern unsigned g_frame_counter[] __attribute__((sda));
extern int g_current_map_index[] __attribute__((sda));
extern u8 g_moby_group_flags[];
extern CameraSystem g_camera_l18;
extern int g_target_lock_disabled_l18 __attribute__((sda));
extern int g_current_map_index_gp SDATA(D_001A79F0);
extern int g_receiver_targeting_frames __attribute__((sda));
extern float g_receiver_targeting_distance __attribute__((sda));
extern float g_enemy_smooth_time;
extern int shooter_init(void *);
extern void shooter_flag_group(void *,int);
extern void SetDeathBits_us2(void *,int,int);
extern void spawner_activate_nearest_enemy(void *);
extern int weapon_select_aim_target(void *, int, float, float, void *, int);
extern void level_store_value_pair_us2(int,int);
extern s32 hero_l18_set_move_state_us2(int,int);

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
    if (o->in_view && fast_vec_dist(o->position, g_camera_l18.pos) < 24.0f) {
        moby_update_ground_check(o);
        o->shadow_range = 22;
    }
    if (!(s->spawn_kind & 0x80) || o->oclass != MOBY_CLASS_RECEIVER_BOT) {
        s->head_turn.scale = 0.0f;
        joint_turn_update(o, &s->head_turn,4,1.0f,1.0f);
    } else if (((u8 *)&g_player_bolts)[0x4F]) {
        s->head_turn.scale = 0.5f / g_enemy_smooth_time;
        joint_turn_update(o,&s->head_turn,4,1.0f,1.0f);
    }
    if (o->behavior != RECEIVER_BOT_IS_CONTROLLED && o->command != 1 && o->behavior != RECEIVER_BOT_IS_TAKEN && !g_target_lock_disabled_l18 && g_hero.state.current != HERO_STATE_STAND_STILL) {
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
            s->target_is_bot = id == MOBY_CLASS_RECEIVER_BOT_2 || id == 0xED4 || id == MOBY_CLASS_RECEIVER_BOT;
        }
        if (!o->command && o->behavior != RECEIVER_BOT_IS_TAKEN && flag_is_third_pending_set(o)) {
            o->update_dist = 255;
            level_store_value_pair_us2(0,0);
            moby_apply_pending_speed_limits(o);
            SetCamera5Pose((PositionView *)g_camera_l18.pos,(unsigned char *)g_camera_l18.rot,1,0,0);
            object_copy_vector_to_selected((PositionView *)g_camera_l18.pos);
            cam_set_state_rotation((unsigned char *)g_camera_l18.rot);
            if (g_hero.state.current == HERO_STATE_LOOK || g_hero.state.current == HERO_STATE_LOOK_WITH_WEAPON)
                hero_l18_set_move_state_us2(HERO_STATE_IDLE, 1);
            g_hero.move_lock_timer = 20;
            s->camera_speed = (vec_distance_xy(o->position,(PositionView *)g_camera_l18.pos)-g_receiver_targeting_distance) / g_receiver_targeting_frames;
            if (g_statistics_table.uh[0x294/2] < 65535)
                ++g_statistics_table.uh[0x294/2];
            if (g_frame_counter[0] > g_statistics_table.ui[0x298/4])
                g_statistics_table.ui[0x298/4] = g_frame_counter[0];
            g_statistics_table.ui[0x29C/4] = (g_statistics_table.ui[0x29C/4] | (1 << g_current_map_index[0])) | 0x80000000;
            moby_set_flag_bit(o,0);
            s->take_over_timer = g_receiver_targeting_frames;
            moby_start_or_forward_anim(o,16,0,10.0f);
            g_target_lock_disabled_l18 = 1;
            TryClaimNotice(6,0,20);
            moby_set_state(o,0,RECEIVER_BOT_IS_TAKEN);
        }
    }
    o->hit_slot = MOBY_NO_HIT;
    if (!s->move.ground_material)
        moby_set_state(o, RECEIVER_BOT_EXPLODES, RECEIVER_BOT_ENDS);
    if (s->dies_with_mission && (g_moby_group_flags[o->mission+(g_current_map_index_gp<<4)] & 0x80))
        moby_set_state(o, RECEIVER_BOT_EXPLODES, RECEIVER_BOT_ENDS);
    if (s->info.morph == 2) {
        moby_apply_pending_speed_limits(o);
        shooter_flag_group(o,o->group);
        spawner_activate_nearest_enemy(o);
        moby_set_state(o,RECEIVER_BOT_GOES,RECEIVER_BOT_ENDS);
    }
}
