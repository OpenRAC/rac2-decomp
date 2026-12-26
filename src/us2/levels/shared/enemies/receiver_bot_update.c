#include "include_asm.h"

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
extern u16 g_receiver_timer_reset __attribute__((sda));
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
extern s32 subtitle_request_voice_line_us2(s32, s32);
extern void level_store_value_pair_us2(s32, void *);
extern void DeleteMoby(void *);
extern void SetDeathBits_us2(void *, s32, s32);
extern void anim_start_blended(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 math_random_int_range(s32, s32);
extern float math_approach_target_with_direction_mode(void *out, float, void *in, s32, float, float, float);
extern void gfx_update_color_fade(void *, void *);
extern float math_wrap_angle_to_pi(float);
extern void SpawnExplosionEffects(void *, void *, void *, float, float, s32, s32, s32, float, float,
                          float, float, s32, float, s32, s32, s32, s32, s32);
extern s32 moby_is_in_selected_zone(void *);
extern int TryClaimNotice(s32, s32, s32);
extern s32 moby_dispatch_action_by_kind(void *, void *);
extern s32 flag_set_second_pending(void *);
extern s32 moby_step_at_own_position(void *);
extern int moby_step_at_own_position_factor(void *, float);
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
extern s32 hero_adjust_jump_speed_to_target(void *, float, float, float);
extern void hero_attach_to_object(s32, s32, void *);
extern void hero_detach_from_object_us2(s32);
extern s32 point_in_path_xy_by_id(void *, s32, s32);
extern float path_find_best_point_by_id(void *, void *, void *, s32, float);
extern s32 hud_draw_timer_bar(void);
extern void moby_reset_color_grey(void *);
extern s32 shooter_is_enemy_alive(void *);
extern s32 moby_is_target_in_sight(void *, void *);
extern void moby_start_or_forward_anim(void *, s32, s32, float);
extern void moby_release_shared_resource(void *);
extern void moby_acquire_shared_resource(void *);
extern s32 moby_set_path(void *, s32, s32);
extern void moby_wake_linked_enemy(void *);
extern void shooter_flag_group(void *, s32);
extern void receiver_bot_update_targeting_us2(void *);
extern void enemy_tick_timers(void *);
extern s32 enemy_get_kind_index(void *);
extern int shooter_update_ranged_attack(void *);
extern void receiver_bot_move_toward_target(void *);

/* Runs every frame for the Receiver Bot style enemy: watches the player, picks its next move, handles being grabbed and carried, then hands over to the shared tick (USA v2.00 copy). */
void receiver_bot_update_us2(Moby *moby) {
    float ref[4] __attribute__((aligned(16)));
    float a[4] __attribute__((aligned(16)));
    float ang[4] __attribute__((aligned(16)));
    float b[4] __attribute__((aligned(16)));
    float c[4] __attribute__((aligned(16)));
    u8 *v;
    s32 sel;

    if (moby_is_in_selected_zone(moby->position) == 0)
        return;
    v = ((View *)moby)->p[0x68 / 4];
    receiver_bot_update_targeting_us2(moby);
    switch (((View *)moby)->b[0x95]) {
    case 1:
        if (((View *)moby)->b[0x42] == 0xD)
            ((View *)moby)->i[0x48 / 4] = 0;
        break;
    case 2:
        if (!(((View *)v)->b[0x399] & 1) && (((View *)v)->i[0x234 / 4] == 1 || ((View *)v)->h[0x390 / 2] != 0)
            && (shooter_is_enemy_alive(*(void **)(v + 0x230)) == 0
                || moby_is_target_in_sight(moby, *(void **)(v + 0x230)) != 0)) {
            shooter_flag_group(moby, ((View *)moby)->b[0x21]);
            ((View *)v)->i[0x37C / 4] = ((View *)v)->i[0x364 / 4];
            ((View *)v)->i[0x13C / 4] = ((View *)v)->i[0x384 / 4];
            ((View *)v)->h[0x392 / 2] = ((View *)v)->b[0x398];
            if (((View *)v)->i[0x368 / 4] != -1
                && (((View *)v)->i[0x3A4 / 4] == -1 || coll_point_inside_region(v + 0x220, ((View *)v)->i[0x3A4 / 4]) == 0)) {
                if (**(s32 **)(v + 0x3A8) == 0 && **(s32 **)(v + 0x3AC) < g_receiver_delay_limit) {
                    **(s32 **)(v + 0x3A8) = math_random_int_range(g_receiver_delay_min, g_receiver_delay_max);
                    moby_acquire_shared_resource(moby);
                    moby_set_state(moby, RECEIVER_BOT_TURNS, RECEIVER_BOT_JUMPS);
                }
            } else {
                moby_set_path(moby, ((View *)v)->i[0x370 / 4], -1);
                moby_set_state(moby, RECEIVER_BOT_TURNS, RECEIVER_BOT_WAKES);
            }
        }
        break;
    case 3:
        if (((View *)v)->h[0x392 / 2] == 0) {
            moby_start_or_forward_anim(moby, 3, 0, 5.0f);
            if (((View *)v)->i[0x370 / 4] != -1) {
                moby_set_state(moby, RECEIVER_BOT_NOTICES, RECEIVER_BOT_COMES);
            } else {
                moby_set_path(moby, ((View *)v)->i[0x374 / 4], -1);
                ((View *)v)->h[0x390 / 2] = math_random_int_range(g_enemy_timer_min, g_enemy_timer_max);
                moby_set_state(moby, RECEIVER_BOT_NOTICES, RECEIVER_BOT_FIGHTS);
            }
        }
        break;
    case 4:
        if (((View *)v)->h[0x392 / 2] == 0) {
            ((View *)moby)->b[0x31] = 1;
            ((View *)moby)->uh[0x34 / 2] &= ~1;
            path_find_best_point_by_id(ref, moby->position, &g_hero.motion, ((View *)v)->i[0x368 / 4], 0.0f);
            moby_start_or_forward_anim(moby, 6, 0, 5.0f);
            moby_aim_move_record_at_target(moby, ref, g_receiver_aim_move_speed * 0.0166666675f, g_receiver_aim_turn_rate * 0.000277777785f);
            moby_set_state(moby, RECEIVER_BOT_IN_JUMP, RECEIVER_BOT_ENDS);
        }
        break;
    case 5:
        if (((View *)v)->i[0x234 / 4] == 1 && ((View *)v)->h[0x390 / 2] == 0)
            ((View *)v)->h[0x390 / 2] = math_random_int_range(g_enemy_timer_min, g_enemy_timer_max);
        break;
    case 6:
        if ((((View *)v)->i[0x234 / 4] != 1 && ((View *)v)->h[0x390 / 2] == 0)
            || (((View *)v)->b[0x3B2] != 0 && ((View *)v)->b[0x3B3] == 0)
            || (((View *)v)->b[0x3B3] != 0 && (((View *)v)->p[0x230 / 4])[0xBC] == 0)) {
            ((View *)v)->h[0x390 / 2] = 0;
            moby_start_or_forward_anim(moby, (func_001163B0() & 1) | 4, 0, 10.0f);
            moby_set_state(moby, RECEIVER_BOT_STANDS, RECEIVER_BOT_SLEEPS);
        } else if (((View *)v)->b[0x3B0] == 0 && ((View *)v)->i[0x368 / 4] != -1 && ((View *)v)->i[0x3A4 / 4] != -1
                   && coll_point_inside_region(v + 0x220, ((View *)v)->i[0x3A4 / 4]) == 0
                   && **(s32 **)(v + 0x3A8) == 0 && **(s32 **)(v + 0x3AC) < g_receiver_delay_limit) {
            **(s32 **)(v + 0x3A8) = math_random_int_range(g_receiver_delay_min, g_receiver_delay_max);
            moby_acquire_shared_resource(moby);
            moby_set_state(moby, 0, RECEIVER_BOT_JUMPS);
        }
        break;
    case 9: {
        s32 r = moby_dispatch_action_by_kind(moby, v + 0x50);

        if (r & 1) {
            SetDeathBits_us2(moby, 0, 3);
            moby_set_state(moby, RECEIVER_BOT_EXPLODES, -1);
        } else if (r & 2) {
            ((View *)v)->h[0x390 / 2] = math_random_int_range(g_enemy_timer_min, g_enemy_timer_max);
            shooter_flag_group(moby, ((View *)moby)->b[0x21]);
            if (((View *)moby)->b[0xBC] == 1) {
                moby_start_or_forward_anim(moby, 13, 0, 10.0f);
                moby_set_state(moby, RECEIVER_BOT_UNDER_CONTROL, RECEIVER_BOT_IS_CONTROLLED);
            } else {
                moby_start_or_forward_anim(moby, (func_001163B0() & 1) | 4, 0, 10.0f);
                moby_set_state(moby, RECEIVER_BOT_MOVES, RECEIVER_BOT_FIGHTS);
            }
        }
        break;
    }
    case 11: {
        s32 idx;
        u8 *m;

        ((View *)v)->f[0x100 / 4] = 0.699999988f;
        idx = ((View *)v)->i[0x3B4 / 4];
        if (idx != -1 && (m = (u8 *)((idx << 8) + g_moby_l18_table), *(s16 *)(m + 0xAA) == 0x114D)
            && m[0x20] != 0xFE && m[0x20] != 0xFD) {
            if (m[0xBC] == 0) {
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
        u8 *m;

        *(QuadBlock *)moby->position = *(QuadBlock *)((u8 *)((((View *)v)->i[0x3B4 / 4] << 8) + g_moby_l18_table) + 0x10);
        m = (u8 *)((((View *)v)->i[0x3B4 / 4] << 8) + g_moby_l18_table);
        if (m[0xBC] == 2) {
            if (((View *)moby)->b[0x43] != 2)
                anim_start_blended(moby, 2, 0, 10);
            moby_set_state(moby, RECEIVER_BOT_MOVES, RECEIVER_BOT_STEPS_OUT);
        }
        break;
    }
    case 13:
        if (((u8 *)((((View *)v)->i[0x3B4 / 4] << 8) + g_moby_l18_table))[0xBC] == 3) {
            u8 *t = ((View *)moby)->p[0x24 / 4];

            ((View *)moby)->b[0x30] = ((View *)v)->b[0x3E0];
            ((View *)moby)->i[0x98 / 4] = *(s32 *)(t + 0x10);
            ((View *)moby)->uh[0x34 / 2] |= 0x1000;
            ((View *)moby)->f[0x2C / 4] = *(float *)(t + 0x24);
            ((View *)v)->h[0x392 / 2] = 0;
            if (((View *)moby)->h[0xAA / 2] == 0xED4)
                ((View *)v)->f[0x100 / 4] = 1.0f;
            if (((View *)moby)->h[0xAA / 2] == 0xEE1)
                ((View *)v)->f[0x100 / 4] = 1.10000002f;
            moby_set_state(moby, RECEIVER_BOT_STANDS, RECEIVER_BOT_SLEEPS);
        }
        break;
    case 14: {
        u8 *t = ((View *)moby)->p[0x24 / 4];

        ((View *)moby)->b[0x23] = 0x80;
        if (*(float *)(t + 0x24) <= ((View *)moby)->f[0x2C / 4]) {
            ((View *)moby)->b[0x30] = ((View *)v)->b[0x3E0];
            ((View *)moby)->i[0x98 / 4] = *(s32 *)(t + 0x10);
            ((View *)moby)->uh[0x34 / 2] |= 0x1000;
            ((View *)moby)->f[0x2C / 4] = *(float *)(t + 0x24);
            if (((View *)moby)->h[0xAA / 2] == 0xED4)
                ((View *)v)->f[0x100 / 4] = 1.0f;
            if (((View *)moby)->h[0xAA / 2] == 0xEE1)
                ((View *)v)->f[0x100 / 4] = 1.10000002f;
            if (((View *)v)->b[0x3E8] != 0) {
                if (((View *)moby)->b[0x43] != 13)
                    anim_start_blended(moby, 13, 0, 10);
                moby_set_state(moby, 0, RECEIVER_BOT_LIES);
            } else {
                ((View *)v)->h[0x392 / 2] = 0;
                moby_set_state(moby, RECEIVER_BOT_STANDS, RECEIVER_BOT_SLEEPS);
            }
        }
        break;
    }
    case 7: {
        s32 h;
        float f;
        float t;

        TryClaimNotice(6, 0, 20);
        if (flag_set_second_pending(moby) != 0)
            snd_play_from_class_bank(6, 0, moby, 0xEE1);
        if (((View *)v)->i[0x3F0 / 4] != -1) {
            VoicePoolRow *e = VOICE_ROW(((View *)v)->i[0x3F0 / 4]);
            if ((u8 *)e->voice.moby == moby && e->voice.state != VOICE_FREE)
                goto have;
        }
        ((View *)v)->i[0x3F0 / 4] = snd_play_from_class_bank(9, 4, moby, 0xEE1);
    have:
        gfx_update_color_fade(moby, v + 0x50);
        math_approach_target_with_direction_mode(&moby->rot[2],
                      fast_arc_tan(g_hero.motion.pos[0] - ((View *)moby)->f[0x10 / 4],
                                    g_hero.motion.pos[1] - ((View *)moby)->f[0x14 / 4]),
                      v + 0x1B4, 0, ((View *)v)->f[0x114 / 4], ((View *)v)->f[0x118 / 4], ((View *)v)->f[0x11C / 4]);
        g_door_trigger_flags[1] = 1;
        qcopy(ref, g_camera_l18_position);
        g_hero.invulnerable_frames = 5;
        g_hero.move_lock_timer = 10;
        if (FastDecTimer(v + 0x396) != 0) {
            level_store_value_pair_us2(0, hud_draw_timer_bar);
            ((View *)v)->uh[0x3BC / 2] = ((View *)v)->uh[0x3BE / 2];
            f = ((View *)moby)->f[0xF8 / 4];
            if (g_hero.vehicle_mode == 4) {
                if (g_current_map_index == 0x14)
                    g_hero_frame_flag[0] = 1;
                hero_detach_from_object_us2(1);
            }
            moby_reset_color_grey(moby);
            ((View *)moby)->b[0xBC] = 1;
            ((View *)v)->i[0x13C / 4] = -1;
            ((View *)v)->h[0x392 / 2] = 30;
            FastMemSet(g_receiver_flag_buffer, 0, 0x50);
            hero_attach_to_object(4, 0x8D, moby);
            g_hero.motion.rot[2] = f;
            ((View *)moby)->f[0xF8 / 4] = f;
            g_door_trigger_flags[1] = 0;
            if (g_current_map_index == 0x13) {
                if (((View *)g_subtitle_history)->uh[0x504 / 2] == 0)
                    subtitle_request_voice_line_us2(0xA14, 0x6B);
                else
                    ((View *)g_subtitle_history)->uh[0x504 / 2] = 0xFFFF;
            }
            g_hero_frozen_flag = 0;
            moby_set_state(moby, RECEIVER_BOT_UNDER_CONTROL, RECEIVER_BOT_IS_CONTROLLED);
            h = ((View *)v)->i[0x3F0 / 4];
            if (h != -1) {
                VoicePoolRow *e = VOICE_ROW(h);
                if ((u8 *)e->voice.moby == moby && e->voice.state != VOICE_FREE)
                    snd_stop_voice(h);
            }
            ((View *)v)->i[0x3F0 / 4] = -1;
        }
        t = 1.0f - IntToFloat(((View *)v)->h[0x396 / 2]) / (float)g_receiver_targeting_frames;
        if (t > 1.0f)
            t = 1.0f;
        else if (t < 0.0f)
            t = 0.0f;
        FastVecSub(c, g_hero.motion.pos, moby->position);
        *(QuadBlock *)b = *(QuadBlock *)c;
        b[2] = 0.0f;
        vec_scale_to_length(b, b, g_receiver_targeting_distance);
        add_vectors(c, b, moby->position);
        b[2] += g_receiver_offset_height;
        FastVecSub(c, ref, b);
        *(QuadBlock *)a = *(QuadBlock *)c;
        vec_scale_to_length(a, a, ((View *)v)->f[0x3B8 / 4] * IntToFloat(((View *)v)->h[0x396 / 2]));
        add_vectors(c, a, b);
        ang[2] = fast_arc_tan(((View *)moby)->f[0x10 / 4] - a[0], ((View *)moby)->f[0x14 / 4] - a[1]);
        ang[1] = -fast_arc_tan(vec_distance_xy(a, moby->position), ((View *)moby)->f[0x18 / 4] - a[2]);
        ang[0] = g_receiver_sway_angle * (FastSin(math_wrap_angle_to_pi(t * 6.28318548f)) * 0.0174532942f);
        object_copy_vector_to_selected(a);
        cam_set_state_rotation(ang);
        if (((View *)moby)->b[0x95] == 8)
            cam_set_mode_state(1);
        break;
    }
    case 8:
        TryClaimNotice(6, 0, 20);
        if ((g_hero.vehicle_mode != 4 || g_hero.moby != moby) && ((View *)v)->h[0x392 / 2] == 0) {
            if (g_hero.vehicle_mode != 4)
                level_store_value_pair_us2(0, 0);
            g_hero_frozen_flag = 0;
            ((View *)v)->i[0x13C / 4] = ((View *)v)->i[0x384 / 4];
            ((View *)v)->i[0x37C / 4] = ((View *)v)->i[0x360 / 4];
            ((View *)v)->i[0x38C / 4] = -1;
            ((View *)moby)->b[0xBC] = 0;
            moby_set_controller_speed_limits(moby, ((View *)v)->f[0x3C4 / 4] * 0.000277777785f, ((View *)v)->f[0x3C0 / 4] * 0.0166666675f,
                          ((View *)v)->f[0x3D4 / 4] * 4.84813745e-06f, ((View *)v)->f[0x3D0 / 4] * 0.000290888245f);
            ((View *)moby)->uh[0x34 / 2] &= 0xFFBE;
            sel = enemy_get_kind_index(moby);
            SpawnExplosionEffects(moby, g_explosion_effect_desc, 0, 2.0f, (float)((View *)v)->b[0x35], 5, 2, 9, 6.0f, 4.0f, 9.0f, 1.10000002f,
                          sel, 0.0f, 1, 1, -2, 0, 0x850001);
            moby_set_state(moby, RECEIVER_BOT_GOES, -1);
        }
        break;
    }

    switch (((View *)moby)->b[0x20]) {
    case 1:
        moby_step_at_own_position_factor(moby, fast_arc_tan(((View *)v)->f[0x220 / 4] - ((View *)moby)->f[0x10 / 4],
                                        ((View *)v)->f[0x224 / 4] - ((View *)moby)->f[0x14 / 4]));
        break;
    case 2:
        moby_step_at_own_position(moby);
        if (((View *)v)->h[0x392 / 2] == 0) {
            ((View *)v)->h[0x392 / 2] = g_receiver_timer_reset;
            moby_start_or_forward_anim(moby, 2, 0, 10.0f);
            moby_set_state(moby, RECEIVER_BOT_MOVES, -1);
        }
        break;
    case 3:
        math_approach_target_with_direction_mode(&moby->rot[2],
                      fast_arc_tan(g_hero.motion.pos[0] - ((View *)moby)->f[0x10 / 4],
                                    g_hero.motion.pos[1] - ((View *)moby)->f[0x14 / 4]),
                      v + 0x1B4, 0, ((View *)v)->f[0x114 / 4], ((View *)v)->f[0x118 / 4], ((View *)v)->f[0x11C / 4]);
        if (((View *)moby)->b[0x60] & 2) {
            moby_start_or_forward_anim(moby, 2, 0, 10.0f);
            moby_set_state(moby, RECEIVER_BOT_MOVES, -1);
        }
        break;
    case 4:
        receiver_bot_move_toward_target(moby);
        break;
    case 5:
        if (hero_adjust_jump_speed_to_target(moby, 7.0f, 32.0f, 37.0f) != 0) {
            if (point_in_path_xy_by_id(moby->position, ((View *)v)->i[0x380 / 4], 0) != 0) {
                ((View *)v)->h[0x392 / 2] = 0;
                moby_set_state(moby, 0, RECEIVER_BOT_JUMPS);
            } else {
                s32 n;

                moby_start_or_forward_anim(moby, 2, 0, 10.0f);
                n = ((View *)v)->i[0x370 / 4];
                if (n != -1) {
                    moby_set_path(moby, n, -1);
                    moby_set_state(moby, RECEIVER_BOT_MOVES, RECEIVER_BOT_COMES);
                } else {
                    if (((View *)v)->i[0x374 / 4] != -1)
                        moby_set_path(moby, ((View *)v)->i[0x374 / 4], -1);
                    else
                        ((View *)v)->i[0x38C / 4] = -1;
                    moby_set_state(moby, RECEIVER_BOT_MOVES, RECEIVER_BOT_FIGHTS);
                }
            }
        }
        break;
    case 6:
        shooter_update_ranged_attack(moby);
        break;
    case 12:
        sel = enemy_get_kind_index(moby);
        SpawnExplosionEffects(moby, g_explosion_effect_desc, 0, 0.0f, 0.0f, 10, 3, 16, 4.0f, 2.0f, 9.0f, 1.0f,
                      sel, 15.0f, 1, 1, -1, 0, 0x810001);
    case 11: {
        u16 b2;
        u8 *p;
        u8 c;

        moby_release_shared_resource(moby);
        b2 = ((View *)moby)->uh[0xB2 / 2];
        if (b2 & 1) {
            u8 *q = g_moby_nibble_table + (((s16)b2 >> 1) + (g_current_map_index << 10));
            if (((*q >> 4) & 7) != 7)
                *q += 0x10;
        } else {
            u8 *q = g_moby_nibble_table + (((s16)b2 >> 1) + (g_current_map_index << 10));
            if ((*q & 7) != 7)
                *q += 1;
        }
        g_trigger_flag_tables[1][((View *)moby)->h[0xB2 / 2]] = ((View *)moby)->b[0xB0] + 2;
        if (((View *)moby)->b[0xB0] == 0xFF || (!(g_map_flags_table[((View *)moby)->b[0xB0]] & 0x80) && (g_moby_group_flags[((View *)moby)->b[0xB0] + (g_current_map_index << 4)] & 0x80)))
            g_trigger_l18_flags[1][((View *)moby)->h[0xB2 / 2]] = ((View *)moby)->b[0xB0] + 2;
        c = ((View *)v)->b[0x3B1];
        if (c != 0 && c != 0xFE
            && (((View *)moby)->b[0xB0] == 0xFF || !(g_moby_group_flags[((View *)moby)->b[0xB0] + (g_current_map_index << 4)] & 0x80))) {
            moby_wake_linked_enemy(moby);
        } else {
            DeleteMoby(moby);
            return;
        }
        break;
    }
    }
    enemy_tick_timers(moby);
}
