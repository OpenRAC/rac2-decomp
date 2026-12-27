#include "common.h"
#include "structs/camera.h"
#include "pal_units.h"
#include "moby_classes.h"
#include "enums/level.h"
#include "enums/hero_state.h"
#include "structs/moby.h"
#include "enums/hero_anim.h"
#include "structs/hero_idle_fidget.h"


#include "structs/weapon_row.h"
#include "structs/pad.h"
#include "structs/vector.h"
#include "enums/item_id.h"
#include "structs/hero_attack.h"
#include "structs/hero.h"
#define NULL (0)
#define FLD(base, T, off) (((struct { u8 pad[off]; T v; } *)(base))->v)
extern u8 g_option_toggle_b[] MACRO_ADDR;
extern u8 g_item_owned_flags[] MACRO_ADDR;
extern s32 g_current_map_index;
extern f32 g_hero_walk_speed_ranges_l16[][4] MACRO_ADDR;
extern s32 g_hero_animation_id_l16;
extern s32 g_hollow_world_l16;
extern f32 g_death_height_l16;
extern s32 g_notice_owner_l16;
extern s32 g_level_loop_count_l16;
extern s32 g_underwater_tint_default_l16;
extern u8 g_hero_particle_a[16] __attribute__((sda));
extern u8 g_hero_particle_b[16] __attribute__((sda));
extern s32 g_hero_animation_table_l16[2] __attribute__((sda));
extern HeroIdleFidget g_hero_record_table[];
extern HeroEase g_hero_joint_eases_l16[];
extern WeaponRow g_weapon_table_l16[];
extern CameraSystem g_camera_l16;
s32 CollLine(void *, void *, s32, void *, s32);
s32 coll_test_point(void *, s32, void *, f32);
s32 fast_dec_word_timer(void *);
s32 FastDecTimer(s16 *);
f32 math_fabs(f32);
void FastVecAdd(void *, void *, void *);
void FastVecScale(void *, void *, f32);
f32 FastVecLength(void *);
f32 vec_length_xy(void *);
f32 fast_vec_dist(void *, void *);
f32 vec_distance_xy(void *, void *);
void vec_scale_to_length(void *, void *, f32);
f32 FastCos(f32);
f32 FastSin(f32);
f32 FastAddRotations(f32 a0, f32 a1);
f32 FastDiffRots(f32 a0, f32 a1);
s32 FloatToInt(f32);
int hud_set_slot_contents(s32, s32, void *, void *, void *, s32, s32);
void menu_init_panel_layout_pal(u8 *object);
void weapon_wheel_update_select_pal(s8 *);
s32 weapon_wheel_draw_pal(s8 *);
void anim_start_blended_pal(u8 *object, s32 animation, s32 frame, s32 rate);
s32 math_random_int_range(s32 a0, s32 a1);
f32 math_random_float_range(f32 a0, f32 a1);
f32 ApproachValue(f32 *value, f32 target, f32 step);
void vec_clamp_length(f32 *, f32);
s32 hero_get_weapon_anim_id(s32 arg);
u32 math_return_argument_l00(u32 param_1);
void hero_play_footstep_effect_pal(void);
void hero_play_footstep_sound_dust_pal(s32 kind, s32 side, s32 play_sound, s32 duration);
void hero_clear_tracked_slots(void);
float AdjustHeroAnimationSpeedForTargetFrame(f32 arg0, f32 arg1, f32 arg2, f32 arg3);
void part_emit_hero_dust_and_debris_pal(s32 dust, s32 debris, s32 model);
s32 hero_test_reach_blend(f32 *out, f32 scale, f32 amount);
s32 ProbeLedgeGrab_pal(s8 *, s8 *, s8 *);
s32 hero_slot_item_id(s32 index);
void cancel_hero_item_animation_pal(void);
void hero_record_play_counters_pal(void);
s32 moby_is_class_71(u8 *object);
s32 hero_is_turned_past_angle(f32 x);
s32 math_is_below_plane_within_depth(f32 value);
void hero_resolve_stick_direction(s32, f32);
void hero_refresh_speed_from_timer_pal(void);
s32 hero_play_sound(s32 index, s32 flags);
s32 hero_get_step_offset_from_direction_pal(void);
s32 hero_set_move_state_l16_pal(s32, s32);
void hero_start_move_state_walk_or_run(s32 a0);
s32 hero_try_start_transition_pal(void);
s32 hero_try_start_ledge_move(void);
s32 hero_try_start_transition_pal(void);
s32 ProcessHeroEquippedItemInput_pal(void);
s32 hero_try_start_move_from_buffer_pal(s32 arg0, s32 arg1);
void hero_update_anim_scale_pal(void);
void hero_clear_target_flags(void);
s32 hero_choose_idle_anim_pal(s32 *selected);
void hero_choose_next_move_after_landing_l01_pal(void);
s32 hero_choose_jump_or_roll_move_pal(void);
s32 hero_check_step_ahead_pal(void);
s32 hero_try_start_grab_pal(void);
void UpdateHeroHeldTarget_pal(void);
void hero_update_button_hold_timers_pal(void);
void hero_apply_pending_change_pal(void);
void hero_set_linked_objects_anim_pal(void);
void set_hero_animation_pal(s32 a0, s32 a1, f32 f12);
void hero_clear_queued_anim(void);
void hero_set_anim_mode_pal(s32 value);
f32 hero_solve_fall_collision_time(f32 time, f32 acceleration, f32 height);
void hero_set_level_clock_and_bytes(s16, u8, u8, u8, f32, f32);
void matrix_mul_vec3(f32 *p, s32 flag, f32 x, f32 y, f32 z);
f32 cam_get_view_space_height(s8 *in);
void cam_set_view_space_height(void *dst, void *src, f32 k);
f32 EvaluateQuantizedHeight(f32 *a0, f32 *a1, s32 *out, f32 scale);
void module_call_table_handler(s32 argument);
void ui_show_meter_l00_pal(s32 argument);
f32 math_compute_falling_step_offset(f32 *a0, f32 *a1, s32 *a2, f32 factor);
f32 weapon_compute_shot_launch_speed(f32 *a, f32 *b, f32 *out, f32 d, f32 e);
void moby_set_flag_bit(u8 *entity, s32 enabled);
s32 PadPressedWithin(u32 mask, s32 arg1, s32 *out);
void *part_spawn_object_relative_particle(s8 *object,void *position,f32 *velocity,s32 *config,s32 flag);
s32 Spline_AdvanceByDistance(void *path, void *out, s32 *index, f32 *offset, s32 wrap, f32 step);
s32 find_nearest_path_point(void *, void *, void *, s32 *, f32 *, s32, f32, f32, f32);
s32 level_get_saved_value(void);
s32 hero_handle_contact_reaction_pal(s32);
s32 nearest_rail_point(s8 *, void **, VecQuad *, void *, void *, s32 *, void *, s32, s32);
extern HeroAttack g_hero_state_params_l16[];
extern void euler_rotation_basis(void *, void *);

/* Decides what the hero does each frame in this level and starts the matching action (PAL). */
void hero_decide_state_snivelak_pal(void) {
    f32 probe_point[4] __attribute__((aligned(16)));
    f32 second_point[4] __attribute__((aligned(16)));
    f32 particle_velocity[4] __attribute__((aligned(16)));
    f32 vec_d[12] __attribute__((aligned(16)));
    s32 idle_anim_slot;
    s32 press_age_65;
    s32 spline_segment;
    f32 segment_distance;
    void *rail_path;
    void *sp54;
    void *sp58;
    s32 rail_wrap;
    s32 apex_frames;
    s32 landing_frames;
    s32 arc_frames;
    s32 jump_press_age;
    s32 sp70;
    Moby *hero_moby;
    s32 previous_state_group;
    s32 previous_substate;
    s32 previous_anim;
    s32 temp_a0_11;
    s32 previous_state;
    s32 pad_buttons;

    hero_moby = g_hero.moby;
    previous_state_group = g_hero.state.control_mode;
    previous_substate = g_hero.state.step;
    previous_anim = hero_moby->next_seq;
    if (hero_handle_contact_reaction_pal(1) != 0) {
        goto end;
    }
    UpdateHeroHeldTarget_pal();
    if (g_hero.health.hp <= 0) {
        if ((g_hero.state.current == HERO_STATE_IDLE) || (g_hero.state.current == HERO_STATE_RUN)) {
            hero_set_move_state_l16_pal(HERO_STATE_DYING, 1);
            goto end;
        }
    }
    if (ProcessHeroEquippedItemInput_pal() != 0 || hero_try_start_transition_pal() != 0) goto end;
    if (((g_pad_state.pressed & PAD_TRIANGLE) || (g_pad_state.pressed_unmasked & PAD_TRIANGLE)) && (g_hero.items[0].switch_lock != 2) && (g_notice_owner_l16 == 0) && (g_option_toggle_b[1] == 0) && (g_level_loop_count_l16 >= 8)) {
        if (((g_hero.item_use_locked == 0) || (g_hero.vehicle_mode == HERO_AS_CLANK) || (g_hero.item_select_unlock_timer != 0))
            && ((g_hero.item_select_blocked == 0) || (g_hero.vehicle_mode == HERO_AS_CLANK) || (FLD(&g_hero, s16, 0x1D2) != 0))) {
            if ((g_hero.vehicle_mode == HERO_AS_RATCHET) || (g_hero.vehicle_mode == HERO_AS_HOLOGUISE)) {
                if (g_hero.quick_swap_tap_window != 0) {
                    g_hero.item_selector_timer = 0x16;
                } else {
                    g_hero.item_selector_timer = 0xC;
                }
                hud_set_slot_contents(0x23, 0, menu_init_panel_layout_pal, weapon_wheel_update_select_pal, weapon_wheel_draw_pal, 0, 0);
                ui_show_meter_l00_pal(0x12C);
                module_call_table_handler(0x96);
            }
        }
    }
    hero_update_button_hold_timers_pal();
    hero_apply_pending_change_pal();
    if (g_hero.motion.pos[2] < g_death_height_l16) {
        if ((g_hero.ground_distance > 2.0f) && (g_hero.vehicle_mode != HERO_AS_GIANT_CLANK) && (g_hero.state.current != HERO_STATE_FATAL_FALL)) {
            hero_set_move_state_l16_pal(HERO_STATE_FATAL_FALL, 1);
            goto end;
        }
    }
    switch (g_hero.state.current) {
    case HERO_STATE_IDLE:
    {
        s32 anim;
        Moby *linked_moby;
        if ((g_pad_state.held & PAD_L1) && (g_hero.item_mode == 0) && (level_get_saved_value() == 0)) {
            hero_set_move_state_l16_pal(HERO_STATE_LOOK, 1);
            break;
        }
        hero_clear_queued_anim();
        if (g_hero.hover_active != 0) {
            hero_set_move_state_l16_pal(HERO_STATE_LEVITATOR, 1);
            break;
        }
        {
        s32 one = 1;
        g_hero.lock_no_strafe = 0;
        if (g_hero.items[3].state == HERO_ITEM_READY) {
            linked_moby = g_hero.items[3].moby;
            if (((unsigned char *)linked_moby != NULL) && (linked_moby->anim_flags & 2) && (linked_moby->next_seq != one)) {
                anim_start_blended_pal(linked_moby, one, 0, 6);
            }
            linked_moby = g_hero.items[3].moby2;
            if (((unsigned char *)linked_moby != NULL) && (linked_moby->anim_flags & 2) && (linked_moby->next_seq != 1)) {
                anim_start_blended_pal(linked_moby, 1, 0, 6);
            }
        }
        }
        if ((g_hero_joint_eases_l16[HERO_JOINT_HEAD].rot.f[2] > DEG(35)) || (g_hero_joint_eases_l16[HERO_JOINT_HEAD].rot.f[1] > DEG(25))) {
            linked_moby = g_hero.items[3].moby;
            if (((unsigned char *)linked_moby != NULL) && (linked_moby->next_seq != 1)) {
                anim_start_blended_pal(linked_moby, 1, 0, 0xA);
            }
            linked_moby = g_hero.items[3].moby2;
            if (((unsigned char *)linked_moby != NULL) && (linked_moby->next_seq != 1)) {
                anim_start_blended_pal(linked_moby, 1, 0, 0xA);
            }
        }
        anim = math_return_argument_l00(hero_moby->next_seq);
        if (anim == hero_get_weapon_anim_id(0)) {
            if (hero_choose_idle_anim_pal(&idle_anim_slot) != 0) {
                HeroIdleFidget *idle;
                g_hero.fidget_cooldown = 0x64;
                g_hero.fidget_index = idle_anim_slot;
                idle = &g_hero_record_table[idle_anim_slot];
                idle->wait_timer = idle->wait * 50.0f;
                if (idle->is_state != 0) {
                    hero_set_move_state_l16_pal(HERO_STATE_FIDGET, 1);
                } else {
                    set_hero_animation_pal(idle->anim, 0, PAL_TO_USA_SPEED(12.0f));
                }
            }
        } else if (g_hero.anim_flags & 2) {
            s32 keep = 0;
            if ((g_hero.item_anim_active != 0) && (g_hero.item_anim_held != 0) && ((g_hero.moby->next_seq == g_hero.item_hold_anim) || ((s32)g_hero.held_item_anim_blend[0] != 0))) {
                keep = 1;
            }
            if (keep == 0) {
                g_hero.item_anim_active = 0;
                if (hero_get_weapon_anim_id(0) == HERO_ANIM_IDLE_HURT) {
                    set_hero_animation_pal(hero_get_weapon_anim_id(0), 0, 15.0f);
                } else {
                    set_hero_animation_pal(hero_get_weapon_anim_id(0), 0, -2.0f);
                }
            }
        }
        if (g_hero.state_timer >= 0x9) {
            Moby *second_linked_moby = g_hero.items[3].moby2;
            if ((second_linked_moby != NULL) && (second_linked_moby->next_seq == 1) && (fast_dec_word_timer(&g_hero.slot3_anim_timer) != 0) && (g_hero_joint_eases_l16[HERO_JOINT_HEAD].rot.f[2] < DEG(32)) && (g_hero_joint_eases_l16[HERO_JOINT_HEAD].rot.f[1] < DEG(20)) && (g_hero.items[3].state == HERO_ITEM_READY)) {
                g_hero.slot3_anim_timer = math_random_int_range(0x5C, 0xE1);
                hero_set_linked_objects_anim_pal();
            }
        }
        if ((g_hero.item_anim_active != 0) && (g_hero.anim_changing == 0) && (g_hero.item_anim_held != 0) && (g_hero.item_near_wall == 0)) {
            s32 slot = hero_slot_item_id(0);
            if (slot != g_hero.item_anim_item_id) {
                cancel_hero_item_animation_pal();
            } else {
                s32 wanted_anim = (&g_weapon_table_l16[g_item_slot_to_record[slot]])->fire_anim;
                if (g_hero.moby->next_seq != wanted_anim) {
                    if ((s32)g_hero.held_item_anim_blend[0] != 0) {
                        g_hero.item_anim_fade = 1;
                    }
                    g_hero.item_hold_anim = wanted_anim;
                    set_hero_animation_pal(wanted_anim, 0, -4.0f);
                }
            }
        }
        hero_resolve_stick_direction(0, 1.0f);
        if ((g_hero.on_slip_ground != 0) && (g_hero.frames_off_ground == 0)) {
            hero_set_move_state_l16_pal(HERO_STATE_SLIP, 1);
            break;
        }
        if ((g_hero.air_frames >= 4) && (g_hero.ground_distance > 0.4f)) {
            if ((g_hero.state.prev != HERO_STATE_PACK_GLIDE) || (g_hero.state_timer >= 0xC)) {
                hero_set_move_state_l16_pal(HERO_STATE_FALL, 1);
            }
            break;
        }
        if (g_hero.move_lock_timer != 0) {
            break;
        }
        {
            s32 ok = 1;
            if ((g_hero.state.prev == HERO_STATE_LOOK) || (g_hero.state.prev == HERO_STATE_LOOK_WITH_WEAPON)) {
                if (g_hero.state_timer <= 3) {
                    ok = 0;
                }
            }
            if (ok && (g_hero.magnet_mode != 1)) {
                if (hero_try_start_move_from_buffer_pal((g_hero.jump_buffer_lockout != 0) ? 1 : 6, 0) != 0) {
                    break;
                }
            }
        }
        if ((g_hero.magnet_mode == 1) && (g_hollow_world_l16 == 0) && (PadPressedWithin(PAD_CROSS, 6, NULL) != 0)) {
            hero_set_move_state_l16_pal(HERO_STATE_MAGNET_JUMP, 1);
            break;
        }
        if ((g_pad_state.held & PAD_R1) && (g_hero.grounded_frames != 0)) {
            if ((g_hero.moby->next_seq != HERO_ANIM_WRENCH_THROW) || (g_hero.anim_frame >= 108.0f)) {
                hero_set_move_state_l16_pal(HERO_STATE_CROUCH, 1);
                break;
            }
        }
        if (g_hero.grind_rail != 0) {
            hero_set_move_state_l16_pal(HERO_STATE_GRIND, 1);
            break;
        }
        {
            s32 go = 1;
            s32 turned;
            if (((g_hero.state.prev == HERO_STATE_LOOK) || (g_hero.state.prev == HERO_STATE_LOOK_WITH_WEAPON)) && (g_hero.state_timer < 0x14) && (g_hero.magnet_mode != 1)) {
                hero_resolve_stick_direction(0, 1.0f);
                if ((FastDiffRots(g_hero.motion.move_yaw, g_camera_l16.rot[2]) > DEG(70)) && (fast_vec_dist(g_hero.motion.pos, g_camera_l16.pos) < 2.5f)) {
                    go = 0;
                }
            }
            turned = hero_is_turned_past_angle(DEG(10));
            if (go == 0) {
                break;
            }
            if ((turned != 0) || (g_hero.stick_magnitude > 0.22f)) {
                s32 side = g_hero.ground_sound_class;
                hero_play_footstep_sound_dust_pal(side, 0, 0, 0x1E);
                hero_play_footstep_sound_dust_pal(side, 1, 0, 0x1E);
                hero_set_move_state_l16_pal(HERO_STATE_RUN, 1);
            }
        }
        break;
    }
    case HERO_STATE_FIDGET:
        if ((g_pad_state.held & PAD_L1) && (g_hero.item_mode == 0) && (level_get_saved_value() == 0)) {
            hero_set_move_state_l16_pal(HERO_STATE_LOOK, 1);
            break;
        }
        if ((g_hero.air_frames != 0) || ((pad_buttons = g_pad_state.held) & PAD_CROSS) || (pad_buttons & 8)) {
            hero_set_move_state_l16_pal(HERO_STATE_FIDGET_END, 1);
            break;
        }
        hero_refresh_speed_from_timer_pal();
        if (g_hero.target_speed > 0.0f) {
            hero_set_move_state_l16_pal(HERO_STATE_FIDGET_END, 1);
            break;
        }
        if (g_hero.anim_flags & 2) {
            hero_clear_target_flags();
            hero_set_move_state_l16_pal(HERO_STATE_IDLE, 1);
        }
        break;
    case HERO_STATE_FIDGET_END:
        if (g_hero.state_timer < 8) {
            break;
        }
        hero_clear_target_flags();
        if (g_hero.air_frames != 0) {
            hero_set_move_state_l16_pal(HERO_STATE_FALL, 1);
            break;
        }
        if (hero_try_start_move_from_buffer_pal(6, 0) != 0) {
            break;
        }
        if (g_pad_state.held & PAD_R1) {
            hero_set_move_state_l16_pal(HERO_STATE_CROUCH, 1);
            break;
        }
        hero_refresh_speed_from_timer_pal();
        if (g_hero.target_speed > 0.0f) {
            hero_set_move_state_l16_pal(HERO_STATE_RUN, 1);
            break;
        }
        hero_set_move_state_l16_pal(HERO_STATE_IDLE, 1);
        break;
    case HERO_STATE_DYING:
    case HERO_STATE_CLANK_DYING:
    case HERO_STATE_GIANT_CLANK_DYING:
    case HERO_STATE_DROWN:
    case HERO_STATE_ELECTRIC_DEATH:
    case HERO_STATE_DYING_UNDERWATER:
        if ((g_hero.anim_flags & 2) || (g_hero.death_anim_held != 0)) {
            if (g_hero.death_hold_timer != 0) {
                g_hero.death_anim_held = 1;
                g_hero.anim_speed = 0;
                FastDecTimer(&g_hero.death_hold_timer);
                return;
            }
            hero_record_play_counters_pal();
            return;
        }
        break;
    case HERO_STATE_LOOK:
    {
        u8 *p;
        s32 ok;
        s32 timed_out;
        s32 anim;
        if ((g_hero.vehicle_mode == HERO_AS_RATCHET) && ((g_hero.item_anim_held == 0) || (g_hero.hide_hero != 0))) {
            if (g_pad_state.held & PAD_R1) {
                set_hero_animation_pal(HERO_ANIM_CROUCH, 0, 7.0f);
            } else {
                s32 weapon_anim = hero_get_weapon_anim_id(1);
                if (g_hero.moby->next_seq != weapon_anim) {
                    set_hero_animation_pal(weapon_anim, 0, 7.0f);
                }
            }
        }
        p = g_hero.items[0].moby;
        ok = 1;
        if ((p != NULL) && (moby_is_class_71(p) != 0)) {
            if (FLD(p, u8, 0x20) != 0) {
                ok = 0;
            }
        }
        timed_out = 0;
        if (g_hero.hide_hero == 0) {
            timed_out = g_hero.state_timer >= 0x1A;
        }
        if ((!(g_pad_state.held & PAD_L1) && ok) || timed_out) {
            if (g_hero.vehicle_mode != HERO_AS_RATCHET) {
                hero_start_move_state_walk_or_run(0);
            } else if (g_pad_state.held & PAD_R1) {
                hero_set_move_state_l16_pal(HERO_STATE_CROUCH, 1);
            } else {
                hero_set_move_state_l16_pal(HERO_STATE_IDLE, 0);
                anim = hero_get_weapon_anim_id(1);
                if (g_hero.moby->next_seq != anim) {
                    set_hero_animation_pal(anim, 0, 7.0f);
                }
            }
        }
        break;
    }
    case HERO_STATE_WAIT_FOR_ITEM_RELEASE_THEN_IDLE:
        if (!(g_pad_state.held & g_hero.items[0].button_mask) && (g_hero.item_release_timer == 0)) {
            if (g_hero.moby->next_seq == HERO_ANIM_ITEM_RELEASE) {
                hero_set_move_state_l16_pal(HERO_STATE_IDLE, 0);
            } else {
                hero_set_move_state_l16_pal(HERO_STATE_IDLE, 1);
            }
        }
        break;
    case HERO_STATE_WRENCH_SLAM:
    {
        HeroAttack *record;
        s32 press_window;
        if (g_hero.state.current == HERO_STATE_WRENCH_SLAM) {
            s32 n = FloatToInt(hero_solve_fall_collision_time(60.0f, 0.052f, -1.0f));
            f32 c00 = g_hero.slam_descending;
            s32 top = 0x1A;
            if (c00 == 0.0f) {
                g_hero.anim_speed = 0.33f;
            } else if ((c00 != 0.0f) && (g_hero.air_frames != 0) && (n != 0) && (((f32)top - g_hero.anim_frame) > 1.0f)) {
                AdjustHeroAnimationSpeedForTargetFrame((f32)top, (f32)n, 0.5f, -1.0f);
                if ((g_hero.ground_distance < 0.7f) && (g_hero.anim_speed < 0.75f)) {
                    g_hero.anim_speed = 0.75f;
                }
            } else if ((g_hero.air_frames == 0) && (g_hero.anim_frame < (f32)top)) {
                g_hero.anim_speed = 2.0f;
            } else {
                g_hero.anim_speed = 1.0f;
            }
        }
        record = &g_hero_state_params_l16[g_hero.attack_record];
        press_window = (FloatToInt(g_hero.anim_frame) - record->buffer_frame) * 2;
        if ((f32)record->jump_frame < g_hero.anim_frame) {
            if (g_hero.anim_changing != 0) {
                break;
            }
            if (PadPressedWithin(PAD_CROSS, press_window, NULL) != 0) {
                if (!(g_pad_state.held & PAD_R1)) {
                    hero_set_move_state_l16_pal(HERO_STATE_JUMP, 1);
                    break;
                }
                if (hero_choose_jump_or_roll_move_pal() != 0) {
                    break;
                }
            }
        }
        if ((g_hero.anim_changing == 0) && ((f32)record->end_frame < g_hero.anim_frame)) {
            hero_set_move_state_l16_pal(HERO_STATE_IDLE, 0);
        }
        break;
    }
    case HERO_STATE_WRENCH_COMBO:
    case HERO_STATE_WRENCH_THROW:
    {
        HeroAttack *record = &g_hero_state_params_l16[g_hero.attack_record];
        s32 press_window = (FloatToInt(g_hero.anim_frame) - record->buffer_frame) * 2;
        u32 st = g_hero.state.current;
        s32 lim;
        f32 h;
        if (st == HERO_STATE_WRENCH_THROW) {
            press_window = 7;
        }
        if ((f32)record->jump_frame < g_hero.anim_frame) {
            if (g_hero.anim_changing != 0) {
                goto tail13;
            }
            if ((st != HERO_STATE_WRENCH_THROW) || (g_hero.magnet_mode != 1)) {
                if (PadPressedWithin(PAD_CROSS, press_window, NULL) != 0) {
                    if (!(g_pad_state.held & PAD_R1)) {
                        hero_set_move_state_l16_pal(HERO_STATE_JUMP, 1);
                        break;
                    }
                    if (hero_choose_jump_or_roll_move_pal() != 0) {
                        break;
                    }
                }
            }
        }
        if (g_hero.anim_changing == 0) {
            if ((g_hero.anim_frame > 34.0f) && (g_hero.stick_magnitude > 0.9f)) {
                hero_set_move_state_l16_pal(HERO_STATE_RUN, 0);
                set_hero_animation_pal(HERO_ANIM_WALK, g_hero_animation_table_l16[g_hero.state.step], 11.0f);
                break;
            }
            if (g_hero.anim_changing == 0) {
                lim = record->end_frame;
                h = g_hero.anim_frame;
                if ((f32)lim < h) {
                    if (g_hero.stick_magnitude > 0.8f) {
                        hero_set_move_state_l16_pal(HERO_STATE_RUN, 1);
                        break;
                    }
                    if ((f32)(lim + 5) < h) {
                        hero_set_move_state_l16_pal(HERO_STATE_IDLE, 0);
                        break;
                    }
                    if (g_hero.anim_flags & 2) {
                        hero_set_move_state_l16_pal(HERO_STATE_IDLE, 0);
                    }
                    break;
                }
            }
        }
    tail13:
        if (g_hero.state.current == HERO_STATE_WRENCH_THROW) {
            if (g_hero.items[0].item_id != ITEM_WRENCH) {
                hero_set_move_state_l16_pal(HERO_STATE_IDLE, 1);
                break;
            }
            if ((g_hero.state_timer >= 0x54) && (g_hero.queued_anim_frame < 0x1A)) {
                hero_set_anim_mode_pal(2);
                g_hero.queued_anim_frame = 0x1A;
            }
        }
        break;
    }
    case HERO_STATE_AIMED_ATTACK:
        if (g_hero.anim_frame > 37.0f) {
            if (g_hero.anim_changing != 0) {
                goto tail83;
            }
            if (PadPressedWithin(PAD_CROSS, 6, NULL) != 0) {
                if (!(g_pad_state.held & PAD_R1)) {
                    hero_set_move_state_l16_pal(HERO_STATE_JUMP, 1);
                    break;
                }
                if (hero_choose_jump_or_roll_move_pal() != 0) {
                    break;
                }
            }
        }
        if ((g_hero.anim_changing == 0) && (g_hero.anim_frame > 37.0f)) {
            hero_set_move_state_l16_pal(HERO_STATE_IDLE, 0);
            set_hero_animation_pal(hero_get_weapon_anim_id(0), 0, 12.0f);
            break;
        }
    tail83:
        if ((g_hero.state.current == HERO_STATE_WRENCH_THROW) && (g_hero.state_timer >= 0x54) && (g_hero.queued_anim_frame < 0x1A)) {
            hero_set_anim_mode_pal(2);
            g_hero.queued_anim_frame = 0x1A;
        }
        break;
    case HERO_STATE_WALL_BONK:
        if (g_hero.anim_flags & 2) {
            hero_set_move_state_l16_pal(HERO_STATE_IDLE, 1);
        }
        break;
    case HERO_STATE_RUN:
    case HERO_STATE_ICE_RUN:
    case HERO_STATE_WADE:
    {
        s32 n;
        s32 turned;
        u32 st;
        if ((g_hero.run_start_blending != 0) && ((hero_moby->anim_time > 0.9f) || (hero_moby->seq != 0xFF))) {
            g_hero.run_start_blending = 0;
        }
        if ((g_hero.on_slip_ground != 0) && (g_hero.frames_off_ground == 0)) {
            hero_set_move_state_l16_pal(HERO_STATE_SLIP, 1);
            break;
        }
        if ((g_hero.air_frames >= 4) && ((g_hero.state.prev_control_mode != HERO_MODE_WATER_SURFACE) || (g_hero.wading == 0)) && (g_hero.ground_distance > 1.35f) && (hero_check_step_ahead_pal() == 0)) {
            hero_set_move_state_l16_pal(HERO_STATE_FALL, 1);
            break;
        }
        n = 7;
        if (g_hero.jump_buffer_lockout != 0) {
            n = 1;
        }
        if ((PadPressedWithin(PAD_CROSS, n, NULL) != 0) && ((g_hero.air_frames < 4) || (g_hero.still_frames != 0))) {
            hero_resolve_stick_direction(0, 1.0f);
            if (hero_try_start_move_from_buffer_pal(n, 1) != 0) {
                break;
            }
            if (g_hero.stick_magnitude > 0.85f) {
                if (g_hero.locked_on == 0) {
                    hero_set_move_state_l16_pal(HERO_STATE_RUN_JUMP, 1);
                } else {
                    hero_set_move_state_l16_pal(HERO_STATE_JUMP, 1);
                }
            } else {
                hero_set_move_state_l16_pal(HERO_STATE_JUMP, 1);
            }
            break;
        }
        if (g_hero.air_frames != 0) {
            break;
        }
        if (((g_hero.on_ice_ground == 0) || ((g_hero.motion.flat_speed < PAL_SPEED(PER_SEC(2))) && (g_hero.ground_slope < DEG(5)))) && (g_pad_state.held & PAD_L1) && (g_hero.item_mode == 0) && (level_get_saved_value() == 0)) {
            hero_set_move_state_l16_pal(HERO_STATE_LOOK, 1);
            break;
        }
        if (g_pad_state.held & PAD_R1) {
            hero_set_move_state_l16_pal(HERO_STATE_CROUCH, 1);
            break;
        }
        if (g_hero.grind_rail != 0) {
            hero_set_move_state_l16_pal(HERO_STATE_GRIND, 1);
            break;
        }
        turned = hero_is_turned_past_angle(DEG(2));
        st = g_hero.state.current;
        if (st == HERO_STATE_RUN) {
            if (((g_hero.stick_magnitude < 0.17f) || (g_hero.move_lock_timer != 0)) && (turned == 0) && ((FLD(&g_hero, s32, 0x40D) == 0) || (math_fabs(g_hero.motion.yaw_error) < DEG(1)))) {
                s32 anim;
                if (hero_try_start_grab_pal() != 0) {
                    break;
                }
                if (hero_set_move_state_l16_pal(HERO_STATE_IDLE, 0) == 0) {
                    break;
                }
                vec_clamp_length(g_hero.motion.momentum, 0.030000001f);
                if (g_hero.ground_speed > 0.030000001f) {
                    g_hero.ground_speed = 0.030000001f;
                }
                anim = hero_get_weapon_anim_id(1);
                if (anim == HERO_ANIM_IDLE_HURT) {
                    set_hero_animation_pal(HERO_ANIM_IDLE_HURT, 0, 12.0f);
                } else {
                    set_hero_animation_pal(anim, 0, -1.0f);
                }
            } else {
                hero_update_anim_scale_pal();
            }
        }
        break;
    }
    case HERO_STATE_CHARGE_BOOTS:
    {
        s32 one = 1;
        s32 end_state = 0;
        if (g_hero.magnet_mode != 0) {
            end_state = 1;
        }
        if (!(g_pad_state.held & PAD_R1)) {
            if (g_hero.state_timer >= 0x33) {
                end_state = one;
            }
        }
        if (g_hero.item_anim_active != 0) {
            end_state = one;
        }
        if (end_state != 0) {
            if (g_hero.saved_item[1] != 0) {
                g_hero.restore_item[1] = one;
            }
            hero_play_sound(9, 0);
            g_hero.move_lock_timer = 0x19;
            hero_set_move_state_l16_pal(HERO_STATE_STOP, 0);
            set_hero_animation_pal(HERO_ANIM_STOP, 4, 9.0f);
        } else {
            if (g_hero.wall_hit != 0) {
                f32 a = FastVecLength(g_hero.motion.displacement);
                if (a < FastVecLength(g_hero.motion.velocity) * 0.75f) {
                    hero_set_move_state_l16_pal(HERO_STATE_WALL_BONK, 1);
                    break;
                }
                if (hero_test_reach_blend(NULL, 1.0f, 1.25f) != 0) {
                    hero_set_move_state_l16_pal(HERO_STATE_WALL_BONK, 1);
                    break;
                }
            }
            *(VecQuad *)particle_velocity = 0;
            particle_velocity[0] = -PAL_SPEED(PER_SEC(5));
            moby_transform_joint_to_world(g_hero.moby, 0x16, probe_point);
            moby_transform_joint_to_world(g_hero.moby, 0x17, second_point);
            part_spawn_object_relative_particle(g_hero.moby, probe_point, particle_velocity, (s32 *)g_hero_particle_a, 1);
            part_spawn_object_relative_particle(g_hero.moby, probe_point, particle_velocity, (s32 *)g_hero_particle_b, 1);
            part_spawn_object_relative_particle(g_hero.moby, second_point, particle_velocity, (s32 *)g_hero_particle_a, 1);
            part_spawn_object_relative_particle(g_hero.moby, second_point, particle_velocity, (s32 *)g_hero_particle_b, 1);
        }
        break;
    }
    case HERO_STATE_APPROACH_TARGET_POSE:
        if (vec_distance_xy(g_hero.motion.pos, g_hero.target_pose) < 0.2f) {
            if ((g_hero.motion.full_speed < PAL_SPEED(0.045f)) && (FastDiffRots(g_hero.motion.rot[2], g_hero.target_pose[3]) < DEG(2))) {
                hero_set_move_state_l16_pal(HERO_STATE_AT_TARGET_POSE, 1);
                break;
            }
            if ((g_hero.vehicle_mode != HERO_AS_RATCHET) && (g_hero.motion.full_speed >= PAL_SPEED(0.045f))) {
                hero_set_move_state_l16_pal(HERO_STATE_BRAKE_AT_TARGET_POSITION, 1);
            }
        } else {
            hero_update_anim_scale_pal();
        }
        break;
    case HERO_STATE_BRAKE_AT_TARGET_POSITION:
        if (g_hero.anim_flags & 2) {
            hero_set_move_state_l16_pal(HERO_STATE_APPROACH_TARGET_POSE, 1);
        }
        break;
    case HERO_STATE_AT_TARGET_POSE:
        if ((g_hero.anim_flags & 2) || (g_hero.target_pose_quick != 0)) {
            hero_set_move_state_l16_pal(HERO_STATE_IDLE, 1);
        }
        if (vec_distance_xy(g_hero.motion.pos, g_hero.target_pose) > 0.2f) {
            hero_set_move_state_l16_pal(HERO_STATE_APPROACH_TARGET_POSE, 1);
        }
        break;
    case HERO_STATE_QUICKSAND_STUCK:
    {
        s32 n = g_hero.sink_jump_count;
        if ((n < 3) && (((n * 6) + 0x8) < g_hero.state_timer) && (PadPressedWithin(PAD_CROSS, 6, &press_age_65) != 0)) {
            hero_set_move_state_l16_pal(HERO_STATE_QUICKSAND_JUMP, 1);
        }
        if (g_hero.motion.pos[2] < (g_hero.sink_surface_z - 1.2f)) {
            hero_record_play_counters_pal();
            return;
        }
        if (g_hero.state_timer < 0x8F) {
            break;
        }
        hero_record_play_counters_pal();
        return;
    }
    case HERO_STATE_DEADLY_GROUND_SINK:
        if (g_hero.motion.pos[2] < (g_hero.sink_surface_z - 1.2f)) {
            hero_record_play_counters_pal();
            return;
        }
        if (g_hero.state_timer < 0x7E) {
            break;
        }
        hero_record_play_counters_pal();
        return;
    case HERO_STATE_BURN_DEATH:
                    if (g_hero.motion.pos[2] < (g_hero.sink_surface_z - 1.2f)) {
                        hero_record_play_counters_pal();
                        return;
                    }
                    if (g_hero.state_timer < 0x54) {
                        break;
                    }
                    hero_record_play_counters_pal();
                    return;
    case HERO_STATE_STOP:
        if ((g_pad_state.held & PAD_L1) && (g_hero.item_mode == 0) && (level_get_saved_value() == 0)) {
            hero_set_move_state_l16_pal(HERO_STATE_LOOK, 1);
            break;
        }
        if (g_hero.move_lock_timer == 0) {
            if (g_pad_state.pressed & PAD_CROSS) {
                hero_set_move_state_l16_pal(HERO_STATE_JUMP, 1);
                break;
            }
            if (g_pad_state.held & PAD_R1) {
                hero_set_move_state_l16_pal(HERO_STATE_CROUCH, 1);
                break;
            }
        }
        if ((g_hero.air_frames >= 8) && (g_hero.ground_distance > 0.3f)) {
            hero_set_move_state_l16_pal(HERO_STATE_FALL, 1);
            break;
        }
        if (g_hero.anim_flags & 2) {
            hero_set_move_state_l16_pal(HERO_STATE_IDLE, 1);
            break;
        }
        if (g_hero.grind_rail != 0) {
            hero_set_move_state_l16_pal(HERO_STATE_GRIND, 1);
            break;
        }
        if (!(g_hero.stick_magnitude > 0.2f) || (g_hero.move_lock_timer != 0)) {
            break;
        }
        if (hero_get_weapon_anim_id(0) != 0x51) {
            if (g_hero.ground_speed == 0.0f) {
                hero_set_move_state_l16_pal(HERO_STATE_IDLE, 0);
                break;
            }
        } else if ((g_hero.anim_frame > 10.0f) && (hero_set_move_state_l16_pal(HERO_STATE_IDLE, 0) != 0)) {
            set_hero_animation_pal(hero_get_weapon_anim_id(0), 0, 14.0f);
        }
        if (g_hero.stick_magnitude > 0.5f) {
            hero_set_move_state_l16_pal(HERO_STATE_RUN, 1);
        }
        break;
    case HERO_STATE_CROUCH:
        if ((g_pad_state.held & PAD_L1) && (g_hero.item_mode == 0) && (level_get_saved_value() == 0)) {
            hero_set_move_state_l16_pal(HERO_STATE_LOOK, 1);
            break;
        }
        if ((g_hero.state_timer >= 0xA) && !(g_pad_state.held & PAD_R1)) {
            hero_set_move_state_l16_pal(HERO_STATE_IDLE, 0);
            set_hero_animation_pal(hero_get_weapon_anim_id(0), 0, -2.0f);
            break;
        }
        if ((g_hero.on_slip_ground != 0) && (g_hero.frames_off_ground == 0)) {
            hero_set_move_state_l16_pal(HERO_STATE_SLIP, 1);
            break;
        }
        if (hero_choose_jump_or_roll_move_pal() != 0) {
            break;
        }
        if ((PadPressedWithin(PAD_SQUARE, 0xC, NULL) != 0) && (g_hero.items[0].thrown == 0) && (g_hero.items[0].item_id == ITEM_WRENCH)) {
            hero_set_move_state_l16_pal(HERO_STATE_WRENCH_THROW, 1);
        }
        if (g_hero.air_frames >= 8) {
            if ((g_hero.state.prev != HERO_STATE_PACK_GLIDE) || (g_hero.state_timer >= 0xC)) {
                hero_set_move_state_l16_pal(HERO_STATE_FALL, 1);
            }
        }
        break;
    case HERO_STATE_PULL_SHOOT:
        if (g_hero.items[0].item_id != ITEM_SWINGSHOT) {
            hero_set_move_state_l16_pal(HERO_STATE_IDLE, 1);
            break;
        }
        if (g_hero.pull_hook_landed != 0) {
            Moby *linked_moby = g_hero.pull_target;
            if (linked_moby != NULL) {
                moby_set_flag_bit(linked_moby, 1);
            }
            hero_set_move_state_l16_pal(HERO_STATE_PULL, 1);
        }
        break;
    case HERO_STATE_PULL:
        if (g_hero.state_timer >= 0x4C) {
            hero_set_move_state_l16_pal(HERO_STATE_IDLE, 1);
        }
        break;
    case HERO_STATE_GRAPPLE_SHOOT:
        if (g_hero.items[0].item_id != ITEM_SWINGSHOT) {
            hero_set_move_state_l16_pal(HERO_STATE_IDLE, 1);
        }
        break;
    case HERO_STATE_GRAPPLE_PULL:
    {
        s32 go;
        AdjustHeroAnimationSpeedForTargetFrame(10.0f, g_hero.target_arrival_frames, 0.5f, -1.0f);
        if ((g_hero.target_arrival_frames < 18.0f) && (g_hero.target_arrival_frames < 25.0f)) {
            set_hero_animation_pal(HERO_ANIM_FALL_LOW, 0, 13.0f);
        }
        go = 0;
        if (!(g_pad_state.held & g_hero.items[0].button_mask)) {
            if (g_hero.target_arrival_frames > 21.0f) {
                g_hero.swingshot_released = 1;
            }
            go = 1;
        }
        if ((g_hero.state.step == 1) && (g_hero.grapple_pull_speed < PAL_SPEED(PER_SEC(4)))) {
            go = 1;
        }
        if (go != 0) {
            g_hero.ground_speed = g_hero.grapple_pull_speed;
            if (g_hero.ground_speed > PAL_SPEED(PER_SEC(7))) {
                g_hero.ground_speed = PAL_SPEED(PER_SEC(7));
            }
            if (g_hero.ground_distance < 0.3f) {
                hero_set_move_state_l16_pal(HERO_STATE_IDLE, 0);
                set_hero_animation_pal(hero_get_weapon_anim_id(0), 0, 25.0f);
                break;
            }
            if (g_hero.moby->next_seq == HERO_ANIM_FALL_LOW) {
                hero_set_move_state_l16_pal(HERO_STATE_FALL, 0);
            } else {
                hero_set_move_state_l16_pal(HERO_STATE_FALL, 0);
                set_hero_animation_pal(HERO_ANIM_FALL_LOW, 0, 14.0f);
            }
            g_hero.stickless_decel = PAL_ACCEL(PER_SEC_SQ(42));
            g_hero.fall_state_gravity = PAL_ACCEL(PER_SEC_SQ(29));
            g_hero.camera_id = HERO_CAMERA_FOLLOW;
        }
        break;
    }
    case HERO_STATE_GRAPPLE_HANG:
        if (!(g_pad_state.held & g_hero.items[0].button_mask)) {
            g_hero.ground_speed = g_hero.grapple_pull_speed;
            if (g_hero.ground_speed > PAL_SPEED(PER_SEC(7))) {
                g_hero.ground_speed = PAL_SPEED(PER_SEC(7));
            }
            if (g_hero.ground_distance < 0.4f) {
                hero_set_move_state_l16_pal(HERO_STATE_IDLE, 1);
            } else {
                hero_set_move_state_l16_pal(HERO_STATE_FALL, 1);
                g_hero.camera_id = HERO_CAMERA_FOLLOW;
            }
        }
        break;
    case HERO_STATE_GRAPPLE_SWING:
        if (!(g_pad_state.held & g_hero.items[0].button_mask)) {
            s32 t = g_hero.state_timer;
            if (t >= 0x9) {
                if (t < 0x21) {
                    g_hero.swingshot_released = 1;
                }
                hero_set_move_state_l16_pal(HERO_STATE_GRAPPLE_SWING_FALL, 1);
                g_hero.stickless_decel = PAL_ACCEL(PER_SEC_SQ(7));
                g_hero.fall_state_gravity = 0.0108f;
            }
        }
        break;
    case HERO_STATE_GRIND:
    case HERO_STATE_GRIND_JUMP:
    case HERO_STATE_GRIND_RAIL_TRANSFER:
    case HERO_STATE_GRIND_ATTACK:
    case HERO_STATE_GRIND_HURT:
    {
        u32 st;
        if (g_hero.state.current == HERO_STATE_GRIND_HURT) {
            g_hero.grind_hit = 0;
        }
        if (g_hero.state.current == HERO_STATE_GRIND_ATTACK) {
            g_hero.items[0].timer = 2;
        }
        if (g_hero.state.current != HERO_STATE_GRIND_HURT) {
            s32 hit = 0;
            if (g_hero.wall_hit != 0) {
                f32 half = 0.5f;
                f32 up = 0.02f;
                if ((u32)(g_hero.state.current - 0x28) < 2) {
                    up = 0.45f;
                }
                if (g_current_map_index == LEVEL_YEEDIL) {
                    up = 0.3f;
                }
                qzero_nc(probe_point);
                probe_point[2] = g_hero.rail_dir_yaw;
                probe_point[1] = -g_hero.rail_pitch;
                euler_rotation_basis(vec_d, probe_point);
                *(VecQuad *)second_point = 0;
                second_point[0] = 0.25f;
                second_point[2] = half + up;
                ((void (*)(void *, void *, void *))matrix_mul_vec3)(second_point, second_point, vec_d);
                ((void (*)(void *, void *, void *))FastVecAdd)(second_point, second_point, g_hero.motion.pos);
                hit = coll_test_point(second_point, 2, NULL, half) != 0;
            }
            if ((hit != 0) || (g_hero.grind_hit != 0)) {
                s32 path_clear = 1;
                s32 level_index;
                if (g_hero.wall_hit != 0) {
                    qcopy(probe_point, g_hero.rail_point);
                    if (g_current_map_index == LEVEL_DAMOSEL) {
                        probe_point[2] += 1.8f;
                    } else {
                        probe_point[2] += 1.5f;
                    }
                    second_point[0] = FastCos(g_hero.rail_dir_yaw) * 5.0f;
                    second_point[1] = FastSin(g_hero.rail_dir_yaw) * 5.0f;
                    second_point[2] = 0.0f;
                    FastVecAdd(second_point, second_point, probe_point);
                    if (CollLine(probe_point, second_point, 2, NULL, 0) != 0) {
                        path_clear = 0;
                    }
                }
                level_index = g_current_map_index;
                g_hero.grind_hit = 0;
                if (((level_index == LEVEL_BOLDAN) || (level_index == LEVEL_DAMOSEL)) && (path_clear == 0)) {
                    vec_scale_to_length(g_hero.motion.resolved_velocity, &g_hero.rot_matrix[4], PAL_SPEED(PER_SEC(13)));
                    g_hero.motion.resolved_velocity[2] = PAL_SPEED(PER_SEC(10));
                    hero_set_move_state_l16_pal(HERO_STATE_HURT, 1);
                    g_hero.rail_grab_lockout = 0x3A;
                    g_hero.ledge_probe_cooldown = 0x3A;
                } else {
                    hero_set_move_state_l16_pal(HERO_STATE_GRIND_HURT, 1);
                }
                break;
            }
        }
        st = g_hero.state.current;
        if (st == HERO_STATE_GRIND) {
            s32 a;
            s32 b;
            if (PadPressedWithin(PAD_CROSS, 6, NULL) != 0) {
                if (g_hero.rail_gap_ahead != 0) {
                    g_hero.rail_jump_queued = 1;
                } else {
                    hero_set_move_state_l16_pal(HERO_STATE_GRIND_JUMP, 1);
                }
                break;
            }
            a = g_hero.rail_off_frames;
            if ((a >= 5) || ((b = g_hero.rail_drop_frames) >= 5)) {
                if (g_hero.ground_distance > 8.0f) {
                    g_hero.move_lock_timer = 0x3A;
                }
                g_hero.ledge_probe_cooldown = 0x3A;
                if ((g_current_map_index == LEVEL_BOLDAN) && (g_hero.ground_distance > 4.0f)) {
                    hero_set_move_state_l16_pal(HERO_STATE_FATAL_FALL, 1);
                } else {
                    hero_set_move_state_l16_pal(HERO_STATE_FALL, 1);
                }
                g_hero.rail_grab_lockout = 7;
                g_hero.ledge_probe_cooldown = 0x3A;
                break;
            }
            if ((a == 0) && (b == 0) && (PadPressedWithin(PAD_SQUARE, 0x8, NULL) != 0)) {
                hero_set_move_state_l16_pal(HERO_STATE_GRIND_ATTACK, 1);
                break;
            }
            if (g_hero.grind_pose == -1) {
                s32 anim = g_hero.grind_anim_variant + 0x31;
                if (g_hero.moby->next_seq != anim) {
                    set_hero_animation_pal(anim, 0, PAL_TO_USA_SPEED(12.0f));
                }
            } else {
                s32 anim = g_hero.grind_pose + 0x47;
                if (g_hero.moby->next_seq != anim) {
                    set_hero_animation_pal(anim, 0, PAL_TO_USA_SPEED(12.0f));
                }
            }
            if ((g_hero.rail_gap_reached != 0) && (g_hero.rail_jump_queued != 0)) {
                f32 h;
                f32 t;
                hero_set_move_state_l16_pal(HERO_STATE_GRIND_JUMP, 1);
                g_hero.rail_gap_jump = 1;
                h = weapon_compute_shot_launch_speed(g_hero.motion.pos, g_hero.jump_target_pos, NULL, g_hero.motion.flat_speed, -g_hero.jump_gravity);
                *(VecQuad *)second_point = 0;
                second_point[2] = h;
                *(VecQuad *)probe_point = 0;
                t = math_compute_falling_step_offset(probe_point, second_point, NULL, g_hero.jump_gravity);
                g_hero.jump_height_start = t;
                g_hero.jump_gravity = g_hero.rail_jump_gravity;
                g_hero.jump_height = t;
                g_hero.jump_height_max = t + 0.05f;
            }
            g_hero.rail_gap_ahead = 0;
            g_hero.rail_gap_reached = 0;
        } else if (st == HERO_STATE_GRIND_ATTACK) {
            s32 top;
            if ((PadPressedWithin(PAD_CROSS, 4, NULL) != 0) && ((f32)g_hero_state_params_l16[g_hero.attack_record].jump_frame <= g_hero.anim_frame)) {
                hero_set_move_state_l16_pal(HERO_STATE_GRIND_JUMP, 1);
                break;
            }
            top = 0xE;
            if (g_hero.attack_record == 0) {
                top = 0x17;
            }
            if ((g_hero.rail_off_frames == 0) && (g_hero.rail_drop_frames == 0) && (PadPressedWithin(PAD_SQUARE, 0x8, NULL) != 0)) {
                if ((f32)top < g_hero.anim_frame) {
                    hero_set_move_state_l16_pal(HERO_STATE_GRIND_ATTACK, 1);
                }
                break;
            }
            if ((f32)g_hero_state_params_l16[g_hero.attack_record].end_frame < g_hero.anim_frame) {
                hero_set_move_state_l16_pal(HERO_STATE_GRIND, 1);
                break;
            }
            if ((g_hero.rail_off_frames >= 5) || (g_hero.rail_drop_frames >= 5)) {
                if ((g_current_map_index == LEVEL_BOLDAN) && (g_hero.ground_distance > 4.0f)) {
                    hero_set_move_state_l16_pal(HERO_STATE_FATAL_FALL, 1);
                } else {
                    hero_set_move_state_l16_pal(HERO_STATE_FALL, 1);
                }
                g_hero.rail_grab_lockout = 7;
                g_hero.ledge_probe_cooldown = 0x3A;
            }
        } else if ((u32)(st - 0x28) < 2) {
            s32 launch_frame;
            s32 state_frames;
            if (((g_hero.rail_off_frames >= 5) || (g_hero.rail_gap_jump != 0)) && (g_hero.grind_rail != 0) && ((g_hero.motion.pos[2] - g_hero.rail_point[2]) < 0.35f)) {
                hero_set_move_state_l16_pal(HERO_STATE_GRIND, 1);
                break;
            }
            if ((g_hero.rail_off_frames >= 5) && (g_current_map_index == LEVEL_YEEDIL)) {
                hero_set_move_state_l16_pal(HERO_STATE_FALL, 1);
                break;
            }
            if ((g_hero.state.current == HERO_STATE_GRIND_JUMP) && (g_hero.state_timer < 0x8) && (g_hero.past_jump_apex == 0) && (g_hero.stick_magnitude > 0.5f) && (g_hero.rail_switching == 0)) {
                hero_resolve_stick_direction(0, 1.0f);
                if (FastDiffRots(FastDiffRots(g_hero.motion.move_yaw, g_hero.rail_dir_yaw), DEG(90)) < DEG(70)) {
                    f32 side_heading;
                    f32 distance;
                    f32 lim;
                    side_heading = FastAddRotations(g_hero.rail_dir_yaw, DEG(90));
                    if (FastDiffRots(g_hero.motion.move_yaw, side_heading) > DEG(90)) {
                        side_heading = FastAddRotations(g_hero.rail_dir_yaw, -DEG(90));
                    }
                    lim = 4.5f;
                    for (distance = 2.0f; distance <= lim; distance += 0.75f) {
                        HeroMotion *pos = &g_hero.motion;
                        vec_copy(probe_point, pos->pos);
                        spline_segment = g_hero.rail_segment;
                        segment_distance = g_hero.rail_seg_frac;
                        if (Spline_AdvanceByDistance(g_hero.rail_spline, probe_point, &spline_segment, &segment_distance, g_hero.rail_spline_loops, 0.0f) != 0) {
                            FastVecScale(second_point, g_hero.motion.displacement, 40.0f);
                            FastVecAdd(probe_point, pos, second_point);
                        }
                        probe_point[0] += FastCos(side_heading) * distance;
                        probe_point[1] += FastSin(side_heading) * distance;
                        if (nearest_rail_point((s8 *)probe_point, &rail_path, (VecQuad *)second_point, &sp54, &sp58, &rail_wrap, g_hero.rail_spline, 0, 1) != 0) {
                            g_hero.transfer_from_spline = g_hero.rail_spline;
                            g_hero.prev_rail_segment = g_hero.rail_segment;
                            g_hero.prev_rail_seg_frac = g_hero.rail_seg_frac;
                            g_hero.transfer_from_loops = g_hero.rail_spline_loops;
                            vec_copy(g_hero.prev_rail_point, g_hero.rail_point);
                            g_hero.rail_spline = rail_path;
                            g_hero.rail_spline_loops = rail_wrap;
                            find_nearest_path_point(rail_path, pos, g_hero.rail_point, &g_hero.rail_segment, &g_hero.rail_seg_frac, rail_wrap, 999.0f, 2.0f, 0.0f);
                            g_hero.rail_switching = 1;
                            g_hero.rail_transfer_frames = 0;
                            hero_set_move_state_l16_pal(HERO_STATE_GRIND_RAIL_TRANSFER, 1);
                            break;
                        }
                    }
                }
            }
            if ((g_hero.takeoff_frame < g_hero.state_timer) && (cam_get_view_space_height((s8 *)g_hero.motion.velocity) < 0.001f)) {
                g_hero.past_jump_apex = 1;
            }
            launch_frame = g_hero.takeoff_frame;
            state_frames = g_hero.state_timer;
            if ((state_frames >= launch_frame + 1) && (state_frames < launch_frame + 7) && (g_hero.past_jump_apex == 0) && (g_hero.anim_changing == 0)) {
                EvaluateQuantizedHeight(g_hero.motion.pos, g_hero.motion.velocity, &apex_frames, g_hero.jump_gravity);
                AdjustHeroAnimationSpeedForTargetFrame(g_hero.apex_anim_frame, (f32)apex_frames, 0.5f, 0.36f);
                if (g_hero.rail_switching != 0) {
                    if (g_hero.anim_speed > 2.0f) {
                        g_hero.anim_speed = 2.0f;
                    }
                    if (g_hero.anim_speed < 0.5f) {
                        g_hero.anim_speed = 0.5f;
                    }
                }
            } else if ((g_hero.past_jump_apex != 0) && (g_hero.frames_since_landing == 0)) {
                g_hero.past_apex_frames = 0x19;
                if (g_hero.rail_off_frames == 0) {
                    g_hero.past_apex_frames = FloatToInt(hero_solve_fall_collision_time(60.0f, g_hero.jump_gravity, g_hero.rail_point[2]));
                }
                if (g_hero.past_apex_frames != 0) {
                    AdjustHeroAnimationSpeedForTargetFrame(g_hero.target_anim_frame, (f32)g_hero.past_apex_frames, 0.5f, PAL_ACCEL(0.25f));
                }
                if (g_hero.rail_switching != 0) {
                    if (g_hero.anim_speed > 2.0f) {
                        g_hero.anim_speed = 2.0f;
                    }
                    if (g_hero.anim_speed < 0.5f) {
                        g_hero.anim_speed = 0.5f;
                    }
                }
                if ((g_hero.rail_off_frames == 0) && (g_hero.rail_drop_frames == 0) && (g_hero.ground_distance < 0.5f)) {
                    f32 hero_height = g_hero.motion.pos[2];
                    f32 target_height = g_hero.rail_point[2];
                    if (hero_height + g_hero.motion.velocity[2] < target_height) {
                        g_hero.frames_since_landing = 1;
                        g_hero.motion.velocity[2] = target_height - hero_height;
                        g_hero.anim_speed = 1.0f;
                    }
                }
                if ((g_hero.motion.pos[2] - g_hero.rail_point[2]) < -2.5f) {
                    hero_set_move_state_l16_pal(HERO_STATE_FALL, 1);
                    g_hero.move_lock_timer = 0x3A;
                    g_hero.rail_grab_lockout = 7;
                    g_hero.ledge_probe_cooldown = 0x3A;
                    break;
                }
            }
            if (g_hero.grab_rail_found != 0) {
                hero_set_move_state_l16_pal(HERO_STATE_ZIPLINE, 1);
                break;
            }
            {
                if (g_hero.frames_since_landing != 0) {
                    if (++g_hero.frames_since_landing >= 3) {
                        g_hero.state.current = HERO_STATE_GRIND;
                        set_hero_animation_pal(g_hero.grind_anim_variant + HERO_ANIM_GRIND, 0, 6.0f);
                        break;
                    }
                }
            }
            if ((g_hero.rail_off_frames != 0) && (g_hero.air_frames == 0) && (hero_set_move_state_l16_pal(HERO_STATE_IDLE, 0) != 0)) {
                set_hero_animation_pal(HERO_ANIM_LAND, 4, PAL_TO_USA_SPEED(6.0f));
            }
        } else if (st == HERO_STATE_GRIND_HURT) {
            if (g_hero.motion.velocity[2] > 0.0f) {
                EvaluateQuantizedHeight(g_hero.motion.pos, g_hero.motion.velocity, &landing_frames, 0.0092f);
                AdjustHeroAnimationSpeedForTargetFrame(9.0f, (f32)landing_frames, 0.5f, -1.0f);
            }
            if ((g_hero.rail_off_frames != 0) && (g_hero.grounded_frames != 0)) {
                if (hero_set_move_state_l16_pal(HERO_STATE_IDLE, 0) != 0) {
                    set_hero_animation_pal(HERO_ANIM_LAND, 4, 5.0f);
                }
                break;
            }
            if (g_hero.anim_flags & 2) {
                hero_set_move_state_l16_pal(HERO_STATE_GRIND, 1);
                break;
            }
            if ((g_hero.state_timer >= 0xD) && (g_hero.motion.velocity[2] < 0.0f) && (math_fabs(g_hero.motion.pos[2] - g_hero.rail_point[2]) < 0.3f)) {
                hero_set_move_state_l16_pal(HERO_STATE_GRIND, 1);
            }
        }
        break;
    }
    case HERO_STATE_LEDGE_HANG_ENTRY:
        if (g_hero.anim_frame > 13.5f) {
            hero_set_move_state_l16_pal(HERO_STATE_LEDGE_HANG, 0);
        }
        break;
    case HERO_STATE_LEDGE_HANG:
        if ((g_hero.anim_flags & 2) && (g_hero.moby->next_seq == HERO_ANIM_LEDGE_HANG_ENTRY)) {
            set_hero_animation_pal(HERO_ANIM_LEDGE_HANG, 0, PAL_TO_USA_SPEED(6.0f));
        }
        hero_resolve_stick_direction(0, 1.0f);
        if (ProbeLedgeGrab_pal((s8 *)g_hero.motion.pos, (s8 *)g_hero.motion.rot, NULL) == 0) {
            hero_set_move_state_l16_pal(HERO_STATE_FALL, 1);
            g_hero.ledge_probe_cooldown = 0x8;
            break;
        }
        if (((g_hero.stick_magnitude > 0.5f) && (PadPressedWithin(PAD_CROSS, 7, NULL) != 0) && (FastDiffRots(g_hero.motion.move_yaw, g_hero.motion.rot[2]) > DEG_PER_SEC(8100))) || (g_pad_state.pressed & PAD_R1)) {
            hero_set_move_state_l16_pal(HERO_STATE_FALL, 1);
            g_hero.hide_item = 1;
            g_hero.ledge_probe_cooldown = 0x8;
            break;
        }
        if (PadPressedWithin(PAD_CROSS, 0xE, NULL) != 0) {
            hero_set_move_state_l16_pal(HERO_STATE_LEDGE_JUMP, 1);
            break;
        }
        if (g_hero.stick_magnitude > 0.5f) {
            if (FastDiffRots(g_hero.motion.move_yaw, FastAddRotations(FLD(&g_hero, f32, 0x97), DEG(90))) < DEG(45)) {
                qcopy(probe_point, g_hero.motion.pos);
                probe_point[0] += FastCos(FastAddRotations(FLD(&g_hero, f32, 0x97), DEG(90))) * 0.3f;
                probe_point[1] += FastSin(FastAddRotations(FLD(&g_hero, f32, 0x97), DEG(90))) * 0.3f;
                if (ProbeLedgeGrab_pal((s8 *)probe_point, (s8 *)g_hero.motion.rot, NULL) != 0) {
                    hero_set_move_state_l16_pal(HERO_STATE_LEDGE_SHIMMY_POSITIVE_YAW, 1);
                }
                break;
            }
        }
        if (g_hero.stick_magnitude > 0.5f) {
            if (FastDiffRots(g_hero.motion.move_yaw, FastAddRotations(FLD(&g_hero, f32, 0x97), -DEG(90))) < DEG(45)) {
                qcopy(probe_point, g_hero.motion.pos);
                probe_point[0] += FastCos(FastAddRotations(g_hero.motion.rot[2], -DEG(90))) * 0.3f;
                probe_point[1] += FastSin(FastAddRotations(g_hero.motion.rot[2], -DEG(90))) * 0.3f;
                if (ProbeLedgeGrab_pal((s8 *)probe_point, (s8 *)g_hero.motion.rot, NULL) != 0) {
                    hero_set_move_state_l16_pal(HERO_STATE_LEDGE_SHIMMY_NEGATIVE_YAW, 1);
                }
            }
        }
        break;
    case HERO_STATE_LEDGE_SHIMMY_POSITIVE_YAW:
    case HERO_STATE_LEDGE_SHIMMY_NEGATIVE_YAW:
    {
        f32 side;
        vec_copy(probe_point, g_hero.motion.pos);
        side = DEG(90);
        if (g_hero.state.current == HERO_STATE_LEDGE_SHIMMY_NEGATIVE_YAW) {
            side = -DEG(90);
        }
        probe_point[0] += FastCos(FastAddRotations(g_hero.motion.rot[2], side)) * 0.3f;
        probe_point[1] += FastSin(FastAddRotations(g_hero.motion.rot[2], side)) * 0.3f;
        hero_resolve_stick_direction(0, 1.0f);
        if ((g_hero.stick_magnitude < 0.5f) || (FastDiffRots(g_hero.motion.move_yaw, FastAddRotations(g_hero.motion.rot[2], side)) > DEG(45)) || (ProbeLedgeGrab_pal((s8 *)probe_point, (s8 *)g_hero.motion.rot, NULL) == 0)) {
            if (g_hero.anim_flags & 2) {
                hero_set_move_state_l16_pal(HERO_STATE_LEDGE_HANG, 1);
                break;
            }
        }
        if ((g_hero.stick_magnitude > 0.5f) && (PadPressedWithin(PAD_CROSS, 7, NULL) != 0) && (FastDiffRots(g_hero.motion.move_yaw, g_hero.motion.rot[2]) > DEG_PER_SEC(8100))) {
            hero_set_move_state_l16_pal(HERO_STATE_FALL, 1);
            g_hero.hide_item = 1;
            g_hero.ledge_probe_cooldown = 0x21;
            break;
        }
        if (PadPressedWithin(PAD_CROSS, 7, NULL) != 0) {
            hero_set_move_state_l16_pal(HERO_STATE_LEDGE_JUMP, 1);
        }
        break;
    }
    case HERO_STATE_SLIP:
        if (g_hero.state_timer >= 0xFB) {
            hero_record_play_counters_pal();
        }
        if (g_hero.on_slip_ground == 0) {
            if (g_hero.air_frames != 0) {
                hero_set_move_state_l16_pal(HERO_STATE_FALL, 1);
            } else {
                hero_set_move_state_l16_pal(HERO_STATE_IDLE, 1);
            }
        }
        break;
    case HERO_STATE_FALL:
    case HERO_STATE_GRAPPLE_SWING_FALL:
        if ((g_hero.state.step == 0) && ((g_hero.state_timer >= 0xF) || (g_hero.ground_distance > 1.75f))) {
            set_hero_animation_pal(HERO_ANIM_FALL, 0, 13.0f);
            g_hero.state.step = 1;
            if (g_hero.state.current == HERO_STATE_GRAPPLE_SWING_FALL) {
                g_hero.camera_id = HERO_CAMERA_SWINGSHOT;
            } else {
                g_hero.camera_id = HERO_CAMERA_FOLLOW;
            }
        }
        if (g_hero.air_frames == 0) {
            hero_play_footstep_effect_pal();
            if (g_hero.motion.displacement[2] < -PAL_SPEED(0.15f)) {
                g_hero.motion.displacement[2] = -PAL_SPEED(0.15f);
            }
            if (g_hero.motion.velocity[2] < -PAL_SPEED(0.15f)) {
                g_hero.motion.velocity[2] = -PAL_SPEED(0.15f);
            }
            if (g_hero.health.hp <= 0) {
                hero_set_move_state_l16_pal(HERO_STATE_DYING, 1);
            } else {
                s32 one = 1;
                s32 low = g_hero.ground_moby == 0;
                if (g_hero.state_timer >= 0x4B) {
                    if (hero_set_move_state_l16_pal(HERO_STATE_IDLE, 0) != 0) {
                        set_hero_animation_pal(HERO_ANIM_LAND, 4, PAL_TO_USA_SPEED(6.0f));
                    }
                    if (low != 0) {
                        g_hero.move_lock_timer = 0x12;
                    }
                    hero_set_level_clock_and_bytes(0xA, 4, 0, 1, 0.022f, 0.004f);
                } else if (g_hero.state.step == one) {
                    if (hero_set_move_state_l16_pal(HERO_STATE_IDLE, 0) != 0) {
                        set_hero_animation_pal(HERO_ANIM_LAND, 9, -1.0f);
                    }
                    cam_set_view_space_height(g_hero.motion.momentum, g_hero.motion.momentum, 0.0f);
                    vec_clamp_length(g_hero.motion.momentum, PAL_SPEED(PER_SEC(7)));
                    g_hero.move_lock_timer = 6;
                    if (g_hero.state.prev == HERO_STATE_GRAPPLE_SWING_FALL) {
                        g_hero.move_lock_timer = 0x8;
                    }
                    if ((low != 0) && (g_hero.state_timer >= 0x2B)) {
                        g_hero.move_lock_timer = 0xF;
                    }
                    hero_set_level_clock_and_bytes(0xA, 2, 0, 1, 0.019f, 0.002f);
                } else if ((g_hero.stick_magnitude > 0.5f) && (g_hero.move_lock_timer == 0)) {
                    hero_set_move_state_l16_pal(HERO_STATE_RUN, 1);
                    hero_set_level_clock_and_bytes(7, 2, 0, 1, 0.016f, 0.002f);
                } else if (g_hero.motion.flat_speed > 0.060000002f) {
                    if (hero_set_move_state_l16_pal(HERO_STATE_STOP, 0) != 0) {
                        set_hero_animation_pal(HERO_ANIM_STOP, 0, PAL_TO_USA_SPEED(12.0f));
                        vec_clamp_length(g_hero.motion.momentum, 0.15400001f);
                    }
                } else {
                    hero_set_move_state_l16_pal(HERO_STATE_IDLE, 1);
                    hero_set_level_clock_and_bytes(5, 2, 0, 1, 0.016f, 0.002f);
                }
            }
        } else if (g_hero.health.hp > 0) {
            if ((g_pad_state.held & PAD_CROSS) && (g_item_owned_flags[ITEM_HELI_PACK] != 0) && (hero_slot_item_id(3) != ITEM_HYDRO_PACK) && (g_hero.pack_disabled == 0) && (g_hero.move_lock_timer == 0) && (g_hero.ground_distance > 0.6f)) {
                hero_set_move_state_l16_pal(HERO_STATE_PACK_GLIDE, 1);
                break;
            }
            if ((g_hero.still_frames >= 0x12) && (hero_try_start_move_from_buffer_pal((g_hero.jump_buffer_lockout != 0) ? 1 : 5, 0) != 0)) {
                break;
            }
            if (g_hero.ledge_found != 0) {
                hero_set_move_state_l16_pal(HERO_STATE_LEDGE_HANG_ENTRY, 1);
                break;
            }
            if (g_hero.grind_rail != 0) {
                hero_set_move_state_l16_pal(HERO_STATE_GRIND, 1);
                break;
            }
        }
        break;
    case HERO_STATE_FATAL_FALL:
        if (g_current_map_index == LEVEL_BOLDAN) {
            f32 hero_height = g_hero.motion.pos[2];
            if ((g_hero.state.prev_control_mode == HERO_MODE_LEVITATOR) || (g_hero.state.prev2_control_mode == HERO_MODE_LEVITATOR)) {
                s32 t = g_hero.state_timer;
                if (((hero_height < 51.0f) && (t >= 0x1A)) || (t >= 0x1A) && (g_hero.wall_hit != 0) && ((g_hero.motion.displacement[2] >= 0.0f) || (g_hero.on_deadly_ground != 0))) {
                    hero_record_play_counters_pal();
                    return;
                }
            } else if ((hero_height < 89.0f) || ((g_hero.state_timer >= 0x12) && (g_hero.wall_hit != 0) && (g_hero.motion.displacement[2] >= 0.0f))) {
                hero_record_play_counters_pal();
                return;
            }
        }
        if (g_hero.state_timer < 0x65) {
            break;
        }
        hero_record_play_counters_pal();
        return;
    case HERO_STATE_LEVITATOR:
    {
        if (cam_get_view_space_height(g_hero.motion.velocity) < 0.0f) {
            if (g_hero.grounded_frames != 0) {
                Moby *q = g_hero.ground_moby;
                if ((q == NULL) || (q->oclass == MOBY_CLASS_LEVITATOR_PAD)) {
                    if (hero_set_move_state_l16_pal(HERO_STATE_IDLE, 0) != 0) {
                        g_hero.hover_active = 0;
                        set_hero_animation_pal(HERO_ANIM_JUMP, 0x17, 7.0f);
                        hero_set_level_clock_and_bytes(5, 2, 0, 1, 0.016f, 0.002f);
                    }
                }
            }
        }
        if (g_hero.levitator_power == 0.0f) {
            if (g_current_map_index == LEVEL_BOLDAN) {
                if (g_hero.ground_z < 69.0f) {
                    hero_set_move_state_l16_pal(HERO_STATE_FATAL_FALL, 1);
                } else {
                    hero_set_move_state_l16_pal(HERO_STATE_FALL, 1);
                }
            } else {
                hero_set_move_state_l16_pal(HERO_STATE_FALL, 1);
            }
        }
        break;
    }
    case HERO_STATE_PACK_GLIDE:
        if ((g_hero.wall_jump_window != 0) && (g_hero.state_timer < 7)) {
            s32 previous_action = g_hero.state.prev;
            s32 ok = 0;
            if ((previous_action == HERO_STATE_JUMP) || (previous_action == HERO_STATE_RUN_JUMP) || (previous_action == HERO_STATE_DOUBLE_JUMP) || (previous_action == HERO_STATE_WALL_JUMP)) {
                ok = 1;
            }
            if (ok != 0) {
                hero_set_move_state_l16_pal(HERO_STATE_WALL_JUMP, 1);
            }
            break;
        }
        if ((g_hero.state_timer >= 0x1A) && !(g_pad_state.held & PAD_CROSS) && !(g_pad_state.held_unmasked & PAD_CROSS)) {
            hero_set_move_state_l16_pal(HERO_STATE_FALL, 1);
            break;
        }
        if (g_hero.ledge_found != 0) {
            hero_set_move_state_l16_pal(HERO_STATE_LEDGE_HANG_ENTRY, 1);
            break;
        }
        if ((g_hero.air_frames != 0) && !(g_hero.ground_distance < 0.4f)) {
            break;
        }
        if (g_hero.state_timer < 0x8) {
            g_hero.jump_buffer_lockout = 0xA - g_hero.state_timer;
        }
        hero_resolve_stick_direction(0, 1.0f);
        if ((g_hero.state.prev == HERO_STATE_PACK_LONG_JUMP) && (g_hero.state_timer < 3)) {
            if (hero_set_move_state_l16_pal(HERO_STATE_STOP, 0) != 0) {
                set_hero_animation_pal(HERO_ANIM_STOP_FROM_STEP, 0, -1.0f);
                g_hero.move_lock_timer = 0x1C;
            }
            break;
        }
        if (g_pad_state.held & PAD_R1) {
            hero_set_move_state_l16_pal(HERO_STATE_CROUCH, 1);
            hero_set_level_clock_and_bytes(5, 2, 0, 1, 0.016f, 0.002f);
            break;
        }
        if ((g_hero.target_speed > g_hero_walk_speed_ranges_l16[0][2]) && (FastDiffRots(g_hero.motion.move_yaw, g_hero.motion.rot[2]) < (PI / 2))) {
            if ((g_hero.on_ice_ground != 0) || (g_hero.wading != 0)) {
                hero_set_move_state_l16_pal(HERO_STATE_RUN, 1);
                break;
            }
            hero_set_move_state_l16_pal(HERO_STATE_RUN, 0);
            if (g_hero.state.current == HERO_STATE_RUN) {
                g_hero.state.step = 1;
                set_hero_animation_pal(HERO_ANIM_RUN, 2, 7.0f);
                g_hero.run_start_blending = 1;
            }
            hero_set_level_clock_and_bytes(5, 2, 1, 0, 0.016f, 0.002f);
        } else if (g_hero.target_speed > g_hero_walk_speed_ranges_l16[0][2]) {
            if ((g_hero.on_ice_ground != 0) || (g_hero.wading != 0)) {
                hero_set_move_state_l16_pal(HERO_STATE_RUN, 1);
                break;
            }
            hero_set_move_state_l16_pal(HERO_STATE_RUN, 0);
            if (g_hero.state.current == HERO_STATE_RUN) {
                g_hero.state.step = 1;
                set_hero_animation_pal(HERO_ANIM_RUN, g_hero_animation_id_l16, PAL_TO_USA_SPEED(12.0f));
            }
            hero_set_level_clock_and_bytes(5, 2, 1, 0, 0.016f, 0.002f);
        } else if (g_hero.air_frames == 0) {
            if (hero_set_move_state_l16_pal(HERO_STATE_IDLE, 0) != 0) {
                set_hero_animation_pal(hero_get_weapon_anim_id(0), 0, -2.0f);
                hero_set_level_clock_and_bytes(5, 2, 0, 1, 0.016f, 0.002f);
            }
        } else if (hero_set_move_state_l16_pal(HERO_STATE_IDLE, 0) != 0) {
            set_hero_animation_pal(HERO_ANIM_JUMP, 0x17, 7.0f);
            hero_set_level_clock_and_bytes(5, 2, 0, 1, 0.016f, 0.002f);
        }
        break;
    case HERO_STATE_JUMP:
    case HERO_STATE_RUN_JUMP:
    case HERO_STATE_PACK_JUMP:
    case HERO_STATE_HIGH_JUMP:
    case HERO_STATE_JUMP_12:
    case HERO_STATE_THRUSTER_JUMP:
    case HERO_STATE_DOUBLE_JUMP:
    case HERO_STATE_HELI_JUMP:
    case HERO_STATE_PACK_LONG_JUMP:
    case HERO_STATE_WALL_JUMP:
    case HERO_STATE_WATER_JUMP:
    case HERO_STATE_LEDGE_JUMP:
    case HERO_STATE_BURN_JUMP:
    case HERO_STATE_QUICKSAND_JUMP:
    case HERO_STATE_MAGNET_JUMP:
    case HERO_STATE_BOUNCE_JUMP:
    case HERO_STATE_JUMP_137:
    {
        s32 early_in_state_e;
        s16 launch_frame;
        s32 state_frames;
        u32 st;
        u32 move_state;
        s32 lim;
        s32 press_window;
        if (g_hero.can_chain_high_jump != 0) {
            s32 n = hero_get_step_offset_from_direction_pal();
            if ((n > 0) && ((g_hero.state_timer < n) || (g_hero.frames_since_landing != 0)) && (g_hero.grounded_frames != 0)) {
                if ((g_hero.state.current != HERO_STATE_HIGH_JUMP) || (PadPressedWithin(PAD_CROSS, 6, NULL) != 0)) {
                    s32 go = 1;
                    if ((g_hero.state.current == HERO_STATE_LEDGE_JUMP) || (g_hero.frames_since_landing != 0)) {
                        if (PadPressedWithin(PAD_CROSS, 6, NULL) == 0) {
                            go = 0;
                        }
                    }
                    if (g_hero.state.current == HERO_STATE_HIGH_JUMP) {
                        if (g_hero.frames_since_landing == 0) {
                            go = 0;
                        }
                    }
                    if ((go != 0) && (PadPressedWithin(PAD_MOVE, 4, NULL) != 0) && (g_pad_state.held & PAD_R1)) {
                        hero_set_move_state_l16_pal(HERO_STATE_HIGH_JUMP, 1);
                        break;
                    }
                }
            }
        }
        if ((g_hero.levitator_timer != 0) && ((g_hero.state.current == HERO_STATE_JUMP) || (g_hero.state.current == HERO_STATE_RUN_JUMP)) && (g_hero.state_timer < 0x11)) {
            hero_set_move_state_l16_pal(HERO_STATE_LEVITATOR, 1);
            break;
        }
        if ((g_hero.state.current == HERO_STATE_LEDGE_JUMP) && (g_hero.state_timer >= 0x12) && (g_hero.wall_probe_distance > 0.7f)) {
            g_hero.hide_item = 0;
            g_hero.item_use_locked = 0;
        }
        if ((g_hero.state_timer < 6) && (PadPressedWithin(PAD_R1, 2, NULL) != 0) && ((move_state = g_hero.state.current) != HERO_STATE_PACK_LONG_JUMP) && (move_state != 0xA) && (move_state != 0x12) && (move_state != 0x38) && (move_state != 0x11) && (move_state != 0xE) && (move_state != 0x66)) {
            if ((hero_slot_item_id(3) == ITEM_HELI_PACK) && (g_item_owned_flags[ITEM_HELI_PACK] != 0) && (g_hero.pack_disabled == 0) && (g_hero.motion.forward_speed > PAL_SPEED(PER_SEC(0.9f)))) {
                hero_set_move_state_l16_pal(HERO_STATE_PACK_JUMP, 1);
            } else if ((hero_slot_item_id(3) == ITEM_THRUSTER_PACK) && (g_hero.pack_disabled == 0) && (g_hero.motion.forward_speed > PAL_SPEED(PER_SEC(0.9f))) && (g_hero.long_jump_lockout == 0)) {
                hero_set_move_state_l16_pal(HERO_STATE_PACK_LONG_JUMP, 1);
            }
        }
        if (g_hero.grind_rail != 0) {
            hero_set_move_state_l16_pal(HERO_STATE_GRIND, 1);
            break;
        }
        {
            if (g_hero.jump_max_frames < g_hero.state_timer) {
                if (g_hero.frames_since_landing == 0) {
                    hero_set_move_state_l16_pal(HERO_STATE_FALL, 1);
                    break;
                }
            } else if ((g_hero.frames_since_landing == 0) && ((g_hero.state.current == HERO_STATE_PACK_JUMP) || (g_hero.state.current == HERO_STATE_PACK_LONG_JUMP)) && (g_hero.wall_probe_distance < 0.9f) && (g_hero.wall_hit != 0) && (FastVecLength(g_hero.motion.velocity) > PAL_SPEED(PER_SEC(7)))) {
                f32 a = FastVecLength(g_hero.motion.displacement);
                if ((a < FastVecLength(g_hero.motion.velocity) * 0.5f) && (g_hero.ledge_found == 0) && (g_hero.ground_distance < 2.0f)) {
                    hero_set_move_state_l16_pal(HERO_STATE_WALL_BONK, 1);
                    break;
                }
            }
        }
        early_in_state_e = 0;
        if ((g_hero.state.current == HERO_STATE_DOUBLE_JUMP) && (g_hero.anim_frame < 35.0f)) {
            early_in_state_e = 1;
        }
        launch_frame = g_hero.takeoff_frame;
        state_frames = g_hero.state_timer;
        if (!(launch_frame < state_frames)) {
            break;
        }
        if (state_frames == launch_frame + 1) {
            if (g_hero.velocity_keys_active != 0) {
                f32 frames_left = (f32)(g_hero.velocity_keys_start_frame - state_frames);
                if (frames_left > 0.0f) {
                    AdjustHeroAnimationSpeedForTargetFrame(g_hero.keyed_move_target_frame, frames_left, g_hero.jump_anim_retime_scale, -1.0f);
                }
            } else if (g_hero.state.current != HERO_STATE_DOUBLE_JUMP) {
                EvaluateQuantizedHeight(g_hero.motion.pos, g_hero.motion.velocity, &arc_frames, g_hero.jump_gravity);
                AdjustHeroAnimationSpeedForTargetFrame(g_hero.apex_anim_frame, (f32)arc_frames, g_hero.jump_anim_retime_scale, -1.0f);
                if (g_hero.anim_speed > 1.5f) {
                    g_hero.anim_speed = 1.5f;
                }
            }
            break;
        }
        if ((g_hero.velocity_keys_active != 0) && (state_frames >= g_hero.velocity_keys_start_frame) && (state_frames < g_hero.velocity_keys_end_frame)) {
            f32 frames_left = (f32)(g_hero.keyed_anim_target_frame - g_hero.velocity_keys_start_frame);
            if (frames_left > 0.0f) {
                AdjustHeroAnimationSpeedForTargetFrame(g_hero.apex_anim_frame, frames_left, g_hero.jump_anim_retime_scale, -1.0f);
            }
            break;
        }
        if (g_hero.in_water_frames == 1) {
            hero_play_sound(0xC, 0);
            part_emit_hero_dust_and_debris_pal(3, 0x18, 1);
        }
        {
            u8 landing_ticks = g_hero.frames_since_landing;
            if (landing_ticks != 0) {
                g_hero.frames_since_landing = landing_ticks + 1;
            } else if ((g_hero.air_frames == 0) && (g_hero.past_jump_apex != 0) && (early_in_state_e == 0)) {
                hero_play_footstep_effect_pal();
                g_hero.frames_since_landing = 1;
                g_hero.wall_jump_count = 0;
                if ((g_hero.stick_magnitude < 0.2f) && (g_hero.ground_speed > PAL_SPEED(PER_SEC(2.5f)))) {
                    g_hero.ground_speed = PAL_SPEED(PER_SEC(2.5f));
                }
                hero_set_level_clock_and_bytes(5, 2, 0, 1, 0.016f, 0.002f);
                if (early_in_state_e == 0) {
                    s32 start_frame = FloatToInt(g_hero.jump_land_anim_frame) + 2;
                    if (g_hero.anim_frame < g_hero.target_anim_frame - 1.5f) {
                        set_hero_animation_pal(math_return_argument_l00(hero_moby->next_seq), start_frame, 6.0f);
                    }
                }
            }
        }
        if (g_hero.frames_since_landing != 0) {
            g_hero.anim_speed = 1.0f;
        } else if (g_hero.past_jump_apex != 0) {
            s32 current_state;
            if ((s32)hero_moby->next_frame < FloatToInt(g_hero.jump_land_anim_frame)) {
                if ((g_hero.state.current == HERO_STATE_DOUBLE_JUMP) && (g_hero.anim_frame < 37.0f)) {
                    ApproachValue(&g_hero.anim_speed, 1.0f, PAL_ACCEL(0.15f));
                } else {
                    g_hero.past_apex_frames = FloatToInt(hero_solve_fall_collision_time(60.0f, g_hero.jump_gravity, -1.0f));
                    AdjustHeroAnimationSpeedForTargetFrame(g_hero.target_anim_frame, (f32)g_hero.past_apex_frames, g_hero.jump_anim_retime_scale, PAL_ACCEL(0.2f));
                }
                if (early_in_state_e == 0) {
                    s32 start_frame = FloatToInt(g_hero.jump_land_anim_frame) + 2;
                    if (g_hero.anim_speed > 1.8f) {
                        set_hero_animation_pal(math_return_argument_l00(hero_moby->next_seq), start_frame, (f32)(g_hero.past_apex_frames + 3));
                    }
                }
                if (g_hero.anim_speed < 0.2f) {
                    g_hero.anim_speed = 0.2f;
                }
                if (g_hero.anim_speed > 2.7f) {
                    g_hero.anim_speed = 2.7f;
                }
            }
            current_state = g_hero.state.current;
            if ((current_state == HERO_STATE_RUN_JUMP) && ((g_hero.target_anim_frame - g_hero.anim_frame) > 6.0f) && ((math_return_argument_l00(hero_moby->seq) == 8) || (math_return_argument_l00(hero_moby->seq) == current_state)) && (hero_moby->seq == hero_moby->next_seq) && (g_hero.target_speed < g_hero_walk_speed_ranges_l16[1][1] * 0.002f) && (g_hero.motion.flat_speed < PER_SEC(3))) {
                f32 blend_frames = 7.0f / g_hero.anim_speed;
                s32 at;
                if (blend_frames > 8.0f) {
                    blend_frames = 8.0f;
                }
                at = FloatToInt(g_hero.anim_frame) + 4;
                set_hero_animation_pal(HERO_ANIM_JUMP, at / 2, blend_frames);
                g_hero.state.current = HERO_STATE_JUMP;
            }
            {
                s32 a = FloatToInt(g_hero.anim_frame);
                if (a == FloatToInt(g_hero.target_anim_frame)) {
                    g_hero.anim_speed = 0;
                }
            }
        }
        if (g_hero.frames_since_landing != 0) {
            if (g_hero.state.current == HERO_STATE_PACK_JUMP) {
                if (hero_set_move_state_l16_pal(HERO_STATE_STOP, 0) != 0) {
                    set_hero_animation_pal(HERO_ANIM_STOP_FROM_STEP, 0, -2.0f);
                    FastVecScale(g_hero.motion.momentum, g_hero.motion.momentum, 0.8f);
                }
                break;
            }
            if ((g_hero.on_slip_ground == 0) && (g_hero.move_lock_timer == 0) && (PadPressedWithin(PAD_CROSS, 7, NULL) != 0) && (g_hero.air_frames < 3)) {
                if (!(g_hero.target_speed > g_hero_walk_speed_ranges_l16[0][2])) {
                    hero_set_move_state_l16_pal(HERO_STATE_JUMP, 1);
                } else if (!(FastDiffRots(g_hero.motion.move_yaw, g_hero.motion.rot[2]) < 1.0471976f)) {
                    hero_set_move_state_l16_pal(HERO_STATE_JUMP, 1);
                } else if (g_hero_walk_speed_ranges_l16[1][1] * 0.017f < g_hero.motion.flat_speed) {
                    hero_set_move_state_l16_pal(HERO_STATE_RUN_JUMP, 1);
                } else {
                    hero_set_move_state_l16_pal(HERO_STATE_JUMP, 1);
                }
                break;
            }
        }
        if ((g_hero.frames_since_landing >= 2) && (g_hero.state.current != HERO_STATE_PACK_JUMP)) {
            hero_choose_next_move_after_landing_l01_pal();
        } else if ((g_hero.past_jump_apex != 0) && (g_hero.state_timer >= g_hero.fall_delay_frames) && (g_hero.ground_distance > g_hero.fall_start_distance)) {
            hero_set_move_state_l16_pal(HERO_STATE_FALL, 1);
        }
        if ((g_hero.state.current == HERO_STATE_PACK_LONG_JUMP) && (g_hero.state_timer >= 0x33) && (g_hero.ground_distance > 1.5f)) {
            hero_set_move_state_l16_pal(HERO_STATE_FALL, 1);
            break;
        }
        {
            u32 jump_state = g_hero.state.current;
            s32 ok = 0;
            if ((jump_state == HERO_STATE_JUMP) || (jump_state == HERO_STATE_RUN_JUMP) || (jump_state == HERO_STATE_WALL_JUMP)) {
                ok = 1;
            }
            if ((g_hero.wall_jump_window != 0) && (g_hero.frames_since_landing == 0) && (ok != 0) && ((g_hero.state.current != HERO_STATE_WALL_JUMP) || (g_hero.state_timer >= 0x16)) && (PadPressedWithin(PAD_CROSS, 6, &jump_press_age) != 0) && (jump_press_age < g_hero.state_timer)) {
                hero_set_move_state_l16_pal(HERO_STATE_WALL_JUMP, 1);
                break;
            }
        }
        if (((g_hero.state.current == HERO_STATE_PACK_JUMP) || (g_hero.state.current == HERO_STATE_PACK_LONG_JUMP)) && (g_hero.state_timer >= 0x16) && (g_hero.on_no_walk_moby != 0)) {
            g_hero.glide_min_frames = 0x11;
        }
        st = g_hero.state.current;
        lim = 0x11;
        if (st == HERO_STATE_PACK_LONG_JUMP) {
            lim = 7;
        }
        if ((st == HERO_STATE_DOUBLE_JUMP) && (g_hero.ground_distance > 4.0f)) {
            if ((g_hero.past_jump_apex == 0) && (g_hero.anim_speed < 1.3f)) {
                ApproachValue(&g_hero.anim_speed, 1.3f, PAL_SPEED(0.1f));
            }
            lim = 0xE;
            g_hero.glide_min_frames = lim;
        }
        press_window = g_hero.state_timer - 4;
        if (press_window <= 1) {
            press_window = 2;
        }
        if (press_window >= 0x1A) {
            press_window = 0x19;
        }
        if (!(*(s64 *)&g_hero.wall_jump_speed & 0xFF0000FF00000000LL)) {
            if ((PadPressedWithin(PAD_CROSS, press_window, NULL) != 0) || (g_hero.state.current == HERO_STATE_DOUBLE_JUMP) || (g_hero.state.current == HERO_STATE_HELI_JUMP) || (g_hero.state.current == HERO_STATE_THRUSTER_JUMP)) {
                if ((g_hero.state.current != HERO_STATE_DOUBLE_JUMP) && (g_hero.item_anim_active == 0) && ((g_hero.on_slip_ground == 0) || (g_hero.ground_distance >= 0.4f)) && (g_hero.can_double_jump != 0) && (g_hero.state_timer >= 0xD) && ((g_hero.past_jump_apex == 0) || ((g_hero.ground_distance > 0.7f) && (math_fabs(cam_get_view_space_height((s8 *)g_hero.motion.velocity)) < PAL_SPEED(PER_SEC(5.8f)))))) {
                    hero_set_move_state_l16_pal(HERO_STATE_DOUBLE_JUMP, 1);
                } else if ((g_item_owned_flags[ITEM_HELI_PACK] != 0) && (hero_slot_item_id(3) != ITEM_HYDRO_PACK) && (g_hero.pack_disabled == 0) && (g_pad_state.held & PAD_CROSS) && (lim < g_hero.state_timer) && (g_hero.glide_min_frames < g_hero.state_timer)) {
                    f32 min_height = 0.6f;
                    if ((g_hero.state.current == HERO_STATE_RUN_JUMP) || (g_hero.state.current == HERO_STATE_JUMP)) {
                        min_height = 1.0f;
                    }
                    if (g_hero.state.current == HERO_STATE_DOUBLE_JUMP) {
                        min_height = 1.5f;
                    }
                    if (min_height < g_hero.ground_distance) {
                        hero_set_move_state_l16_pal(HERO_STATE_PACK_GLIDE, 1);
                    }
                }
            }
        }
        if ((FLD(&g_hero, s32, 0x576) != 0) && (g_hero.state.current != HERO_STATE_HIGH_JUMP)) {
            hero_set_move_state_l16_pal(HERO_STATE_LEDGE_HANG_ENTRY, 1);
        }
        break;
    }
    case HERO_STATE_HURT:
        if ((g_hero.anim_frame > 12.5f) && (g_hero.hover_active == 0) && (g_hero.air_frames != 0) && (g_hero.ground_distance > 1.0f)) {
            hero_set_move_state_l16_pal(HERO_STATE_FALL, 1);
            break;
        }
        if (g_hero.state_timer >= 0x17) {
            if (g_hero.health.hp <= 0) {
                if (g_hero.on_burning_ground != 0) {
                    hero_set_move_state_l16_pal(HERO_STATE_BURN_DEATH, 1);
                } else {
                    hero_set_move_state_l16_pal(HERO_STATE_DYING, 1);
                }
            } else if (g_hero.hover_active != 0) {
                hero_set_move_state_l16_pal(HERO_STATE_LEVITATOR, 1);
            } else {
                hero_set_move_state_l16_pal(HERO_STATE_IDLE, 0);
            }
        }
        break;
    case HERO_STATE_SURFACE_HURT:
        if (g_hero.anim_flags & 2) {
            set_hero_animation_pal(HERO_ANIM_SURFACE_HURT_LOOP, 0, 2.0f);
        }
        if ((g_hero.state_timer >= 0x2B) && (g_hero.move_lock_timer == 0)) {
            if (g_hero.health.hp <= 0) {
                hero_set_move_state_l16_pal(HERO_STATE_DYING, 1);
            } else if (hero_set_move_state_l16_pal(HERO_STATE_IDLE, 0) != 0) {
                set_hero_animation_pal(hero_get_weapon_anim_id(0), 0, 11.0f);
            }
        }
        break;
    case HERO_STATE_BIKE_85:
        if ((g_hero.state_timer >= 4) && (g_pad_state.pressed & PAD_TRIANGLE)) {
            hero_start_move_state_walk_or_run(0);
        }
        break;
    case HERO_STATE_LOOK_WITH_WEAPON:
        if ((g_hero.vehicle_mode == HERO_AS_RATCHET) && ((g_hero.item_anim_held == 0) || (g_hero.hide_hero != 0))) {
            if (g_pad_state.held & PAD_R1) {
                set_hero_animation_pal(HERO_ANIM_CROUCH, 0, 7.0f);
            } else {
                set_hero_animation_pal(hero_get_weapon_anim_id(1), 0, 7.0f);
            }
        }
        if (!(g_pad_state.held & PAD_L1)) {
            if (g_hero.state.current == HERO_STATE_LOOK_WITH_WEAPON) {
                s32 anim;
                hero_set_move_state_l16_pal(HERO_STATE_IDLE, 0);
                anim = hero_get_weapon_anim_id(1);
                if (g_hero.moby->next_seq != anim) {
                    set_hero_animation_pal(anim, 0, 7.0f);
                }
            }
            g_underwater_tint_default_l16 = 0;
        }
        break;
    case HERO_STATE_WALLOPER_ATTACK:
        if (((s32)g_hero.items[0].moby != 0) && (g_hero.anim_changing == 0) && (g_hero.anim_frame > 20.0f)) {
            hero_set_move_state_l16_pal(HERO_STATE_IDLE, 0);
        }
        break;
    case HERO_STATE_GLOVE_THROW:
        if (g_hero.anim_frame > 19.0f) {
            if (PadPressedWithin(PAD_CROSS, 0x9, NULL) != 0) {
                if (g_pad_state.held & PAD_R1) {
                    hero_choose_jump_or_roll_move_pal();
                    break;
                }
                hero_set_move_state_l16_pal(HERO_STATE_JUMP, 1);
                break;
            }
        }
        if (g_hero.anim_frame >= 21.0f) {
            hero_set_move_state_l16_pal(HERO_STATE_IDLE, 0);
        }
        break;
    default:
        break;
    }
end:
    if (previous_state_group != g_hero.state.control_mode) {
        hero_clear_tracked_slots();
    }
    previous_state = g_hero.state.prev;
    if (((previous_state == HERO_STATE_FIDGET) && (g_hero.state.current != HERO_STATE_FIDGET_END)) || ((previous_state == HERO_STATE_FIDGET_END) && ((s32)g_hero.fidget_moby != 0))) {
        hero_clear_target_flags();
    }
    if (previous_substate != g_hero.state.step) {
        g_hero.step_frames = 0;
    }
    if (previous_anim != hero_moby->next_seq) {
        g_hero.anim_seq_frames = 0;
    }
}
