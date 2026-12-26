#include "names.h"
/* func_PAL_L18_0042DC68, the PAL copy of func_L18_00428F08: the same C, with frame counts scaled to
 * 50 Hz, per-frame float rates multiplied by 6/5 or 36/25, and D_L18_001B1260 read as a word.  The
 * callback passed to func_PAL_0029C0F0 is a different function in level 20, hence its ref_ name. */
/* EE argument banks are independent; the interleaved call declaration agrees
 * with the matched motion callers and preserves each bank's argument order. */
#include "common.h"
#include "structs/voice.h"
#include "structs/moby.h"
#include "pvars/receiver_bot.h"
#include "structs/hero.h"

typedef struct { int q __attribute__((mode(TI))); } QuadBlock;

extern int g_current_map_index MACRO_ADDR;
extern u8 g_hero_frame_flag[];
extern SoundVoices g_sound_state;
typedef union { u8 b[0x1000]; s16 h[0x800]; u16 uh[0x800]; s32 i[0x400]; u32 ui[0x400]; f32 f[0x400]; u8 *p[0x400]; } View;
extern u8 g_subtitle_history[];
extern u8 g_moby_group_flags[];
extern u8 g_moby_nibble_table[];
extern u8 g_explosion_effect_desc[] MACRO_ADDR;
extern s32 g_hero_frozen_flag MACRO_ADDR;
extern float g_receiver_aim_turn_rate __attribute__((sda));
extern float g_receiver_aim_move_speed __attribute__((sda));
extern s32 g_enemy_timer_min __attribute__((sda));
extern s32 g_enemy_timer_max __attribute__((sda));
extern s32 g_receiver_timer_reset __attribute__((sda));
extern s32 g_receiver_delay_min __attribute__((sda));
extern s32 g_receiver_delay_max __attribute__((sda));
extern s32 g_receiver_delay_limit __attribute__((sda));
extern s32 g_receiver_targeting_frames __attribute__((sda));
extern float g_receiver_targeting_distance __attribute__((sda));
extern float g_receiver_offset_height __attribute__((sda));
extern float g_receiver_sway_angle __attribute__((sda));
extern s32 g_door_trigger_flags[] __attribute__((sda));
extern u8 g_map_flags_table[] MACRO_ADDR;
extern s32 g_moby_l18_table MACRO_ADDR;
extern QuadBlock g_camera_l18_position[];
extern u8 g_trigger_flag_tables[][0x464];
extern u8 g_trigger_l18_flags[][0x464];
extern u8 g_receiver_flag_buffer[];

extern s32 FastDecTimer(void *);
extern void FastMemSet(void *, u32, s32);
extern void add_vectors(void *, void *, void *);
extern void FastVecSub(void *, void *, void *);
extern float vec_distance_xy(void *, void *);
extern void vec_scale_to_length(void *, void *, float);
extern float FastSin(float);
extern float fast_arc_tan(float, float);
extern float IntToFloat(s32);
extern s32 subtitle_request_voice_line_pal(s32, s32);
extern void level_store_value_pair_pal(s32, void *);
extern void DeleteMoby(void *);
extern void SetDeathBits_pal(void *, s32, s32);
extern void anim_start_blended_pal(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 math_random_int_range(s32, s32);
extern float math_approach_target_with_direction_mode(void *out, float, void *in, s32, float, float, float);
extern void gfx_update_color_fade_pal(void *, void *);
extern float math_wrap_angle_to_pi(float);
extern void SpawnExplosionEffects_pal(void *, void *, void *, float, float, s32, s32, s32, float, float,
                          float, float, s32, float, s32, s32, s32, s32, s32);
extern s32 moby_is_in_selected_zone(void *);
extern int TryClaimNotice(s32, s32, s32);
extern s32 moby_dispatch_action_by_kind(void *, void *);
extern s32 flag_set_second_pending(void *);
extern s32 moby_step_at_own_position_pal(void *);
extern int moby_step_at_own_position_factor_pal(void *, float);
extern void moby_set_controller_speed_limits(void *, float, float, float, float);
extern void snd_stop_voice(s32);
extern s32 snd_play_from_class_bank(s32, s32, void *, s32);
extern void object_copy_vector_to_selected(void *);
extern void cam_set_state_rotation(void *);
extern void cam_set_mode_state(s32);
extern s32 func_001163B0(void);
extern s32 coll_point_inside_region(void *, s32);
extern s32 moby_fuse_linked_objects(void *, void *, void *, void *, s32);
extern int moby_aim_move_record_at_target(void *, void *, float, float);
extern s32 hero_adjust_jump_speed_to_target_pal(void *, float, float, float);
extern void hero_attach_to_object_pal(s32, s32, void *);
extern void hero_detach_from_object_pal(s32);
extern s32 point_in_path_xy_by_id(void *, s32, s32);
extern float path_find_best_point_by_id(void *, void *, void *, s32, float);
extern void ref_PAL_L18_0042DC68_00(void);
extern void moby_reset_color_grey(void *);
extern s32 shooter_is_enemy_alive(void *);
extern s32 moby_is_target_in_sight(void *, void *);
extern void moby_start_or_forward_anim_pal(void *, s32, s32, float);
extern void moby_release_shared_resource(void *);
extern void moby_acquire_shared_resource(void *);
extern s32 moby_set_path(void *, s32, s32);
extern void moby_wake_linked_enemy_pal(void *);
extern void shooter_flag_group(void *, s32);
extern void receiver_bot_update_targeting_pal(void *);
extern void enemy_tick_timers_pal(void *);
extern s32 enemy_get_kind_index(void *);
extern int shooter_update_ranged_attack_pal(void *);
extern void receiver_bot_move_toward_target_pal(void *);

/* Runs every frame for the Receiver Bot style enemy. It watches the player, picks its next move, handles being grabbed and carried, and finally hands over to the shared per-frame tick (PAL: 50 Hz timings). */
void receiver_bot_update_pal(Moby *moby) {
    float camera_pos[4] __attribute__((aligned(16)));
    float dir_vec[4] __attribute__((aligned(16)));
    float angles[4] __attribute__((aligned(16)));
    float offset_vec[4] __attribute__((aligned(16)));
    float temp_vec[4] __attribute__((aligned(16)));
    u8 *vars;
    s32 enemy_kind;

    if (moby_is_in_selected_zone(moby->position) == 0)
        return;
    vars = ((View *)moby)->p[0x68 / 4];
    receiver_bot_update_targeting_pal(moby);
    switch (((View *)moby)->b[0x95]) {
    case 1:
        if (((View *)moby)->b[0x42] == 0xD)
            ((View *)moby)->i[0x48 / 4] = 0;
        break;
    case 2:
        if (!(((View *)vars)->b[0x399] & 1) && (((View *)vars)->i[0x234 / 4] == 1 || ((View *)vars)->h[0x390 / 2] != 0)
            && (shooter_is_enemy_alive(*(void **)(vars + 0x230)) == 0
                || moby_is_target_in_sight(moby, *(void **)(vars + 0x230)) != 0)) {
            shooter_flag_group(moby, ((View *)moby)->b[0x21]);
            ((View *)vars)->i[0x37C / 4] = ((View *)vars)->i[0x364 / 4];
            ((View *)vars)->i[0x13C / 4] = ((View *)vars)->i[0x384 / 4];
            ((View *)vars)->h[0x392 / 2] = ((View *)vars)->b[0x398];
            if (((View *)vars)->i[0x368 / 4] != -1
                && (((View *)vars)->i[0x3A4 / 4] == -1 || coll_point_inside_region(vars + 0x220, ((View *)vars)->i[0x3A4 / 4]) == 0)) {
                if (**(s32 **)(vars + 0x3A8) == 0 && **(s32 **)(vars + 0x3AC) < g_receiver_delay_limit) {
                    **(s32 **)(vars + 0x3A8) = ((s32)math_random_int_range(g_receiver_delay_min, g_receiver_delay_max) * 5 + 2) / 6;
                    moby_acquire_shared_resource(moby);
                    moby_set_state(moby, RECEIVER_BOT_TURNS, RECEIVER_BOT_JUMPS);
                }
            } else {
                moby_set_path(moby, ((View *)vars)->i[0x370 / 4], -1);
                moby_set_state(moby, RECEIVER_BOT_TURNS, RECEIVER_BOT_WAKES);
            }
        }
        break;
    case 3:
        if (((View *)vars)->h[0x392 / 2] == 0) {
            moby_start_or_forward_anim_pal(moby, 3, 0, 5.0f);
            if (((View *)vars)->i[0x370 / 4] != -1) {
                moby_set_state(moby, RECEIVER_BOT_NOTICES, RECEIVER_BOT_COMES);
            } else {
                moby_set_path(moby, ((View *)vars)->i[0x374 / 4], -1);
                ((View *)vars)->h[0x390 / 2] = ((s32)math_random_int_range(g_enemy_timer_min, g_enemy_timer_max) * 5 + 2) / 6;
                moby_set_state(moby, RECEIVER_BOT_NOTICES, RECEIVER_BOT_FIGHTS);
            }
        }
        break;
    case 4:
        if (((View *)vars)->h[0x392 / 2] == 0) {
            ((View *)moby)->b[0x31] = 1;
            ((View *)moby)->uh[0x34 / 2] &= ~1;
            path_find_best_point_by_id(camera_pos, moby->position, &g_hero.motion, ((View *)vars)->i[0x368 / 4], 0.0f);
            moby_start_or_forward_anim_pal(moby, 6, 0, 5.0f);
            moby_aim_move_record_at_target(moby, camera_pos, g_receiver_aim_move_speed * 0.020000001f, g_receiver_aim_turn_rate * 0.00040000002f);
            moby_set_state(moby, RECEIVER_BOT_IN_JUMP, RECEIVER_BOT_ENDS);
        }
        break;
    case 5:
        if (((View *)vars)->i[0x234 / 4] == 1 && ((View *)vars)->h[0x390 / 2] == 0)
            ((View *)vars)->h[0x390 / 2] = ((s32)math_random_int_range(g_enemy_timer_min, g_enemy_timer_max) * 5 + 2) / 6;
        break;
    case 6:
        if ((((View *)vars)->i[0x234 / 4] != 1 && ((View *)vars)->h[0x390 / 2] == 0)
            || (((View *)vars)->b[0x3B2] != 0 && ((View *)vars)->b[0x3B3] == 0)
            || (((View *)vars)->b[0x3B3] != 0 && (((View *)vars)->p[0x230 / 4])[0xBC] == 0)) {
            ((View *)vars)->h[0x390 / 2] = 0;
            moby_start_or_forward_anim_pal(moby, (func_001163B0() & 1) | 4, 0, 10.0f);
            moby_set_state(moby, RECEIVER_BOT_STANDS, RECEIVER_BOT_SLEEPS);
        } else if (((View *)vars)->b[0x3B0] == 0 && ((View *)vars)->i[0x368 / 4] != -1 && ((View *)vars)->i[0x3A4 / 4] != -1
                   && coll_point_inside_region(vars + 0x220, ((View *)vars)->i[0x3A4 / 4]) == 0
                   && **(s32 **)(vars + 0x3A8) == 0 && **(s32 **)(vars + 0x3AC) < g_receiver_delay_limit) {
            **(s32 **)(vars + 0x3A8) = ((s32)math_random_int_range(g_receiver_delay_min, g_receiver_delay_max) * 5 + 2) / 6;
            moby_acquire_shared_resource(moby);
            moby_set_state(moby, 0, RECEIVER_BOT_JUMPS);
        }
        break;
    case 9: {
        s32 hit_flags = moby_dispatch_action_by_kind(moby, vars + 0x50);

        if (hit_flags & 1) {
            SetDeathBits_pal(moby, 0, 3);
            moby_set_state(moby, RECEIVER_BOT_EXPLODES, -1);
        } else if (hit_flags & 2) {
            ((View *)vars)->h[0x390 / 2] = ((s32)math_random_int_range(g_enemy_timer_min, g_enemy_timer_max) * 5 + 2) / 6;
            shooter_flag_group(moby, ((View *)moby)->b[0x21]);
            if (((View *)moby)->b[0xBC] == 1) {
                moby_start_or_forward_anim_pal(moby, 13, 0, 10.0f);
                moby_set_state(moby, RECEIVER_BOT_UNDER_CONTROL, RECEIVER_BOT_IS_CONTROLLED);
            } else {
                moby_start_or_forward_anim_pal(moby, (func_001163B0() & 1) | 4, 0, 10.0f);
                moby_set_state(moby, RECEIVER_BOT_MOVES, RECEIVER_BOT_FIGHTS);
            }
        }
        break;
    }
    case 11: {
        s32 link_index;
        u8 *linked;

        ((View *)vars)->f[0x100 / 4] = 0.699999988f;
        link_index = ((View *)vars)->i[0x3B4 / 4];
        if (link_index != -1 && (linked = (u8 *)((link_index << 8) + g_moby_l18_table), *(s16 *)(linked + 0xAA) == 0x114D)
            && linked[0x20] != 0xFE && linked[0x20] != 0xFD) {
            if (linked[0xBC] == 0) {
                ((View *)moby)->b[0x23] = 0x80;
                ((View *)moby)->f[0x2C / 4] = *(float *)(((View *)moby)->p[0x24 / 4] + 0x24);
                ((View *)moby)->b[0x31] = 1;
                ((View *)moby)->uh[0x34 / 2] &= ~1;
                moby_set_state(moby, 0, RECEIVER_BOT_LEAVES_CARRIER);
            }
        } else {
            ((View *)moby)->b[0x31] = 1;
            ((View *)moby)->uh[0x34 / 2] &= ~1;
            moby_fuse_linked_objects(moby, moby->position, moby->rot, 0, 0);
            moby_set_state(moby, 0, RECEIVER_BOT_GROWS);
        }
        break;
    }
    case 12: {
        u8 *linked;

        *(QuadBlock *)moby->position = *(QuadBlock *)((u8 *)((((View *)vars)->i[0x3B4 / 4] << 8) + g_moby_l18_table) + 0x10);
        linked = (u8 *)((((View *)vars)->i[0x3B4 / 4] << 8) + g_moby_l18_table);
        if (linked[0xBC] == 2) {
            if (((View *)moby)->b[0x43] != 2)
                anim_start_blended_pal(moby, 2, 0, 10);
            moby_set_state(moby, RECEIVER_BOT_MOVES, RECEIVER_BOT_STEPS_OUT);
        }
        break;
    }
    case 13:
        if (((u8 *)((((View *)vars)->i[0x3B4 / 4] << 8) + g_moby_l18_table))[0xBC] == 3) {
            u8 *link = ((View *)moby)->p[0x24 / 4];

            ((View *)moby)->b[0x30] = ((View *)vars)->b[0x3E0];
            ((View *)moby)->i[0x98 / 4] = *(s32 *)(link + 0x10);
            ((View *)moby)->uh[0x34 / 2] |= 0x1000;
            ((View *)moby)->f[0x2C / 4] = *(float *)(link + 0x24);
            ((View *)vars)->h[0x392 / 2] = 0;
            if (((View *)moby)->h[0xAA / 2] == 0xED4 /* moby class 3796 */)
                ((View *)vars)->f[0x100 / 4] = 1.0f;
            if (((View *)moby)->h[0xAA / 2] == MOBY_CLASS_RECEIVER_BOT)
                ((View *)vars)->f[0x100 / 4] = 1.10000002f;
            moby_set_state(moby, RECEIVER_BOT_STANDS, RECEIVER_BOT_SLEEPS);
        }
        break;
    case 14: {
        u8 *link = ((View *)moby)->p[0x24 / 4];

        ((View *)moby)->b[0x23] = 0x80;
        if (*(float *)(link + 0x24) <= ((View *)moby)->f[0x2C / 4]) {
            ((View *)moby)->b[0x30] = ((View *)vars)->b[0x3E0];
            ((View *)moby)->i[0x98 / 4] = *(s32 *)(link + 0x10);
            ((View *)moby)->uh[0x34 / 2] |= 0x1000;
            ((View *)moby)->f[0x2C / 4] = *(float *)(link + 0x24);
            if (((View *)moby)->h[0xAA / 2] == 0xED4 /* moby class 3796 */)
                ((View *)vars)->f[0x100 / 4] = 1.0f;
            if (((View *)moby)->h[0xAA / 2] == MOBY_CLASS_RECEIVER_BOT)
                ((View *)vars)->f[0x100 / 4] = 1.10000002f;
            if (((View *)vars)->b[0x3E8] != 0) {
                if (((View *)moby)->b[0x43] != 13)
                    anim_start_blended_pal(moby, 13, 0, 10);
                moby_set_state(moby, 0, RECEIVER_BOT_LIES);
            } else {
                ((View *)vars)->h[0x392 / 2] = 0;
                moby_set_state(moby, RECEIVER_BOT_STANDS, RECEIVER_BOT_SLEEPS);
            }
        }
        break;
    }
    case 7: {
        s32 effect_index;
        float saved_rot;
        float blend;

        TryClaimNotice(6, 0, 20);
        if (flag_set_second_pending(moby) != 0)
            snd_play_from_class_bank(6, 0, moby, MOBY_CLASS_RECEIVER_BOT);
        if (((View *)vars)->i[0x3F0 / 4] != -1) {
            VoicePoolRow *effect = VOICE_ROW(((View *)vars)->i[0x3F0 / 4]);
            if ((u8 *)effect->voice.moby == moby && effect->voice.state != VOICE_FREE)
                goto have;
        }
        ((View *)vars)->i[0x3F0 / 4] = snd_play_from_class_bank(9, 4, moby, MOBY_CLASS_RECEIVER_BOT);
    have:
        gfx_update_color_fade_pal(moby, vars + 0x50);
        math_approach_target_with_direction_mode(&moby->rot[2],
                      fast_arc_tan(g_hero.motion.pos[0] - ((View *)moby)->f[0x10 / 4],
                                    g_hero.motion.pos[1] - ((View *)moby)->f[0x14 / 4]),
                      vars + 0x1B4, 0, ((View *)vars)->f[0x114 / 4], ((View *)vars)->f[0x118 / 4], ((View *)vars)->f[0x11C / 4]);
        g_door_trigger_flags[1] = 1;
        qcopy(camera_pos, g_camera_l18_position);
        g_hero.invulnerable_frames = 5;
        g_hero.move_lock_timer = 8;
        if (FastDecTimer(vars + 0x396) != 0) {
            level_store_value_pair_pal(0, ref_PAL_L18_0042DC68_00);
            ((View *)vars)->uh[0x3BC / 2] = ((s32)((View *)vars)->h[0x3BE / 2] * 5 + 2) / 6;
            saved_rot = ((View *)moby)->f[0xF8 / 4];
            if (g_hero.vehicle_mode == 4) {
                if (g_current_map_index == 0x14)
                    g_hero_frame_flag[0] = 1;
                hero_detach_from_object_pal(1);
            }
            moby_reset_color_grey(moby);
            ((View *)moby)->b[0xBC] = 1;
            ((View *)vars)->i[0x13C / 4] = -1;
            ((View *)vars)->h[0x392 / 2] = 25;
            FastMemSet(g_receiver_flag_buffer, 0, 0x50);
            hero_attach_to_object_pal(4, 0x8D, moby);
            g_hero.motion.rot[2] = saved_rot;
            ((View *)moby)->f[0xF8 / 4] = saved_rot;
            g_door_trigger_flags[1] = 0;
            if (g_current_map_index == 0x13) {
                if (((View *)g_subtitle_history)->uh[0x504 / 2] == 0)
                    subtitle_request_voice_line_pal(0xA14, 0x6B);
                else
                    ((View *)g_subtitle_history)->uh[0x504 / 2] = 0xFFFF;
            }
            g_hero_frozen_flag = 0;
            moby_set_state(moby, RECEIVER_BOT_UNDER_CONTROL, RECEIVER_BOT_IS_CONTROLLED);
            effect_index = ((View *)vars)->i[0x3F0 / 4];
            if (effect_index != -1) {
                VoicePoolRow *effect = VOICE_ROW(effect_index);
                if ((u8 *)effect->voice.moby == moby && effect->voice.state != VOICE_FREE)
                    snd_stop_voice(effect_index);
            }
            ((View *)vars)->i[0x3F0 / 4] = -1;
        }
        blend = 1.0f - IntToFloat(((View *)vars)->h[0x396 / 2]) / (float)(((s32)g_receiver_targeting_frames * 5 + 2) / 6);
        if (blend > 1.0f)
            blend = 1.0f;
        else if (blend < 0.0f)
            blend = 0.0f;
        FastVecSub(temp_vec, g_hero.motion.pos, moby->position);
        *(QuadBlock *)offset_vec = *(QuadBlock *)temp_vec;
        offset_vec[2] = 0.0f;
        vec_scale_to_length(offset_vec, offset_vec, g_receiver_targeting_distance);
        add_vectors(temp_vec, offset_vec, moby->position);
        offset_vec[2] += g_receiver_offset_height;
        FastVecSub(temp_vec, camera_pos, offset_vec);
        *(QuadBlock *)dir_vec = *(QuadBlock *)temp_vec;
        vec_scale_to_length(dir_vec, dir_vec, ((View *)vars)->f[0x3B8 / 4] * IntToFloat(((View *)vars)->h[0x396 / 2]));
        add_vectors(temp_vec, dir_vec, offset_vec);
        angles[2] = fast_arc_tan(((View *)moby)->f[0x10 / 4] - dir_vec[0], ((View *)moby)->f[0x14 / 4] - dir_vec[1]);
        angles[1] = -fast_arc_tan(vec_distance_xy(dir_vec, moby->position), ((View *)moby)->f[0x18 / 4] - dir_vec[2]);
        angles[0] = g_receiver_sway_angle * (FastSin(math_wrap_angle_to_pi(blend * 6.28318548f)) * 0.0174532942f);
        object_copy_vector_to_selected(dir_vec);
        cam_set_state_rotation(angles);
        if (((View *)moby)->b[0x95] == 8)
            cam_set_mode_state(1);
        break;
    }
    case 8:
        TryClaimNotice(6, 0, 20);
        if ((g_hero.vehicle_mode != 4 || g_hero.moby != moby) && ((View *)vars)->h[0x392 / 2] == 0) {
            if (g_hero.vehicle_mode != 4)
                level_store_value_pair_pal(0, 0);
            g_hero_frozen_flag = 0;
            ((View *)vars)->i[0x13C / 4] = ((View *)vars)->i[0x384 / 4];
            ((View *)vars)->i[0x37C / 4] = ((View *)vars)->i[0x360 / 4];
            ((View *)vars)->i[0x38C / 4] = -1;
            ((View *)moby)->b[0xBC] = 0;
            moby_set_controller_speed_limits(moby, ((View *)vars)->f[0x3C4 / 4] * 0.00040000002f, ((View *)vars)->f[0x3C0 / 4] * 0.020000001f,
                          ((View *)vars)->f[0x3D4 / 4] * 6.981318e-06f, ((View *)vars)->f[0x3D0 / 4] * 0.0003490659f);
            ((View *)moby)->uh[0x34 / 2] &= 0xFFBE;
            enemy_kind = enemy_get_kind_index(moby);
            SpawnExplosionEffects_pal(moby, g_explosion_effect_desc, 0, 2.0f, (float)((View *)vars)->b[0x35], 5, 2, 9, 6.0f, 4.0f, 9.0f, 1.10000002f,
                          enemy_kind, 0.0f, 1, 1, -2, 0, 0x850001);
            moby_set_state(moby, RECEIVER_BOT_GOES, -1);
        }
        break;
    }

    switch (((View *)moby)->b[0x20]) {
    case 1:
        moby_step_at_own_position_factor_pal(moby, fast_arc_tan(((View *)vars)->f[0x220 / 4] - ((View *)moby)->f[0x10 / 4],
                                        ((View *)vars)->f[0x224 / 4] - ((View *)moby)->f[0x14 / 4]));
        break;
    case 2:
        moby_step_at_own_position_pal(moby);
        if (((View *)vars)->h[0x392 / 2] == 0) {
            ((View *)vars)->h[0x392 / 2] = ((s32)g_receiver_timer_reset * 5 + 2) / 6;
            moby_start_or_forward_anim_pal(moby, 2, 0, 10.0f);
            moby_set_state(moby, RECEIVER_BOT_MOVES, -1);
        }
        break;
    case 3:
        math_approach_target_with_direction_mode(&moby->rot[2],
                      fast_arc_tan(g_hero.motion.pos[0] - ((View *)moby)->f[0x10 / 4],
                                    g_hero.motion.pos[1] - ((View *)moby)->f[0x14 / 4]),
                      vars + 0x1B4, 0, ((View *)vars)->f[0x114 / 4], ((View *)vars)->f[0x118 / 4], ((View *)vars)->f[0x11C / 4]);
        if (((View *)moby)->b[0x60] & 2) {
            moby_start_or_forward_anim_pal(moby, 2, 0, 10.0f);
            moby_set_state(moby, RECEIVER_BOT_MOVES, -1);
        }
        break;
    case 4:
        receiver_bot_move_toward_target_pal(moby);
        break;
    case 5:
        if (hero_adjust_jump_speed_to_target_pal(moby, 7.0f, 32.0f, 37.0f) != 0) {
            if (point_in_path_xy_by_id(moby->position, ((View *)vars)->i[0x380 / 4], 0) != 0) {
                ((View *)vars)->h[0x392 / 2] = 0;
                moby_set_state(moby, 0, RECEIVER_BOT_JUMPS);
            } else {
                s32 anim_index;

                moby_start_or_forward_anim_pal(moby, 2, 0, 10.0f);
                anim_index = ((View *)vars)->i[0x370 / 4];
                if (anim_index != -1) {
                    moby_set_path(moby, anim_index, -1);
                    moby_set_state(moby, RECEIVER_BOT_MOVES, RECEIVER_BOT_COMES);
                } else {
                    if (((View *)vars)->i[0x374 / 4] != -1)
                        moby_set_path(moby, ((View *)vars)->i[0x374 / 4], -1);
                    else
                        ((View *)vars)->i[0x38C / 4] = -1;
                    moby_set_state(moby, RECEIVER_BOT_MOVES, RECEIVER_BOT_FIGHTS);
                }
            }
        }
        break;
    case 6:
        shooter_update_ranged_attack_pal(moby);
        break;
    case 12:
        enemy_kind = enemy_get_kind_index(moby);
        SpawnExplosionEffects_pal(moby, g_explosion_effect_desc, 0, 0.0f, 0.0f, 10, 3, 16, 4.0f, 2.0f, 9.0f, 1.0f,
                      enemy_kind, 15.0f, 1, 1, -1, 0, 0x810001);
    case 11: {
        u16 slot_bits;
        u8 *unused_ptr;
        u8 state_flags;

        moby_release_shared_resource(moby);
        slot_bits = ((View *)moby)->uh[0xB2 / 2];
        if (slot_bits & 1) {
            u8 *slot_flags = g_moby_nibble_table + (((s16)slot_bits >> 1) + (g_current_map_index << 10));
            if (((*slot_flags >> 4) & 7) != 7)
                *slot_flags += 0x10;
        } else {
            u8 *slot_flags = g_moby_nibble_table + (((s16)slot_bits >> 1) + (g_current_map_index << 10));
            if ((*slot_flags & 7) != 7)
                *slot_flags += 1;
        }
        g_trigger_flag_tables[1][((View *)moby)->h[0xB2 / 2]] = ((View *)moby)->b[0xB0] + 2;
        if (((View *)moby)->b[0xB0] == 0xFF || (!(g_map_flags_table[((View *)moby)->b[0xB0]] & 0x80) && (g_moby_group_flags[((View *)moby)->b[0xB0] + (g_current_map_index << 4)] & 0x80)))
            g_trigger_l18_flags[1][((View *)moby)->h[0xB2 / 2]] = ((View *)moby)->b[0xB0] + 2;
        state_flags = ((View *)vars)->b[0x3B1];
        if (state_flags != 0 && state_flags != 0xFE
            && (((View *)moby)->b[0xB0] == 0xFF || !(g_moby_group_flags[((View *)moby)->b[0xB0] + (g_current_map_index << 4)] & 0x80))) {
            moby_wake_linked_enemy_pal(moby);
        } else {
            DeleteMoby(moby);
            return;
        }
        break;
    }
    }
    enemy_tick_timers_pal(moby);
}
