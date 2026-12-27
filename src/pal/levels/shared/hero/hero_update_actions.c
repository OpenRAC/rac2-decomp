#include "common.h"
#include "pal_units.h"
#include "moby_classes.h"
#include "enums/level.h"
#include "enums/hero_state.h"
#include "structs/moby.h"
#include "enums/hero_anim.h"
#include "structs/hero_idle_fidget.h"


#include "structs/voice.h"
#include "structs/weapon_row.h"
#include "structs/pad.h"
#include "structs/vector.h"
#include "enums/item_id.h"
#include "structs/hero_attack.h"
#include "structs/hero.h"
#define NULL (0)
#define FLD(base, T, off) (((struct { u8 pad[off]; T v; } *)(base))->v)
extern u8 g_vibration_option[] MACRO_ADDR;
extern u8 g_item_owned_flags[] MACRO_ADDR;
extern s32 g_current_map_index;
extern f32 g_hero_distance_params[][4] MACRO_ADDR;
extern s32 g_hero_extra_animation_id_l22;
extern s32 g_hero_flag_b;
extern f32 g_hero_speed_threshold_l22;
extern s32 g_hero_input_block_flag_l22;
extern s32 g_hero_action_flag_2_l22;
extern s32 g_hero_action_flag_l22;
extern u8 g_hero_particle_params_a_l22[16] __attribute__((sda));
extern u8 g_hero_particle_params_b_l22[16] __attribute__((sda));
extern s32 g_hero_animation_ids_l22[2] __attribute__((sda));
extern HeroIdleFidget g_hero_action_records[];
extern HeroEase g_hero_joint_eases_l22[];
extern HeroAttack g_hero_anim_records[];
extern WeaponRow g_weapon_table_l22[];
extern char g_camera_l22[];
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
void weapon_wheel_init_pal(void *a0);
void UpdateRadialMenuSelection_pal(u8 *object);
int DrawRadialSelectorPanel_pal();
void anim_start_blended_pal(u8 *object, s32 animation, s32 frame, s32 rate);
s32 math_random_int_range(s32 a0, s32 a1);
f32 math_random_float_range(f32 a0, f32 a1);
f32 ApproachValue(f32 *value, f32 target, f32 step);
void vec_clamp_length(f32 *, f32);
void snd_stop_voice(s32 a0);
s32 shop_get_entry_for_state(s32 arg);
u32 math_return_argument_l00(u32 param_1);
void hero_play_footstep_effect_pal(void);
void hero_play_footstep_sound_dust_pal(s32 kind, s32 side, s32 play_sound, s32 duration);
void hero_clear_tracked_slots(void);
float AdjustHeroAnimationSpeedForTargetFrame(f32 arg0, f32 arg1, f32 arg2, f32 arg3);
void part_emit_hero_dust_and_debris_pal(s32 dust, s32 debris, s32 model);
s32 hero_test_reach_blend(f32 *out, f32 scale, f32 amount);
s32 hero_find_ledge_grab_pal(s8 *, s8 *, s8 *);
s32 hero_slot_item_id(s32 index);
void cancel_hero_item_animation_pal(void);
void hero_record_play_counters_pal(void);
s32 moby_is_wrench(u8 *object);
s32 hero_is_turned_past_angle(f32 x);
s32 math_is_below_plane_within_depth(f32 value);
void hero_resolve_stick_direction(s32, f32);
void hero_update_target_speed_pal(void);
s32 hero_play_sound(s32 index, s32 flags);
s32 hero_get_step_offset_from_direction_pal(void);
s32 hero_set_move_state_l22_pal(s32, s32);
void text_play_mode_message(s32 a0);
s32 hero_try_start_transition_pal(void);
s32 hero_try_start_ledge_move(void);
s32 hero_check_fall_transition(void);
s32 ProcessHeroEquippedItemInput_pal(void);
s32 hero_try_start_move_from_buffer_pal(s32 arg0, s32 arg1);
void hero_update_anim_scale_pal(void);
void hero_clear_target_flags(void);
s32 hero_choose_idle_anim_pal(s32 *selected);
void hero_choose_next_move_after_landing_l00_pal(void);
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
f32 hero_find_collision_time(f32 time, f32 acceleration, f32 height);
void hero_set_dust(s16, u8, u8, u8, f32, f32);
void matrix_mul_vec3(f32 *p, s32 flag, f32 x, f32 y, f32 z);
f32 cam_get_view_space_height(s8 *in);
void cam_set_view_space_height(void *dst, void *src, f32 k);
f32 EvaluateQuantizedHeight(f32 *a0, f32 *a1, s32 *out, f32 scale);
void module_call_table_handler(s32 argument);
void ui_show_meter_l00_pal(s32 argument);
f32 math_compute_falling_step_offset(f32 *a0, f32 *a1, s32 *a2, f32 factor);
f32 weapon_compute_shot_launch_speed(f32 *a, f32 *b, f32 *out, f32 d, f32 e);
void moby_switch(u8 *entity, s32 enabled);
s32 PadPressedWithin(u32 mask, s32 arg1, s32 *out);
void *part_spawn_object_relative_particle(s8 *object,void *position,f32 *velocity,s32 *config,s32 flag);
s32 Spline_AdvanceByDistance(void *path, void *out, s32 *index, f32 *offset, s32 wrap, f32 step);
s32 find_nearest_path_point(void *, void *, void *, s32 *, f32 *, s32, f32, f32, f32);
void part_spawn_spark_pairs_l00_pal(void *position,s32 count);
s32 cam_is_look_skipped(void);
s32 hero_apply_hazard_contact_l22_pal(s32);
s32 nearest_rail_point(s8 *, void **, VecQuad *, void *, void *, s32 *, void *, s32, s32);
extern char g_camera_l22[];
extern int coll_sweep_from_object(char *, char *, int, int, float, float, float, int, int);
s32 player_slot_has_object(Moby *a0);
extern void euler_rotation_basis(void *, void *);

/* Per-frame update of the player: checks what the player is doing and moves it to the next action when buttons, hits or timers say so (PAL). */
void hero_update_actions_pal(void) {
    f32 point[4] __attribute__((aligned(16)));
    f32 other_point[4] __attribute__((aligned(16)));
    f32 particle_velocity[4] __attribute__((aligned(16)));
    f32 rot_basis[12] __attribute__((aligned(16)));
    s32 idle_anim;
    s32 unused_press_age;
    s32 spline_index;
    f32 spline_offset;
    void *rail_path;
    void *sp54;
    void *sp58;
    s32 rail_wraps;
    s32 rise_frames_rail_jump;
    s32 rise_frames_flip;
    s32 rise_frames_jump;
    s32 press_age;
    s32 rise_frames_45;
    s32 rise_frames_5b;
    Moby *hero_moby;
    s32 old_action;
    s32 old_step;
    s32 old_anim;
    s32 combo_step;
    s32 previous_state;
    s32 held_buttons;

    hero_moby = g_hero.moby;
    old_action = g_hero.state.control_mode;
    old_step = g_hero.state.step;
    old_anim = hero_moby->next_seq;
    if (hero_apply_hazard_contact_l22_pal(1) != 0) {
        goto end;
    }
    UpdateHeroHeldTarget_pal();
    if (g_hero.health.hp <= 0) {
        if ((g_hero.state.current == HERO_STATE_IDLE) || (g_hero.state.current == HERO_STATE_RUN)) {
            hero_set_move_state_l22_pal(HERO_STATE_DYING, 1);
            goto end;
        }
    }
    if (ProcessHeroEquippedItemInput_pal() != 0) {
        goto end;
    }
    if ((hero_check_fall_transition() != 0) || (hero_try_start_ledge_move() != 0) || (hero_try_start_transition_pal() != 0)) {
        goto end;
    }
    if (((g_pad_state.pressed & PAD_TRIANGLE) || (g_pad_state.pressed_unmasked & PAD_TRIANGLE)) && (g_hero.items[0].switch_lock != 2) && (g_hero_input_block_flag_l22 == 0) && (g_vibration_option[1] == 0) && (g_hero_action_flag_2_l22 >= 8)) {
        if (((g_hero.item_use_locked == 0) || (g_hero.vehicle_mode == HERO_AS_CLANK) || (g_hero.item_select_unlock_timer != 0))
            && ((g_hero.item_select_blocked == 0) || (g_hero.vehicle_mode == HERO_AS_CLANK) || (FLD(&g_hero, s16, 0x1D2) != 0))) {
            switch (g_hero.vehicle_mode) {
            case HERO_AS_RATCHET:
            case HERO_AS_HOLOGUISE:
                if (g_hero.quick_swap_tap_window != 0) {
                    g_hero.item_selector_timer = 0x16;
                } else {
                    g_hero.item_selector_timer = 0xC;
                }
                hud_set_slot_contents(0x23, 0, menu_init_panel_layout_pal, weapon_wheel_update_select_pal, weapon_wheel_draw_pal, 0, 0);
                ui_show_meter_l00_pal(0x12C);
                module_call_table_handler(0x96);
                break;
            case HERO_AS_CLANK:
                hud_set_slot_contents(0x23, 0, weapon_wheel_init_pal, UpdateRadialMenuSelection_pal, DrawRadialSelectorPanel_pal, 0, 0);
                break;
            }
        }
    }
    hero_update_button_hold_timers_pal();
    hero_apply_pending_change_pal();
    if (g_hero.motion.pos[2] < g_hero_speed_threshold_l22) {
        if ((g_hero.ground_distance > 2.0f) && (g_hero.vehicle_mode != HERO_AS_GIANT_CLANK) && (g_hero.state.current != HERO_STATE_FATAL_FALL)) {
            hero_set_move_state_l22_pal(HERO_STATE_FATAL_FALL, 1);
            goto end;
        }
    }
    switch (g_hero.state.current) {
    case HERO_STATE_IDLE:
    {
        s32 notcrouch;
        s32 anim;
        Moby *obj;
        if ((g_pad_state.held & PAD_L1) && (g_hero.item_mode == 0) && (cam_is_look_skipped() == 0)) {
            hero_set_move_state_l22_pal(HERO_STATE_LOOK, 1);
            break;
        }
        hero_clear_queued_anim();
        if (g_hero.hover_active != 0) {
            hero_set_move_state_l22_pal(HERO_STATE_LEVITATOR, 1);
            break;
        }
        notcrouch = g_hero.on_ice_ground == 0;
        {
        s32 one = 1;
        g_hero.lock_no_strafe = 0;
        if (g_hero.items[3].state == HERO_ITEM_READY) {
            obj = g_hero.items[3].moby;
            if (((unsigned char *)obj != NULL) && (obj->anim_flags & MOBY_ANIM_ENDED) && (obj->next_seq != one)) {
                anim_start_blended_pal(obj, one, 0, 6);
            }
            obj = g_hero.items[3].moby2;
            if (((unsigned char *)obj != NULL) && (obj->anim_flags & MOBY_ANIM_ENDED) && (obj->next_seq != 1)) {
                anim_start_blended_pal(obj, 1, 0, 6);
            }
        }
        }
        if ((g_hero_joint_eases_l22[HERO_JOINT_HEAD].rot.f[2] > DEG(35)) || (g_hero_joint_eases_l22[HERO_JOINT_HEAD].rot.f[1] > DEG(25))) {
            obj = g_hero.items[3].moby;
            if (((unsigned char *)obj != NULL) && (obj->next_seq != 1)) {
                anim_start_blended_pal(obj, 1, 0, 0xA);
            }
            obj = g_hero.items[3].moby2;
            if (((unsigned char *)obj != NULL) && (obj->next_seq != 1)) {
                anim_start_blended_pal(obj, 1, 0, 0xA);
            }
        }
        anim = math_return_argument_l00(hero_moby->next_seq);
        if ((anim == shop_get_entry_for_state(0)) && notcrouch) {
            if (hero_choose_idle_anim_pal(&idle_anim) != 0) {
                HeroIdleFidget *idle;
                g_hero.fidget_cooldown = 0x64;
                g_hero.fidget_index = idle_anim;
                idle = &g_hero_action_records[idle_anim];
                idle->wait_timer = idle->wait * 50.0f;
                if (idle->is_state != 0) {
                    hero_set_move_state_l22_pal(HERO_STATE_FIDGET, 1);
                } else {
                    set_hero_animation_pal(idle->anim, 0, PAL_TO_USA_SPEED(12.0f));
                }
            }
        } else if (g_hero.anim_flags & MOBY_ANIM_ENDED) {
            s32 keep = 0;
            if ((g_hero.item_anim_active != 0) && (g_hero.item_anim_held != 0) && ((g_hero.moby->next_seq == g_hero.item_hold_anim) || (g_hero.held_item_anim_blend[0] != 0))) {
                keep = 1;
            }
            if (keep == 0) {
                g_hero.item_anim_active = 0;
                if (shop_get_entry_for_state(0) == HERO_ANIM_IDLE_HURT) {
                    set_hero_animation_pal(shop_get_entry_for_state(0), 0, 15.0f);
                } else {
                    set_hero_animation_pal(shop_get_entry_for_state(0), 0, -2.0f);
                }
            }
        }
        if (g_hero.state_timer >= 0x9) {
            Moby *o2 = g_hero.items[3].moby2;
            if ((o2 != NULL) && (o2->next_seq == 1) && (fast_dec_word_timer(&g_hero.slot3_anim_timer) != 0) && (g_hero_joint_eases_l22[HERO_JOINT_HEAD].rot.f[2] < DEG(32)) && (g_hero_joint_eases_l22[HERO_JOINT_HEAD].rot.f[1] < DEG(20)) && (g_hero.items[3].state == HERO_ITEM_READY)) {
                g_hero.slot3_anim_timer = math_random_int_range(0x5C, 0xE1);
                hero_set_linked_objects_anim_pal();
            }
        }
        if ((g_hero.item_anim_active != 0) && (g_hero.anim_changing == 0) && (g_hero.item_anim_held != 0) && (g_hero.item_near_wall == 0)) {
            s32 slot = hero_slot_item_id(0);
            if (slot != g_hero.item_anim_item_id) {
                cancel_hero_item_animation_pal();
            } else {
                s32 want = (&g_weapon_table_l22[g_item_slot_to_record[slot]])->fire_anim;
                if (g_hero.moby->next_seq != want) {
                    if (g_hero.held_item_anim_blend[0] != 0) {
                        g_hero.item_anim_fade = 1;
                    }
                    g_hero.item_hold_anim = want;
                    set_hero_animation_pal(want, 0, -4.0f);
                }
            }
        }
        hero_resolve_stick_direction(0, 1.0f);
        if ((g_hero.on_slip_ground != 0) && (g_hero.frames_off_ground == 0)) {
            hero_set_move_state_l22_pal(HERO_STATE_SLIP, 1);
            break;
        }
        if ((g_hero.air_frames >= 4) && (g_hero.ground_distance > 0.4f)) {
            if ((g_hero.state.prev != HERO_STATE_PACK_GLIDE) || (g_hero.state_timer >= 0xC)) {
                hero_set_move_state_l22_pal(HERO_STATE_FALL, 1);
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
        if ((g_hero.magnet_mode == 1) && (g_hero_flag_b == 0) && (PadPressedWithin(PAD_CROSS, 6, NULL) != 0)) {
            hero_set_move_state_l22_pal(HERO_STATE_MAGNET_JUMP, 1);
            break;
        }
        if ((g_pad_state.held & PAD_R1) && (g_hero.grounded_frames != 0)) {
            if ((g_hero.moby->next_seq != HERO_ANIM_WRENCH_THROW) || (g_hero.anim_frame >= 108.0f)) {
                hero_set_move_state_l22_pal(HERO_STATE_CROUCH, 1);
                break;
            }
        }
        if (g_hero.grind_rail != 0) {
            hero_set_move_state_l22_pal(HERO_STATE_GRIND, 1);
            break;
        }
        if ((g_hero.on_ice_ground != 0) && (g_hero.ground_slope > DEG(5))) {
            hero_set_move_state_l22_pal(HERO_STATE_ICE_RUN, 1);
            break;
        }
        {
            s32 go = 1;
            s32 turned;
            if (((g_hero.state.prev == HERO_STATE_LOOK) || (g_hero.state.prev == HERO_STATE_LOOK_WITH_WEAPON)) && (g_hero.state_timer < 0x14) && (g_hero.magnet_mode != 1)) {
                hero_resolve_stick_direction(0, 1.0f);
                if ((FastDiffRots(g_hero.motion.move_yaw, FLD(g_camera_l22, f32, 0x158)) > DEG(70)) && (fast_vec_dist(g_hero.motion.pos, g_camera_l22 + 0x140) < 2.5f)) {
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
                hero_set_move_state_l22_pal(HERO_STATE_RUN, 1);
            }
        }
        break;
    }
    case HERO_STATE_FIDGET:
        if ((g_pad_state.held & PAD_L1) && (g_hero.item_mode == 0) && (cam_is_look_skipped() == 0)) {
            hero_set_move_state_l22_pal(HERO_STATE_LOOK, 1);
            break;
        }
        if ((g_hero.air_frames != 0) || ((held_buttons = g_pad_state.held) & PAD_CROSS) || (held_buttons & 8)) {
            hero_set_move_state_l22_pal(HERO_STATE_FIDGET_END, 1);
            break;
        }
        hero_update_target_speed_pal();
        if (g_hero.target_speed > 0.0f) {
            hero_set_move_state_l22_pal(HERO_STATE_FIDGET_END, 1);
            break;
        }
        if (g_hero.anim_flags & MOBY_ANIM_ENDED) {
            hero_clear_target_flags();
            hero_set_move_state_l22_pal(HERO_STATE_IDLE, 1);
        }
        break;
    case HERO_STATE_FIDGET_END:
        if (g_hero.state_timer < 8) {
            break;
        }
        hero_clear_target_flags();
        if (g_hero.air_frames != 0) {
            hero_set_move_state_l22_pal(HERO_STATE_FALL, 1);
            break;
        }
        if (hero_try_start_move_from_buffer_pal(6, 0) != 0) {
            break;
        }
        if (g_pad_state.held & PAD_R1) {
            hero_set_move_state_l22_pal(HERO_STATE_CROUCH, 1);
            break;
        }
        hero_update_target_speed_pal();
        if (g_hero.target_speed > 0.0f) {
            hero_set_move_state_l22_pal(HERO_STATE_RUN, 1);
            break;
        }
        hero_set_move_state_l22_pal(HERO_STATE_IDLE, 1);
        break;
    case HERO_STATE_DYING:
    case HERO_STATE_CLANK_DYING:
    case HERO_STATE_GIANT_CLANK_DYING:
    case HERO_STATE_DROWN:
    case HERO_STATE_ELECTRIC_DEATH:
    case HERO_STATE_DYING_UNDERWATER:
        if ((g_hero.anim_flags & MOBY_ANIM_ENDED) || (g_hero.death_anim_held != 0)) {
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
    case HERO_STATE_FREEZE_IN_WATER:
        if (g_hero.state_timer < 0xB8) {
            break;
        }
        hero_record_play_counters_pal();
        return;
    case HERO_STATE_SWIM:
    case HERO_STATE_HYDRO_PACK_DASH:
    {
        u32 move_state = g_hero.state.current;
        if (move_state == HERO_STATE_SWIM) {
            f32 h;
            g_hero.anim_speed = g_hero.ground_speed * 12.5f;
            if (g_hero.anim_speed < 0.25f) {
                g_hero.anim_speed = 0.25f;
            }
            if (g_hero.anim_speed > 0.75f) {
                g_hero.anim_speed = 0.75f;
            }
            if ((g_hero.state.current == move_state) && !(g_pad_state.held & (PAD_CROSS | PAD_SQUARE)) && ((h = g_hero.anim_frame) > 9.0f) && (h < 19.0f) && (g_hero.state.step != 1) && (g_hero.stick_magnitude < 0.1f) && (g_hero.ground_speed < PAL_SPEED(PER_SEC(2)))) {
                hero_set_move_state_l22_pal(HERO_STATE_SWIM_IDLE, 1);
                break;
            }
        }
        if ((g_hero.pack_disabled == 0) && (g_pad_state.held & (PAD_R2 | PAD_R1))) {
            if ((g_hero.state.current == HERO_STATE_SWIM) && (g_hero.state_timer >= 0x12)) {
                hero_set_move_state_l22_pal(HERO_STATE_HYDRO_PACK_DASH, 1);
                break;
            }
        } else if (g_hero.state.current == HERO_STATE_HYDRO_PACK_DASH) {
            if (g_hero.stick_magnitude > 0.5f) {
                hero_set_move_state_l22_pal(HERO_STATE_SWIM, 1);
                break;
            }
        }
        if (g_hero.state.current == HERO_STATE_HYDRO_PACK_DASH) {
            s32 pad = g_pad_state.held;
            if (!(pad & 0xC0) && (g_hero.state.step != 1) && (g_hero.stick_magnitude < 0.7f) && !(pad & 0xA)) {
                hero_set_move_state_l22_pal(HERO_STATE_SWIM_IDLE, 1);
            }
        }
        break;
    }
    case HERO_STATE_SWIM_IDLE:
    {
        s32 pad;
        if ((g_hero.anim_flags & MOBY_ANIM_ENDED) && (g_hero.moby->next_seq != HERO_ANIM_SWIM_IDLE)) {
            set_hero_animation_pal(HERO_ANIM_SWIM_IDLE, 0, 9.0f);
        }
        if ((g_hero.stick_magnitude > 0.2f) || ((pad = g_pad_state.held) & (PAD_CROSS | PAD_SQUARE)) || ((g_hero.pack_disabled == 0) && (pad & 0xA))) {
            if (g_hero.pack_disabled != 0) {
                hero_set_move_state_l22_pal(HERO_STATE_SWIM, 1);
            } else if (g_pad_state.held & (PAD_R2 | PAD_R1)) {
                hero_set_move_state_l22_pal(HERO_STATE_HYDRO_PACK_DASH, 1);
            } else {
                hero_set_move_state_l22_pal(HERO_STATE_SWIM, 1);
            }
        }
        break;
    }
    case HERO_STATE_WATER_SURFACE_ENTRY:
        if ((g_hero.jump_lockout_timer == 0) && (PadPressedWithin(PAD_CROSS, 7, NULL) != 0) && (g_hero.state_timer >= 0x9)) {
            hero_set_move_state_l22_pal(HERO_STATE_WATER_JUMP, 1);
            break;
        }
        g_hero.item_select_blocked = 1;
        if ((g_hero.dive_lockout == 0) && (FLD(FLD(g_hero.moby, u8 *, 0x24), s32, 0x134) != 0)) {
            if ((PadPressedWithin(PAD_SQUARE, 6, NULL) != 0) || ((g_hero.pack_disabled == 0) && (PadPressedWithin(PAD_R2 | PAD_R1, 6, NULL) != 0))) {
                if (g_hero.pack_disabled != 0) {
                    hero_set_move_state_l22_pal(HERO_STATE_SWIM, 1);
                } else if (g_pad_state.held & (PAD_R2 | PAD_R1)) {
                    hero_set_move_state_l22_pal(HERO_STATE_HYDRO_PACK_DASH, 1);
                } else {
                    hero_set_move_state_l22_pal(HERO_STATE_SWIM, 1);
                }
                break;
            }
        }
        if ((g_hero.wading != 0) && (g_hero.water_depth < 0.4f) && (hero_set_move_state_l22_pal(HERO_STATE_IDLE, 0) != 0)) {
            set_hero_animation_pal(shop_get_entry_for_state(0), 0, 15.0f);
        }
        if ((g_hero.stick_magnitude > 0.2f) && (g_hero.state_timer >= 0x9)) {
            hero_set_move_state_l22_pal(HERO_STATE_WATER_SURFACE_MOVE, 1);
        }
        break;
    case HERO_STATE_WATER_SURFACE_MOVE:
        if ((g_hero.jump_lockout_timer == 0) && (PadPressedWithin(PAD_CROSS, 7, NULL) != 0)) {
            hero_set_move_state_l22_pal(HERO_STATE_WATER_JUMP, 1);
            break;
        }
        if ((g_hero.dive_lockout == 0) && (FLD(FLD(g_hero.moby, u8 *, 0x24), s32, 0x134) != 0) && (PadPressedWithin(PAD_SQUARE, 6, NULL) != 0)) {
            if (g_hero.pack_disabled != 0) {
                hero_set_move_state_l22_pal(HERO_STATE_SWIM, 1);
            } else if (g_pad_state.held & (PAD_R2 | PAD_R1)) {
                hero_set_move_state_l22_pal(HERO_STATE_HYDRO_PACK_DASH, 1);
            } else {
                hero_set_move_state_l22_pal(HERO_STATE_SWIM, 1);
            }
            break;
        }
        if ((g_hero.wading != 0) && (g_hero.water_depth < 0.7f)) {
            hero_set_move_state_l22_pal(HERO_STATE_WADE, 0);
            set_hero_animation_pal(HERO_ANIM_WADE, 0, 14.0f);
            g_hero.motion.velocity[2] = 0;
            g_hero.motion.displacement[2] = 0;
        }
        if ((g_hero.stick_magnitude < 0.1f) && (g_hero.ground_speed == 0.0f) && (g_hero.surface_still_timer == 0)) {
            hero_set_move_state_l22_pal(HERO_STATE_WATER_SURFACE_ENTRY, 1);
        }
        break;
    case HERO_STATE_SWIM_HURT:
        if (g_hero.health.hp <= 0) {
            hero_set_move_state_l22_pal(HERO_STATE_DROWN, 1);
            set_hero_animation_pal(HERO_ANIM_DROWN, 0x28, 15.0f);
        } else if (g_hero.anim_flags & MOBY_ANIM_ENDED) {
            hero_set_move_state_l22_pal(HERO_STATE_SWIM_IDLE, 1);
        } else if (g_hero.state_timer >= 0x2B) {
            hero_set_move_state_l22_pal(HERO_STATE_SWIM_IDLE, 0);
        }
        break;
    case HERO_STATE_WATER_SURFACE_HURT:
        if (g_hero.health.hp <= 0) {
            hero_set_move_state_l22_pal(HERO_STATE_DROWN, 1);
            set_hero_animation_pal(HERO_ANIM_DROWN, 0x25, 15.0f);
        } else if (g_hero.state_timer >= 0x2B) {
            hero_set_move_state_l22_pal(HERO_STATE_WATER_SURFACE_ENTRY, 0);
        }
        break;
    case HERO_STATE_LOOK:
    {
        u8 *p;
        s32 ok;
        s32 late;
        s32 anim;
        if ((g_hero.vehicle_mode == HERO_AS_RATCHET) && ((g_hero.item_anim_held == 0) || (g_hero.hide_hero != 0))) {
            if (g_pad_state.held & PAD_R1) {
                set_hero_animation_pal(HERO_ANIM_CROUCH, 0, 7.0f);
            } else {
                s32 a = shop_get_entry_for_state(1);
                if (g_hero.moby->next_seq != a) {
                    set_hero_animation_pal(a, 0, 7.0f);
                }
            }
        }
        p = g_hero.items[0].moby;
        ok = 1;
        if ((p != NULL) && (moby_is_wrench(p) != 0)) {
            if (FLD(p, u8, 0x20) != 0) {
                ok = 0;
            }
        }
        late = 0;
        if (g_hero.hide_hero == 0) {
            late = g_hero.state_timer >= 0x1A;
        }
        if ((!(g_pad_state.held & PAD_L1) && ok) || late) {
            if (g_hero.vehicle_mode != HERO_AS_RATCHET) {
                text_play_mode_message(0);
            } else if (g_pad_state.held & PAD_R1) {
                hero_set_move_state_l22_pal(HERO_STATE_CROUCH, 1);
            } else {
                hero_set_move_state_l22_pal(HERO_STATE_IDLE, 0);
                anim = shop_get_entry_for_state(1);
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
                hero_set_move_state_l22_pal(HERO_STATE_IDLE, 0);
            } else {
                hero_set_move_state_l22_pal(HERO_STATE_IDLE, 1);
            }
        }
        break;
    case HERO_STATE_WRENCH_SLAM:
    {
        HeroAttack *rec;
        s32 frames;
        if (g_hero.state.current == HERO_STATE_WRENCH_SLAM) {
            s32 n = FloatToInt(hero_find_collision_time(60.0f, 0.052f, -1.0f));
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
        rec = &g_hero_anim_records[g_hero.attack_record];
        frames = (FloatToInt(g_hero.anim_frame) - rec->buffer_frame) * 2;
        if ((f32)rec->jump_frame < g_hero.anim_frame) {
            if (g_hero.anim_changing != 0) {
                break;
            }
            if (PadPressedWithin(PAD_CROSS, frames, NULL) != 0) {
                if (!(g_pad_state.held & PAD_R1)) {
                    hero_set_move_state_l22_pal(HERO_STATE_JUMP, 1);
                    break;
                }
                if (hero_choose_jump_or_roll_move_pal() != 0) {
                    break;
                }
            }
        }
        if ((g_hero.anim_changing == 0) && ((f32)rec->end_frame < g_hero.anim_frame)) {
            hero_set_move_state_l22_pal(HERO_STATE_IDLE, 0);
        }
        break;
    }
    case HERO_STATE_WRENCH_COMBO:
    case HERO_STATE_WRENCH_THROW:
    {
        HeroAttack *rec = &g_hero_anim_records[g_hero.attack_record];
        s32 frames = (FloatToInt(g_hero.anim_frame) - rec->buffer_frame) * 2;
        u32 move_state = g_hero.state.current;
        s32 lim;
        f32 h;
        if (move_state == HERO_STATE_WRENCH_THROW) {
            frames = 7;
        }
        if ((f32)rec->jump_frame < g_hero.anim_frame) {
            if (g_hero.anim_changing != 0) {
                goto tail13;
            }
            if ((move_state != HERO_STATE_WRENCH_THROW) || (g_hero.magnet_mode != 1)) {
                if (PadPressedWithin(PAD_CROSS, frames, NULL) != 0) {
                    if (!(g_pad_state.held & PAD_R1)) {
                        hero_set_move_state_l22_pal(HERO_STATE_JUMP, 1);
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
                hero_set_move_state_l22_pal(HERO_STATE_RUN, 0);
                set_hero_animation_pal(HERO_ANIM_WALK, g_hero_animation_ids_l22[g_hero.state.step], 11.0f);
                break;
            }
            if (g_hero.anim_changing == 0) {
                lim = rec->end_frame;
                h = g_hero.anim_frame;
                if ((f32)lim < h) {
                    if (g_hero.stick_magnitude > 0.8f) {
                        hero_set_move_state_l22_pal(HERO_STATE_RUN, 1);
                        break;
                    }
                    if ((f32)(lim + 5) < h) {
                        hero_set_move_state_l22_pal(HERO_STATE_IDLE, 0);
                        break;
                    }
                    if (g_hero.anim_flags & MOBY_ANIM_ENDED) {
                        hero_set_move_state_l22_pal(HERO_STATE_IDLE, 0);
                    }
                    break;
                }
            }
        }
    tail13:
        if (g_hero.state.current == HERO_STATE_WRENCH_THROW) {
            if (g_hero.items[0].item_id != ITEM_WRENCH) {
                hero_set_move_state_l22_pal(HERO_STATE_IDLE, 1);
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
                    hero_set_move_state_l22_pal(HERO_STATE_JUMP, 1);
                    break;
                }
                if (hero_choose_jump_or_roll_move_pal() != 0) {
                    break;
                }
            }
        }
        if ((g_hero.anim_changing == 0) && (g_hero.anim_frame > 37.0f)) {
            hero_set_move_state_l22_pal(HERO_STATE_IDLE, 0);
            set_hero_animation_pal(shop_get_entry_for_state(0), 0, 12.0f);
            break;
        }
    tail83:
        if ((g_hero.state.current == HERO_STATE_WRENCH_THROW) && (g_hero.state_timer >= 0x54) && (g_hero.queued_anim_frame < 0x1A)) {
            hero_set_anim_mode_pal(2);
            g_hero.queued_anim_frame = 0x1A;
        }
        break;
    case HERO_STATE_WALL_BONK:
        if (g_hero.anim_flags & MOBY_ANIM_ENDED) {
            hero_set_move_state_l22_pal(HERO_STATE_IDLE, 1);
        }
        break;
    case HERO_STATE_RUN:
    case HERO_STATE_ICE_RUN:
    case HERO_STATE_WADE:
    {
        s32 n;
        s32 turned;
        u32 move_state;
        if ((g_hero.run_start_blending != 0) && ((hero_moby->anim_time > 0.9f) || (hero_moby->seq != 0xFF))) {
            g_hero.run_start_blending = 0;
        }
        if ((g_hero.on_slip_ground != 0) && (g_hero.frames_off_ground == 0)) {
            hero_set_move_state_l22_pal(HERO_STATE_SLIP, 1);
            break;
        }
        if ((g_hero.air_frames >= 4) && ((g_hero.state.prev_control_mode != HERO_MODE_WATER_SURFACE) || (g_hero.wading == 0)) && (g_hero.ground_distance > 1.35f) && (hero_check_step_ahead_pal() == 0)) {
            hero_set_move_state_l22_pal(HERO_STATE_FALL, 1);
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
                    hero_set_move_state_l22_pal(HERO_STATE_RUN_JUMP, 1);
                } else {
                    hero_set_move_state_l22_pal(HERO_STATE_JUMP, 1);
                }
            } else {
                hero_set_move_state_l22_pal(HERO_STATE_JUMP, 1);
            }
            break;
        }
        if (g_hero.air_frames != 0) {
            break;
        }
        if (((g_hero.on_ice_ground == 0) || ((g_hero.motion.flat_speed < PAL_SPEED(PER_SEC(2))) && (g_hero.ground_slope < DEG(5)))) && (g_pad_state.held & PAD_L1) && (g_hero.item_mode == 0) && (cam_is_look_skipped() == 0)) {
            hero_set_move_state_l22_pal(HERO_STATE_LOOK, 1);
            break;
        }
        if (g_pad_state.held & PAD_R1) {
            hero_set_move_state_l22_pal(HERO_STATE_CROUCH, 1);
            break;
        }
        if ((g_hero.on_ice_ground != 0) && (g_hero.state.current == HERO_STATE_ICE_RUN)) {
            f32 speed = vec_length_xy(g_hero.motion.displacement);
            s32 anim;
            if ((g_hero.stick_magnitude < 0.17f) && ((g_hero.moby->next_seq == HERO_ANIM_ICE_RUN) || (((anim = g_hero.moby->next_seq) == shop_get_entry_for_state(0)) && (g_hero.ground_slope > DEG(5)))) && (g_hero.stick_idle_frames >= 8) && (g_hero.anim_changing == 0)) {
                set_hero_animation_pal(HERO_ANIM_ICE_STOP, 0, 12.0f);
            } else if ((g_hero.stick_magnitude > 0.3f) && (g_hero.moby->next_seq != HERO_ANIM_ICE_RUN) && (g_hero.anim_changing == 0)) {
                set_hero_animation_pal(HERO_ANIM_ICE_RUN, 0, 12.0f);
            } else if ((g_hero.moby->next_seq == HERO_ANIM_ICE_STOP) && (g_hero.anim_changing == 0) && (g_hero.stick_magnitude < 0.17f) && (g_hero.ground_slope < DEG(5)) && (speed < 0.034f)) {
                set_hero_animation_pal(shop_get_entry_for_state(0), 0, 17.0f);
            }
        }
        move_state = g_hero.state.current;
        if ((move_state == HERO_STATE_RUN) || (move_state == HERO_STATE_CHARGE_BOOTS)) {
            if (g_hero.on_ice_ground != 0) {
                hero_set_move_state_l22_pal(HERO_STATE_ICE_RUN, 1);
            }
        } else if (move_state == HERO_STATE_ICE_RUN) {
            if (g_hero.on_ice_ground == 0) {
                hero_set_move_state_l22_pal(HERO_STATE_RUN, 1);
            }
        }
        move_state = g_hero.state.current;
        if (move_state == HERO_STATE_RUN) {
            if (g_hero.wading != 0) {
                hero_set_move_state_l22_pal(HERO_STATE_WADE, 1);
            }
        } else if (move_state == HERO_STATE_WADE) {
            if (g_hero.wading == 0) {
                hero_set_move_state_l22_pal(HERO_STATE_RUN, 1);
            }
        }
        if (g_hero.grind_rail != 0) {
            hero_set_move_state_l22_pal(HERO_STATE_GRIND, 1);
            break;
        }
        turned = hero_is_turned_past_angle(DEG(2));
        move_state = g_hero.state.current;
        if (move_state == HERO_STATE_RUN) {
            if (((g_hero.stick_magnitude < 0.17f) || (g_hero.move_lock_timer != 0)) && (turned == 0) && ((FLD(&g_hero, s32, 0x40D) == 0) || (math_fabs(g_hero.motion.yaw_error) < DEG(1)))) {
                s32 anim;
                if (hero_try_start_grab_pal() != 0) {
                    break;
                }
                if (hero_set_move_state_l22_pal(HERO_STATE_IDLE, 0) == 0) {
                    break;
                }
                vec_clamp_length(g_hero.motion.momentum, 0.030000001f);
                if (g_hero.ground_speed > 0.030000001f) {
                    g_hero.ground_speed = 0.030000001f;
                }
                anim = shop_get_entry_for_state(1);
                if (anim == HERO_ANIM_IDLE_HURT) {
                    set_hero_animation_pal(HERO_ANIM_IDLE_HURT, 0, 12.0f);
                } else {
                    set_hero_animation_pal(anim, 0, -1.0f);
                }
            } else {
                hero_update_anim_scale_pal();
            }
        } else if (move_state == HERO_STATE_ICE_RUN) {
            if ((g_pad_state.no_direction != 0) && (vec_length_xy(g_hero.motion.velocity) < 0.001f) && (g_hero.ground_slope < DEG(5)) && (hero_set_move_state_l22_pal(HERO_STATE_IDLE, 0) != 0)) {
                set_hero_animation_pal(shop_get_entry_for_state(0), 0, 14.0f);
            }
            if (hero_moby->next_seq == 0x37) {
                g_hero.anim_speed = (1.0f - g_hero.run_blend) * 2.0f;
                if (g_hero.anim_speed > 1.7f) {
                    g_hero.anim_speed = 1.7f;
                }
                if (g_hero.anim_speed < 0.75f) {
                    g_hero.anim_speed = 0.75f;
                }
            } else if (hero_moby->next_seq == 0x66) {
                g_hero.anim_speed = g_hero.motion.full_speed * 8.333334f;
                if (g_hero.anim_speed > 1.1f) {
                    g_hero.anim_speed = 1.1f;
                }
                if (g_hero.anim_speed < 0.3f) {
                    g_hero.anim_speed = 0.3f;
                }
            }
        } else if (move_state == HERO_STATE_WADE) {
            if ((g_pad_state.no_direction != 0) && (vec_length_xy(g_hero.motion.velocity) < 0.064f) && (hero_set_move_state_l22_pal(HERO_STATE_IDLE, 0) != 0)) {
                set_hero_animation_pal(shop_get_entry_for_state(0), 0, 14.0f);
            }
            g_hero.anim_speed = g_hero.motion.full_speed * 29.166668f;
            if (g_hero.anim_speed < 0.6f) {
                g_hero.anim_speed = 0.6f;
            }
            if (g_hero.anim_speed > 1.05f) {
                g_hero.anim_speed = 1.05f;
            }
        }
        break;
    }
    case HERO_STATE_CHARGE_BOOTS:
    {
        s32 one = 1;
        s32 flag = 0;
        if (g_hero.magnet_mode != 0) {
            flag = 1;
        }
        if (!(g_pad_state.held & PAD_R1)) {
            if (g_hero.state_timer >= 0x33) {
                flag = one;
            }
        }
        if (g_hero.item_anim_active != 0) {
            flag = one;
        }
        if (flag != 0) {
            if (g_hero.saved_item[1] != 0) {
                g_hero.restore_item[1] = one;
            }
            hero_play_sound(9, 0);
            g_hero.move_lock_timer = 0x19;
            hero_set_move_state_l22_pal(HERO_STATE_STOP, 0);
            set_hero_animation_pal(HERO_ANIM_STOP, 4, 9.0f);
        } else {
            if (g_hero.wall_hit != 0) {
                f32 a = FastVecLength(g_hero.motion.displacement);
                if (a < FastVecLength(g_hero.motion.velocity) * 0.75f) {
                    hero_set_move_state_l22_pal(HERO_STATE_WALL_BONK, 1);
                    break;
                }
                if (hero_test_reach_blend(NULL, 1.0f, 1.25f) != 0) {
                    hero_set_move_state_l22_pal(HERO_STATE_WALL_BONK, 1);
                    break;
                }
            }
            *(VecQuad *)particle_velocity = 0;
            particle_velocity[0] = -PAL_SPEED(PER_SEC(5));
            moby_transform_joint_to_world(g_hero.moby, 0x16, point);
            moby_transform_joint_to_world(g_hero.moby, 0x17, other_point);
            part_spawn_object_relative_particle(g_hero.moby, point, particle_velocity, (s32 *)g_hero_particle_params_a_l22, 1);
            part_spawn_object_relative_particle(g_hero.moby, point, particle_velocity, (s32 *)g_hero_particle_params_b_l22, 1);
            part_spawn_object_relative_particle(g_hero.moby, other_point, particle_velocity, (s32 *)g_hero_particle_params_a_l22, 1);
            part_spawn_object_relative_particle(g_hero.moby, other_point, particle_velocity, (s32 *)g_hero_particle_params_b_l22, 1);
        }
        break;
    }
    case HERO_STATE_APPROACH_TARGET_POSE:
        if (vec_distance_xy(g_hero.motion.pos, g_hero.target_pose) < 0.2f) {
            if ((g_hero.motion.full_speed < PAL_SPEED(0.045f)) && (FastDiffRots(g_hero.motion.rot[2], g_hero.target_pose[3]) < DEG(2))) {
                hero_set_move_state_l22_pal(HERO_STATE_AT_TARGET_POSE, 1);
                break;
            }
            if ((g_hero.vehicle_mode != HERO_AS_RATCHET) && (g_hero.motion.full_speed >= PAL_SPEED(0.045f))) {
                hero_set_move_state_l22_pal(HERO_STATE_BRAKE_AT_TARGET_POSITION, 1);
            }
        } else {
            hero_update_anim_scale_pal();
        }
        break;
    case HERO_STATE_BRAKE_AT_TARGET_POSITION:
        if (g_hero.anim_flags & MOBY_ANIM_ENDED) {
            hero_set_move_state_l22_pal(HERO_STATE_APPROACH_TARGET_POSE, 1);
        }
        break;
    case HERO_STATE_AT_TARGET_POSE:
        if ((g_hero.anim_flags & MOBY_ANIM_ENDED) || (g_hero.target_pose_quick != 0)) {
            hero_set_move_state_l22_pal(HERO_STATE_IDLE, 1);
        }
        if (vec_distance_xy(g_hero.motion.pos, g_hero.target_pose) > 0.2f) {
            hero_set_move_state_l22_pal(HERO_STATE_APPROACH_TARGET_POSE, 1);
        }
        break;
                case HERO_STATE_QUICKSAND_STUCK:
                    combo_step = g_hero.sink_jump_count;
                    if ((combo_step < 3) && (((combo_step * 6) + 0x8) < g_hero.state_timer) && (PadPressedWithin(0x40, 6, &unused_press_age) != 0)) {
                        hero_set_move_state_l22_pal(HERO_STATE_QUICKSAND_JUMP, 1);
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
                case HERO_STATE_CLANK_BURN_DEATH:
                    if (g_hero.motion.pos[2] < (g_hero.sink_surface_z - 0.8f)) {
                        hero_record_play_counters_pal();
                        return;
                    }
                    if (g_hero.state_timer < 0x7E) {
                        break;
                    }
                    hero_record_play_counters_pal();
                    return;
    case HERO_STATE_MAGNET_ATTACK:
        if ((f32)g_hero_anim_records[g_hero.attack_record].end_frame < g_hero.anim_frame) {
            hero_set_move_state_l22_pal(HERO_STATE_IDLE, 1);
        }
        break;
    case HERO_STATE_SLIDE:
        if (((g_hero.on_slide_ground == 0) && (g_hero.slide_timer == 0)) || (g_hero.ground_distance > 1.0f)) {
            s32 slot = g_hero.sound_slots[2];
            if (slot != -1) {
                VoicePoolRow *ent = VOICE_ROW(slot);
                if (((s32)ent->voice.moby == (s32)g_hero.moby) && (ent->voice.state != VOICE_FREE)) {
                    snd_stop_voice(slot);
                }
            }
            g_hero.sound_slots[2] = -1;
            if (hero_set_move_state_l22_pal(HERO_STATE_IDLE, 0) != 0) {
                set_hero_animation_pal(shop_get_entry_for_state(0), 0, 14.0f);
                vec_copy(g_hero.motion.momentum, g_hero.motion.platform_carry);
            }
        }
        break;
    case HERO_STATE_STOP:
        if ((g_pad_state.held & PAD_L1) && (g_hero.item_mode == 0) && (cam_is_look_skipped() == 0)) {
            hero_set_move_state_l22_pal(HERO_STATE_LOOK, 1);
            break;
        }
        if (g_hero.move_lock_timer == 0) {
            if (g_pad_state.pressed & PAD_CROSS) {
                hero_set_move_state_l22_pal(HERO_STATE_JUMP, 1);
                break;
            }
            if (g_pad_state.held & PAD_R1) {
                hero_set_move_state_l22_pal(HERO_STATE_CROUCH, 1);
                break;
            }
        }
        if ((g_hero.air_frames >= 8) && (g_hero.ground_distance > 0.3f)) {
            hero_set_move_state_l22_pal(HERO_STATE_FALL, 1);
            break;
        }
        if (g_hero.anim_flags & MOBY_ANIM_ENDED) {
            hero_set_move_state_l22_pal(HERO_STATE_IDLE, 1);
            break;
        }
        if (g_hero.grind_rail != 0) {
            hero_set_move_state_l22_pal(HERO_STATE_GRIND, 1);
            break;
        }
        if (!(g_hero.stick_magnitude > 0.2f) || (g_hero.move_lock_timer != 0)) {
            break;
        }
        if (shop_get_entry_for_state(0) != 0x51) {
            if (g_hero.ground_speed == 0.0f) {
                hero_set_move_state_l22_pal(HERO_STATE_IDLE, 0);
                break;
            }
        } else if ((g_hero.anim_frame > 10.0f) && (hero_set_move_state_l22_pal(HERO_STATE_IDLE, 0) != 0)) {
            set_hero_animation_pal(shop_get_entry_for_state(0), 0, 14.0f);
        }
        if (g_hero.stick_magnitude > 0.5f) {
            hero_set_move_state_l22_pal(HERO_STATE_RUN, 1);
        }
        break;
    case HERO_STATE_CROUCH:
        if ((g_pad_state.held & PAD_L1) && (g_hero.item_mode == 0) && (cam_is_look_skipped() == 0)) {
            hero_set_move_state_l22_pal(HERO_STATE_LOOK, 1);
            break;
        }
        if ((g_hero.state_timer >= 0xA) && !(g_pad_state.held & PAD_R1)) {
            hero_set_move_state_l22_pal(HERO_STATE_IDLE, 0);
            set_hero_animation_pal(shop_get_entry_for_state(0), 0, -2.0f);
            break;
        }
        if ((g_hero.on_slip_ground != 0) && (g_hero.frames_off_ground == 0)) {
            hero_set_move_state_l22_pal(HERO_STATE_SLIP, 1);
            break;
        }
        if (hero_choose_jump_or_roll_move_pal() != 0) {
            break;
        }
        if ((PadPressedWithin(PAD_SQUARE, 0xC, NULL) != 0) && (g_hero.items[0].thrown == 0) && (g_hero.items[0].item_id == ITEM_WRENCH)) {
            hero_set_move_state_l22_pal(HERO_STATE_WRENCH_THROW, 1);
        }
        if (g_hero.air_frames >= 8) {
            if ((g_hero.state.prev != HERO_STATE_PACK_GLIDE) || (g_hero.state_timer >= 0xC)) {
                hero_set_move_state_l22_pal(HERO_STATE_FALL, 1);
            }
        }
        break;
    case HERO_STATE_PULL_SHOOT:
        if (g_hero.items[0].item_id != ITEM_SWINGSHOT) {
            hero_set_move_state_l22_pal(HERO_STATE_IDLE, 1);
            break;
        }
        if (g_hero.pull_hook_landed != 0) {
            Moby *obj = g_hero.pull_target;
            if (obj != NULL) {
                moby_switch(obj, 1);
            }
            hero_set_move_state_l22_pal(HERO_STATE_PULL, 1);
        }
        break;
    case HERO_STATE_PULL:
        if (g_hero.state_timer >= 0x4C) {
            hero_set_move_state_l22_pal(HERO_STATE_IDLE, 1);
        }
        break;
    case HERO_STATE_GRAPPLE_SHOOT:
        if (g_hero.items[0].item_id != ITEM_SWINGSHOT) {
            hero_set_move_state_l22_pal(HERO_STATE_IDLE, 1);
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
                hero_set_move_state_l22_pal(HERO_STATE_IDLE, 0);
                set_hero_animation_pal(shop_get_entry_for_state(0), 0, 25.0f);
                break;
            }
            if (g_hero.moby->next_seq == HERO_ANIM_FALL_LOW) {
                hero_set_move_state_l22_pal(HERO_STATE_FALL, 0);
            } else {
                hero_set_move_state_l22_pal(HERO_STATE_FALL, 0);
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
                hero_set_move_state_l22_pal(HERO_STATE_IDLE, 1);
            } else {
                hero_set_move_state_l22_pal(HERO_STATE_FALL, 1);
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
                hero_set_move_state_l22_pal(HERO_STATE_GRAPPLE_SWING_FALL, 1);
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
        u32 move_state;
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
                qzero_nc(point);
                point[2] = g_hero.rail_dir_yaw;
                point[1] = -g_hero.rail_pitch;
                euler_rotation_basis(rot_basis, point);
                *(VecQuad *)other_point = 0;
                other_point[0] = 0.25f;
                other_point[2] = half + up;
                ((void (*)(void *, void *, void *))matrix_mul_vec3)(other_point, other_point, rot_basis);
                ((void (*)(void *, void *, void *))FastVecAdd)(other_point, other_point, g_hero.motion.pos);
                hit = coll_test_point(other_point, 2, NULL, half) != 0;
            }
            if ((hit != 0) || (g_hero.grind_hit != 0)) {
                s32 clear = 1;
                s32 level;
                if (g_hero.wall_hit != 0) {
                    qcopy(point, g_hero.rail_point);
                    if (g_current_map_index == LEVEL_DAMOSEL) {
                        point[2] += 1.8f;
                    } else {
                        point[2] += 1.5f;
                    }
                    other_point[0] = FastCos(g_hero.rail_dir_yaw) * 5.0f;
                    other_point[1] = FastSin(g_hero.rail_dir_yaw) * 5.0f;
                    other_point[2] = 0.0f;
                    FastVecAdd(other_point, other_point, point);
                    if (CollLine(point, other_point, 2, NULL, 0) != 0) {
                        clear = 0;
                    }
                }
                level = g_current_map_index;
                g_hero.grind_hit = 0;
                if (((level == LEVEL_BOLDAN) || (level == LEVEL_DAMOSEL)) && (clear == 0)) {
                    vec_scale_to_length(g_hero.motion.resolved_velocity, &g_hero.rot_matrix[4], PAL_SPEED(PER_SEC(13)));
                    g_hero.motion.resolved_velocity[2] = PAL_SPEED(PER_SEC(10));
                    hero_set_move_state_l22_pal(HERO_STATE_HURT, 1);
                    g_hero.rail_grab_lockout = 0x3A;
                    g_hero.ledge_probe_cooldown = 0x3A;
                } else {
                    hero_set_move_state_l22_pal(HERO_STATE_GRIND_HURT, 1);
                }
                break;
            }
        }
        move_state = g_hero.state.current;
        if (move_state == HERO_STATE_GRIND) {
            s32 a;
            s32 b;
            if (PadPressedWithin(PAD_CROSS, 6, NULL) != 0) {
                if (g_hero.rail_gap_ahead != 0) {
                    g_hero.rail_jump_queued = 1;
                } else {
                    hero_set_move_state_l22_pal(HERO_STATE_GRIND_JUMP, 1);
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
                    hero_set_move_state_l22_pal(HERO_STATE_FATAL_FALL, 1);
                } else {
                    hero_set_move_state_l22_pal(HERO_STATE_FALL, 1);
                }
                g_hero.rail_grab_lockout = 7;
                g_hero.ledge_probe_cooldown = 0x3A;
                break;
            }
            if ((a == 0) && (b == 0) && (PadPressedWithin(PAD_SQUARE, 0x8, NULL) != 0)) {
                hero_set_move_state_l22_pal(HERO_STATE_GRIND_ATTACK, 1);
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
                hero_set_move_state_l22_pal(HERO_STATE_GRIND_JUMP, 1);
                g_hero.rail_gap_jump = 1;
                h = weapon_compute_shot_launch_speed(g_hero.motion.pos, g_hero.jump_target_pos, NULL, g_hero.motion.flat_speed, -g_hero.jump_gravity);
                *(VecQuad *)other_point = 0;
                other_point[2] = h;
                *(VecQuad *)point = 0;
                t = math_compute_falling_step_offset(point, other_point, NULL, g_hero.jump_gravity);
                g_hero.jump_height_start = t;
                g_hero.jump_gravity = g_hero.rail_jump_gravity;
                g_hero.jump_height = t;
                g_hero.jump_height_max = t + 0.05f;
            }
            g_hero.rail_gap_ahead = 0;
            g_hero.rail_gap_reached = 0;
        } else if (move_state == HERO_STATE_GRIND_ATTACK) {
            s32 top;
            if ((PadPressedWithin(PAD_CROSS, 4, NULL) != 0) && ((f32)g_hero_anim_records[g_hero.attack_record].jump_frame <= g_hero.anim_frame)) {
                hero_set_move_state_l22_pal(HERO_STATE_GRIND_JUMP, 1);
                break;
            }
            top = 0xE;
            if (g_hero.attack_record == 0) {
                top = 0x17;
            }
            if ((g_hero.rail_off_frames == 0) && (g_hero.rail_drop_frames == 0) && (PadPressedWithin(PAD_SQUARE, 0x8, NULL) != 0)) {
                if ((f32)top < g_hero.anim_frame) {
                    hero_set_move_state_l22_pal(HERO_STATE_GRIND_ATTACK, 1);
                }
                break;
            }
            if ((f32)g_hero_anim_records[g_hero.attack_record].end_frame < g_hero.anim_frame) {
                hero_set_move_state_l22_pal(HERO_STATE_GRIND, 1);
                break;
            }
            if ((g_hero.rail_off_frames >= 5) || (g_hero.rail_drop_frames >= 5)) {
                if ((g_current_map_index == LEVEL_BOLDAN) && (g_hero.ground_distance > 4.0f)) {
                    hero_set_move_state_l22_pal(HERO_STATE_FATAL_FALL, 1);
                } else {
                    hero_set_move_state_l22_pal(HERO_STATE_FALL, 1);
                }
                g_hero.rail_grab_lockout = 7;
                g_hero.ledge_probe_cooldown = 0x3A;
            }
        } else if ((u32)(move_state - 0x28) < 2) {
            s32 lo;
            s32 state_frames;
            if (((g_hero.rail_off_frames >= 5) || (g_hero.rail_gap_jump != 0)) && (g_hero.grind_rail != 0) && ((g_hero.motion.pos[2] - g_hero.rail_point[2]) < 0.35f)) {
                hero_set_move_state_l22_pal(HERO_STATE_GRIND, 1);
                break;
            }
            if ((g_hero.rail_off_frames >= 5) && (g_current_map_index == LEVEL_YEEDIL)) {
                hero_set_move_state_l22_pal(HERO_STATE_FALL, 1);
                break;
            }
            if ((g_hero.state.current == HERO_STATE_GRIND_JUMP) && (g_hero.state_timer < 0x8) && (g_hero.past_jump_apex == 0) && (g_hero.stick_magnitude > 0.5f) && (g_hero.rail_switching == 0)) {
                hero_resolve_stick_direction(0, 1.0f);
                if (FastDiffRots(FastDiffRots(g_hero.motion.move_yaw, g_hero.rail_dir_yaw), DEG(90)) < DEG(70)) {
                    f32 ang;
                    f32 d;
                    f32 lim;
                    ang = FastAddRotations(g_hero.rail_dir_yaw, DEG(90));
                    if (FastDiffRots(g_hero.motion.move_yaw, ang) > DEG(90)) {
                        ang = FastAddRotations(g_hero.rail_dir_yaw, -DEG(90));
                    }
                    lim = 4.5f;
                    for (d = 2.0f; d <= lim; d += 0.75f) {
                        HeroMotion *pos = &g_hero.motion;
                        vec_copy(point, pos->pos);
                        spline_index = g_hero.rail_segment;
                        spline_offset = g_hero.rail_seg_frac;
                        if (Spline_AdvanceByDistance(g_hero.rail_spline, point, &spline_index, &spline_offset, g_hero.rail_spline_loops, 0.0f) != 0) {
                            FastVecScale(other_point, g_hero.motion.displacement, 40.0f);
                            FastVecAdd(point, pos, other_point);
                        }
                        point[0] += FastCos(ang) * d;
                        point[1] += FastSin(ang) * d;
                        if (nearest_rail_point((s8 *)point, &rail_path, (VecQuad *)other_point, &sp54, &sp58, &rail_wraps, g_hero.rail_spline, 0, 1) != 0) {
                            g_hero.transfer_from_spline = g_hero.rail_spline;
                            g_hero.prev_rail_segment = g_hero.rail_segment;
                            g_hero.prev_rail_seg_frac = g_hero.rail_seg_frac;
                            g_hero.transfer_from_loops = g_hero.rail_spline_loops;
                            vec_copy(g_hero.prev_rail_point, g_hero.rail_point);
                            g_hero.rail_spline = rail_path;
                            g_hero.rail_spline_loops = rail_wraps;
                            find_nearest_path_point(rail_path, pos, g_hero.rail_point, &g_hero.rail_segment, &g_hero.rail_seg_frac, rail_wraps, 999.0f, 2.0f, 0.0f);
                            g_hero.rail_switching = 1;
                            g_hero.rail_transfer_frames = 0;
                            hero_set_move_state_l22_pal(HERO_STATE_GRIND_RAIL_TRANSFER, 1);
                            break;
                        }
                    }
                }
            }
            if ((g_hero.takeoff_frame < g_hero.state_timer) && (cam_get_view_space_height((s8 *)g_hero.motion.velocity) < 0.001f)) {
                g_hero.past_jump_apex = 1;
            }
            lo = g_hero.takeoff_frame;
            state_frames = g_hero.state_timer;
            if ((state_frames >= lo + 1) && (state_frames < lo + 7) && (g_hero.past_jump_apex == 0) && (g_hero.anim_changing == 0)) {
                EvaluateQuantizedHeight(g_hero.motion.pos, g_hero.motion.velocity, &rise_frames_rail_jump, g_hero.jump_gravity);
                AdjustHeroAnimationSpeedForTargetFrame(g_hero.apex_anim_frame, (f32)rise_frames_rail_jump, 0.5f, 0.36f);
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
                    g_hero.past_apex_frames = FloatToInt(hero_find_collision_time(60.0f, g_hero.jump_gravity, g_hero.rail_point[2]));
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
                    f32 y = g_hero.motion.pos[2];
                    f32 floor = g_hero.rail_point[2];
                    if (y + g_hero.motion.velocity[2] < floor) {
                        g_hero.frames_since_landing = 1;
                        g_hero.motion.velocity[2] = floor - y;
                        g_hero.anim_speed = 1.0f;
                    }
                }
                if ((g_hero.motion.pos[2] - g_hero.rail_point[2]) < -2.5f) {
                    hero_set_move_state_l22_pal(HERO_STATE_FALL, 1);
                    g_hero.move_lock_timer = 0x3A;
                    g_hero.rail_grab_lockout = 7;
                    g_hero.ledge_probe_cooldown = 0x3A;
                    break;
                }
            }
            if (g_hero.grab_rail_found != 0) {
                hero_set_move_state_l22_pal(HERO_STATE_ZIPLINE, 1);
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
            if ((g_hero.rail_off_frames != 0) && (g_hero.air_frames == 0) && (hero_set_move_state_l22_pal(HERO_STATE_IDLE, 0) != 0)) {
                set_hero_animation_pal(HERO_ANIM_LAND, 4, PAL_TO_USA_SPEED(6.0f));
            }
        } else if (move_state == HERO_STATE_GRIND_HURT) {
            if (g_hero.motion.velocity[2] > 0.0f) {
                EvaluateQuantizedHeight(g_hero.motion.pos, g_hero.motion.velocity, &rise_frames_flip, 0.0092f);
                AdjustHeroAnimationSpeedForTargetFrame(9.0f, (f32)rise_frames_flip, 0.5f, -1.0f);
            }
            if ((g_hero.rail_off_frames != 0) && (g_hero.grounded_frames != 0)) {
                if (hero_set_move_state_l22_pal(HERO_STATE_IDLE, 0) != 0) {
                    set_hero_animation_pal(HERO_ANIM_LAND, 4, 5.0f);
                }
                break;
            }
            if (g_hero.anim_flags & MOBY_ANIM_ENDED) {
                hero_set_move_state_l22_pal(HERO_STATE_GRIND, 1);
                break;
            }
            if ((g_hero.state_timer >= 0xD) && (g_hero.motion.velocity[2] < 0.0f) && (math_fabs(g_hero.motion.pos[2] - g_hero.rail_point[2]) < 0.3f)) {
                hero_set_move_state_l22_pal(HERO_STATE_GRIND, 1);
            }
        }
        break;
    }
    case HERO_STATE_ZIPLINE:
        if (g_hero.moby->next_seq == HERO_ANIM_ZIPLINE_START) {
            if (math_is_below_plane_within_depth(11.0f) != 0) {
                hero_play_sound(0xA, 0);
                part_spawn_spark_pairs_l00_pal(g_hero.grab_rail_point, 4);
            }
            if (g_hero.anim_flags & MOBY_ANIM_ENDED) {
                set_hero_animation_pal(HERO_ANIM_ZIPLINE, 0, 25.0f);
            }
        }
        if (g_hero.zipline_end_frames >= 5) {
            hero_set_move_state_l22_pal(HERO_STATE_FALL, 1);
            g_hero.rail_grab_cooldown = 0x19;
        }
        break;
    case HERO_STATE_LEDGE_HANG_ENTRY:
        if (g_hero.anim_frame > 13.5f) {
            hero_set_move_state_l22_pal(HERO_STATE_LEDGE_HANG, 0);
        }
        break;
    case HERO_STATE_LEDGE_HANG:
        if ((g_hero.anim_flags & MOBY_ANIM_ENDED) && (g_hero.moby->next_seq == HERO_ANIM_LEDGE_HANG_ENTRY)) {
            set_hero_animation_pal(HERO_ANIM_LEDGE_HANG, 0, PAL_TO_USA_SPEED(6.0f));
        }
        hero_resolve_stick_direction(0, 1.0f);
        if (hero_find_ledge_grab_pal((s8 *)g_hero.motion.pos, (s8 *)g_hero.motion.rot, NULL) == 0) {
            hero_set_move_state_l22_pal(HERO_STATE_FALL, 1);
            g_hero.ledge_probe_cooldown = 0x8;
            break;
        }
        if (((g_hero.stick_magnitude > 0.5f) && (PadPressedWithin(PAD_CROSS, 7, NULL) != 0) && (FastDiffRots(g_hero.motion.move_yaw, g_hero.motion.rot[2]) > DEG_PER_SEC(8100))) || (g_pad_state.pressed & PAD_R1)) {
            hero_set_move_state_l22_pal(HERO_STATE_FALL, 1);
            g_hero.hide_item = 1;
            g_hero.ledge_probe_cooldown = 0x8;
            break;
        }
        if (PadPressedWithin(PAD_CROSS, 0xE, NULL) != 0) {
            hero_set_move_state_l22_pal(HERO_STATE_LEDGE_JUMP, 1);
            break;
        }
        if (g_hero.stick_magnitude > 0.5f) {
            if (FastDiffRots(g_hero.motion.move_yaw, FastAddRotations(FLD(&g_hero, f32, 0x97), DEG(90))) < DEG(45)) {
                qcopy(point, g_hero.motion.pos);
                point[0] += FastCos(FastAddRotations(FLD(&g_hero, f32, 0x97), DEG(90))) * 0.3f;
                point[1] += FastSin(FastAddRotations(FLD(&g_hero, f32, 0x97), DEG(90))) * 0.3f;
                if (hero_find_ledge_grab_pal((s8 *)point, (s8 *)g_hero.motion.rot, NULL) != 0) {
                    hero_set_move_state_l22_pal(HERO_STATE_LEDGE_SHIMMY_POSITIVE_YAW, 1);
                }
                break;
            }
        }
        if (g_hero.stick_magnitude > 0.5f) {
            if (FastDiffRots(g_hero.motion.move_yaw, FastAddRotations(FLD(&g_hero, f32, 0x97), -DEG(90))) < DEG(45)) {
                qcopy(point, g_hero.motion.pos);
                point[0] += FastCos(FastAddRotations(g_hero.motion.rot[2], -DEG(90))) * 0.3f;
                point[1] += FastSin(FastAddRotations(g_hero.motion.rot[2], -DEG(90))) * 0.3f;
                if (hero_find_ledge_grab_pal((s8 *)point, (s8 *)g_hero.motion.rot, NULL) != 0) {
                    hero_set_move_state_l22_pal(HERO_STATE_LEDGE_SHIMMY_NEGATIVE_YAW, 1);
                }
            }
        }
        break;
    case HERO_STATE_LEDGE_SHIMMY_POSITIVE_YAW:
    case HERO_STATE_LEDGE_SHIMMY_NEGATIVE_YAW:
    {
        f32 side;
        *(VecQuad *)point = FLD(g_hero.motion.pos, VecQuad, 0);
        side = DEG(90);
        if (g_hero.state.current == HERO_STATE_LEDGE_SHIMMY_NEGATIVE_YAW) {
            side = -DEG(90);
        }
        point[0] += FastCos(FastAddRotations(g_hero.motion.rot[2], side)) * 0.3f;
        point[1] += FastSin(FastAddRotations(g_hero.motion.rot[2], side)) * 0.3f;
        hero_resolve_stick_direction(0, 1.0f);
        if ((g_hero.stick_magnitude < 0.5f) || (FastDiffRots(g_hero.motion.move_yaw, FastAddRotations(g_hero.motion.rot[2], side)) > DEG(45)) || (hero_find_ledge_grab_pal((s8 *)point, (s8 *)g_hero.motion.rot, NULL) == 0)) {
            if (g_hero.anim_flags & MOBY_ANIM_ENDED) {
                hero_set_move_state_l22_pal(HERO_STATE_LEDGE_HANG, 1);
                break;
            }
        }
        if ((g_hero.stick_magnitude > 0.5f) && (PadPressedWithin(PAD_CROSS, 7, NULL) != 0) && (FastDiffRots(g_hero.motion.move_yaw, g_hero.motion.rot[2]) > DEG_PER_SEC(8100))) {
            hero_set_move_state_l22_pal(HERO_STATE_FALL, 1);
            g_hero.hide_item = 1;
            g_hero.ledge_probe_cooldown = 0x21;
            break;
        }
        if (PadPressedWithin(PAD_CROSS, 7, NULL) != 0) {
            hero_set_move_state_l22_pal(HERO_STATE_LEDGE_JUMP, 1);
        }
        break;
    }
    case HERO_STATE_SLIP:
        if (g_hero.state_timer >= 0xFB) {
            hero_record_play_counters_pal();
        }
        if (g_hero.on_slip_ground == 0) {
            if (g_hero.air_frames != 0) {
                hero_set_move_state_l22_pal(HERO_STATE_FALL, 1);
            } else {
                hero_set_move_state_l22_pal(HERO_STATE_IDLE, 1);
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
                hero_set_move_state_l22_pal(HERO_STATE_DYING, 1);
            } else {
                s32 one = 1;
                s32 low = g_hero.ground_moby == 0;
                if (g_hero.state_timer >= 0x4B) {
                    if (hero_set_move_state_l22_pal(HERO_STATE_IDLE, 0) != 0) {
                        set_hero_animation_pal(HERO_ANIM_LAND, 4, PAL_TO_USA_SPEED(6.0f));
                    }
                    if (low != 0) {
                        g_hero.move_lock_timer = 0x12;
                    }
                    hero_set_dust(0xA, 4, 0, 1, 0.022f, 0.004f);
                } else if (g_hero.state.step == one) {
                    if (hero_set_move_state_l22_pal(HERO_STATE_IDLE, 0) != 0) {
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
                    hero_set_dust(0xA, 2, 0, 1, 0.019f, 0.002f);
                } else if ((g_hero.stick_magnitude > 0.5f) && (g_hero.move_lock_timer == 0)) {
                    hero_set_move_state_l22_pal(HERO_STATE_RUN, 1);
                    hero_set_dust(7, 2, 0, 1, 0.016f, 0.002f);
                } else if (g_hero.motion.flat_speed > 0.060000002f) {
                    if (hero_set_move_state_l22_pal(HERO_STATE_STOP, 0) != 0) {
                        set_hero_animation_pal(HERO_ANIM_STOP, 0, PAL_TO_USA_SPEED(12.0f));
                        vec_clamp_length(g_hero.motion.momentum, 0.15400001f);
                    }
                } else {
                    hero_set_move_state_l22_pal(HERO_STATE_IDLE, 1);
                    hero_set_dust(5, 2, 0, 1, 0.016f, 0.002f);
                }
            }
        } else if (g_hero.health.hp > 0) {
            if ((g_pad_state.held & PAD_CROSS) && (g_item_owned_flags[ITEM_HELI_PACK] != 0) && (hero_slot_item_id(3) != ITEM_HYDRO_PACK) && (g_hero.pack_disabled == 0) && (g_hero.move_lock_timer == 0) && (g_hero.ground_distance > 0.6f)) {
                hero_set_move_state_l22_pal(HERO_STATE_PACK_GLIDE, 1);
                break;
            }
            if ((g_hero.still_frames >= 0x12) && (hero_try_start_move_from_buffer_pal((g_hero.jump_buffer_lockout != 0) ? 1 : 5, 0) != 0)) {
                break;
            }
            if (g_hero.ledge_found != 0) {
                hero_set_move_state_l22_pal(HERO_STATE_LEDGE_HANG_ENTRY, 1);
                break;
            }
            if (g_hero.grind_rail != 0) {
                hero_set_move_state_l22_pal(HERO_STATE_GRIND, 1);
                break;
            }
            if (g_hero.grab_rail_found != 0) {
                hero_set_move_state_l22_pal(HERO_STATE_ZIPLINE, 1);
            }
        }
        break;
    case HERO_STATE_FATAL_FALL:
        if (g_current_map_index == LEVEL_BOLDAN) {
            f32 y = g_hero.motion.pos[2];
            if ((g_hero.state.prev_control_mode == HERO_MODE_LEVITATOR) || (g_hero.state.prev2_control_mode == HERO_MODE_LEVITATOR)) {
                s32 t = g_hero.state_timer;
                if (((y < 51.0f) && (t >= 0x1A)) || (t >= 0x1A) && (g_hero.wall_hit != 0) && ((g_hero.motion.displacement[2] >= 0.0f) || (g_hero.on_deadly_ground != 0))) {
                    hero_record_play_counters_pal();
                    return;
                }
            } else if ((y < 89.0f) || ((g_hero.state_timer >= 0x12) && (g_hero.wall_hit != 0) && (g_hero.motion.displacement[2] >= 0.0f))) {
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
                    if (hero_set_move_state_l22_pal(HERO_STATE_IDLE, 0) != 0) {
                        g_hero.hover_active = 0;
                        set_hero_animation_pal(HERO_ANIM_JUMP, 0x17, 7.0f);
                        hero_set_dust(5, 2, 0, 1, 0.016f, 0.002f);
                    }
                }
            }
        }
        if (g_hero.levitator_power == 0.0f) {
            if ((g_current_map_index == LEVEL_BOLDAN) && (g_hero.ground_z < 69.0f)) {
                hero_set_move_state_l22_pal(HERO_STATE_FATAL_FALL, 1);
            } else {
                hero_set_move_state_l22_pal(HERO_STATE_FALL, 1);
            }
        }
        break;
    }
    case HERO_STATE_PACK_GLIDE:
        if ((g_hero.wall_jump_window != 0) && (g_hero.state_timer < 7)) {
            s32 prev = g_hero.state.prev;
            s32 ok = 0;
            if ((prev == HERO_STATE_JUMP) || (prev == HERO_STATE_RUN_JUMP) || (prev == HERO_STATE_DOUBLE_JUMP) || (prev == HERO_STATE_WALL_JUMP)) {
                ok = 1;
            }
            if (ok != 0) {
                hero_set_move_state_l22_pal(HERO_STATE_WALL_JUMP, 1);
            }
            break;
        }
        if ((g_hero.state_timer >= 0x1A) && !(g_pad_state.held & PAD_CROSS) && !(g_pad_state.held_unmasked & PAD_CROSS)) {
            hero_set_move_state_l22_pal(HERO_STATE_FALL, 1);
            break;
        }
        if (g_hero.ledge_found != 0) {
            hero_set_move_state_l22_pal(HERO_STATE_LEDGE_HANG_ENTRY, 1);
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
            if (hero_set_move_state_l22_pal(HERO_STATE_STOP, 0) != 0) {
                set_hero_animation_pal(HERO_ANIM_STOP_FROM_STEP, 0, -1.0f);
                g_hero.move_lock_timer = 0x1C;
            }
            break;
        }
        if (g_pad_state.held & PAD_R1) {
            hero_set_move_state_l22_pal(HERO_STATE_CROUCH, 1);
            hero_set_dust(5, 2, 0, 1, 0.016f, 0.002f);
            break;
        }
        if ((g_hero_distance_params[0][2] < g_hero.target_speed) && (FastDiffRots(g_hero.motion.move_yaw, g_hero.motion.rot[2]) < (PI / 2))) {
            if ((g_hero.on_ice_ground != 0) || (g_hero.wading != 0)) {
                hero_set_move_state_l22_pal(HERO_STATE_RUN, 1);
                break;
            }
            hero_set_move_state_l22_pal(HERO_STATE_RUN, 0);
            if (g_hero.state.current == HERO_STATE_RUN) {
                g_hero.state.step = 1;
                set_hero_animation_pal(HERO_ANIM_RUN, 2, 7.0f);
                g_hero.run_start_blending = 1;
            }
            hero_set_dust(5, 2, 1, 0, 0.016f, 0.002f);
        } else if (g_hero_distance_params[0][2] < g_hero.target_speed) {
            if ((g_hero.on_ice_ground != 0) || (g_hero.wading != 0)) {
                hero_set_move_state_l22_pal(HERO_STATE_RUN, 1);
                break;
            }
            hero_set_move_state_l22_pal(HERO_STATE_RUN, 0);
            if (g_hero.state.current == HERO_STATE_RUN) {
                g_hero.state.step = 1;
                set_hero_animation_pal(HERO_ANIM_RUN, g_hero_extra_animation_id_l22, PAL_TO_USA_SPEED(12.0f));
            }
            hero_set_dust(5, 2, 1, 0, 0.016f, 0.002f);
        } else if (g_hero.air_frames == 0) {
            if (hero_set_move_state_l22_pal(HERO_STATE_IDLE, 0) != 0) {
                set_hero_animation_pal(shop_get_entry_for_state(0), 0, -2.0f);
                hero_set_dust(5, 2, 0, 1, 0.016f, 0.002f);
            }
        } else if (hero_set_move_state_l22_pal(HERO_STATE_IDLE, 0) != 0) {
            set_hero_animation_pal(HERO_ANIM_JUMP, 0x17, 7.0f);
            hero_set_dust(5, 2, 0, 1, 0.016f, 0.002f);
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
        s32 near;
        s16 lo;
        s32 state_frames;
        u32 move_state;
        u32 sa;
        u32 sc;
        s32 lim;
        s32 frames;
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
                        hero_set_move_state_l22_pal(HERO_STATE_HIGH_JUMP, 1);
                        break;
                    }
                }
            }
        }
        if ((g_hero.levitator_timer != 0) && ((g_hero.state.current == HERO_STATE_JUMP) || (g_hero.state.current == HERO_STATE_RUN_JUMP)) && (g_hero.state_timer < 0x11)) {
            hero_set_move_state_l22_pal(HERO_STATE_LEVITATOR, 1);
            break;
        }
        if ((g_hero.state.current == HERO_STATE_LEDGE_JUMP) && (g_hero.state_timer >= 0x12) && (g_hero.wall_probe_distance > 0.7f)) {
            g_hero.hide_item = 0;
            g_hero.item_use_locked = 0;
        }
        if ((g_hero.state_timer < 6) && (PadPressedWithin(PAD_R1, 2, NULL) != 0) && ((sa = g_hero.state.current) != HERO_STATE_PACK_LONG_JUMP) && (sa != 0xA) && (sa != 0x12) && (sa != 0x38) && (sa != 0x11) && (sa != 0xE) && (sa != 0x66)) {
            if ((hero_slot_item_id(3) == ITEM_HELI_PACK) && (g_item_owned_flags[ITEM_HELI_PACK] != 0) && (g_hero.pack_disabled == 0) && (g_hero.motion.forward_speed > PAL_SPEED(PER_SEC(0.9f)))) {
                hero_set_move_state_l22_pal(HERO_STATE_PACK_JUMP, 1);
            } else if ((hero_slot_item_id(3) == ITEM_THRUSTER_PACK) && (g_hero.pack_disabled == 0) && (g_hero.motion.forward_speed > PAL_SPEED(PER_SEC(0.9f))) && (g_hero.long_jump_lockout == 0)) {
                hero_set_move_state_l22_pal(HERO_STATE_PACK_LONG_JUMP, 1);
            }
        }
        if (g_hero.grind_rail != 0) {
            hero_set_move_state_l22_pal(HERO_STATE_GRIND, 1);
            break;
        }
        if (g_hero.grab_rail_found != 0) {
            hero_set_move_state_l22_pal(HERO_STATE_ZIPLINE, 1);
            break;
        }
        {
            if (g_hero.jump_max_frames < g_hero.state_timer) {
                if (g_hero.frames_since_landing == 0) {
                    hero_set_move_state_l22_pal(HERO_STATE_FALL, 1);
                    break;
                }
            } else if ((g_hero.frames_since_landing == 0) && ((g_hero.state.current == HERO_STATE_PACK_JUMP) || (g_hero.state.current == HERO_STATE_PACK_LONG_JUMP)) && (g_hero.wall_probe_distance < 0.9f) && (g_hero.wall_hit != 0) && (FastVecLength(g_hero.motion.velocity) > PAL_SPEED(PER_SEC(7)))) {
                f32 a = FastVecLength(g_hero.motion.displacement);
                if ((a < FastVecLength(g_hero.motion.velocity) * 0.5f) && (g_hero.ledge_found == 0) && (g_hero.ground_distance < 2.0f)) {
                    hero_set_move_state_l22_pal(HERO_STATE_WALL_BONK, 1);
                    break;
                }
            }
        }
        near = 0;
        if ((g_hero.state.current == HERO_STATE_DOUBLE_JUMP) && (g_hero.anim_frame < 35.0f)) {
            near = 1;
        }
        lo = g_hero.takeoff_frame;
        state_frames = g_hero.state_timer;
        if (!(lo < state_frames)) {
            break;
        }
        if (state_frames == lo + 1) {
            if (g_hero.velocity_keys_active != 0) {
                f32 left = (f32)(g_hero.velocity_keys_start_frame - state_frames);
                if (left > 0.0f) {
                    AdjustHeroAnimationSpeedForTargetFrame(g_hero.keyed_move_target_frame, left, g_hero.jump_anim_retime_scale, -1.0f);
                }
            } else if (g_hero.state.current != HERO_STATE_DOUBLE_JUMP) {
                EvaluateQuantizedHeight(g_hero.motion.pos, g_hero.motion.velocity, &rise_frames_jump, g_hero.jump_gravity);
                AdjustHeroAnimationSpeedForTargetFrame(g_hero.apex_anim_frame, (f32)rise_frames_jump, g_hero.jump_anim_retime_scale, -1.0f);
                if (g_hero.anim_speed > 1.5f) {
                    g_hero.anim_speed = 1.5f;
                }
            }
            break;
        }
        if ((g_hero.velocity_keys_active != 0) && (state_frames >= g_hero.velocity_keys_start_frame) && (state_frames < g_hero.velocity_keys_end_frame)) {
            f32 left = (f32)(g_hero.keyed_anim_target_frame - g_hero.velocity_keys_start_frame);
            if (left > 0.0f) {
                AdjustHeroAnimationSpeedForTargetFrame(g_hero.apex_anim_frame, left, g_hero.jump_anim_retime_scale, -1.0f);
            }
            break;
        }
        if (g_hero.in_water_frames == 1) {
            hero_play_sound(0xC, 0);
            part_emit_hero_dust_and_debris_pal(3, 0x18, 1);
        }
        {
            u8 landed_frames = g_hero.frames_since_landing;
            if (landed_frames != 0) {
                g_hero.frames_since_landing = landed_frames + 1;
            } else if ((g_hero.air_frames == 0) && (g_hero.past_jump_apex != 0) && (near == 0)) {
                hero_play_footstep_effect_pal();
                g_hero.frames_since_landing = 1;
                g_hero.wall_jump_count = 0;
                if ((g_hero.stick_magnitude < 0.2f) && (g_hero.ground_speed > PAL_SPEED(PER_SEC(2.5f)))) {
                    g_hero.ground_speed = PAL_SPEED(PER_SEC(2.5f));
                }
                hero_set_dust(5, 2, 0, 1, 0.016f, 0.002f);
                if (near == 0) {
                    s32 k = FloatToInt(g_hero.jump_land_anim_frame) + 2;
                    if (g_hero.anim_frame < g_hero.target_anim_frame - 1.5f) {
                        set_hero_animation_pal(math_return_argument_l00(hero_moby->next_seq), k, 6.0f);
                    }
                }
            }
        }
        if (g_hero.frames_since_landing != 0) {
            g_hero.anim_speed = 1.0f;
        } else if (g_hero.past_jump_apex != 0) {
            s32 cur;
            if ((s32)hero_moby->next_frame < FloatToInt(g_hero.jump_land_anim_frame)) {
                if ((g_hero.state.current == HERO_STATE_DOUBLE_JUMP) && (g_hero.anim_frame < 37.0f)) {
                    ApproachValue(&g_hero.anim_speed, 1.0f, PAL_ACCEL(0.15f));
                } else {
                    g_hero.past_apex_frames = FloatToInt(hero_find_collision_time(60.0f, g_hero.jump_gravity, -1.0f));
                    AdjustHeroAnimationSpeedForTargetFrame(g_hero.target_anim_frame, (f32)g_hero.past_apex_frames, g_hero.jump_anim_retime_scale, PAL_ACCEL(0.2f));
                }
                if (near == 0) {
                    s32 k = FloatToInt(g_hero.jump_land_anim_frame) + 2;
                    if (g_hero.anim_speed > 1.8f) {
                        set_hero_animation_pal(math_return_argument_l00(hero_moby->next_seq), k, (f32)(g_hero.past_apex_frames + 3));
                    }
                }
                if (g_hero.anim_speed < 0.2f) {
                    g_hero.anim_speed = 0.2f;
                }
                if (g_hero.anim_speed > 2.7f) {
                    g_hero.anim_speed = 2.7f;
                }
            }
            cur = g_hero.state.current;
            if ((cur == HERO_STATE_RUN_JUMP) && ((g_hero.target_anim_frame - g_hero.anim_frame) > 6.0f) && ((math_return_argument_l00(hero_moby->seq) == 8) || (math_return_argument_l00(hero_moby->seq) == cur)) && (hero_moby->seq == hero_moby->next_seq) && (g_hero.target_speed < g_hero_distance_params[1][1] * 0.002f) && (g_hero.motion.flat_speed < PAL_SPEED(PER_SEC(2.5f)))) {
                f32 rate = 7.0f / g_hero.anim_speed;
                s32 at;
                if (rate > 8.0f) {
                    rate = 8.0f;
                }
                at = FloatToInt(g_hero.anim_frame) + 4;
                set_hero_animation_pal(HERO_ANIM_JUMP, at / 2, rate);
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
                if (hero_set_move_state_l22_pal(HERO_STATE_STOP, 0) != 0) {
                    set_hero_animation_pal(HERO_ANIM_STOP_FROM_STEP, 0, -2.0f);
                    FastVecScale(g_hero.motion.momentum, g_hero.motion.momentum, 0.8f);
                }
                break;
            }
            if ((g_hero.on_slip_ground == 0) && (g_hero.move_lock_timer == 0) && (PadPressedWithin(PAD_CROSS, 7, NULL) != 0) && (g_hero.air_frames < 3)) {
                if (!(g_hero.target_speed > g_hero_distance_params[0][2])) {
                    hero_set_move_state_l22_pal(HERO_STATE_JUMP, 1);
                } else if (!(FastDiffRots(g_hero.motion.move_yaw, g_hero.motion.rot[2]) < 1.0471976f)) {
                    hero_set_move_state_l22_pal(HERO_STATE_JUMP, 1);
                } else if (g_hero_distance_params[1][1] * 0.017f < g_hero.motion.flat_speed) {
                    hero_set_move_state_l22_pal(HERO_STATE_RUN_JUMP, 1);
                } else {
                    hero_set_move_state_l22_pal(HERO_STATE_JUMP, 1);
                }
                break;
            }
        }
        if ((g_hero.frames_since_landing >= 2) && (g_hero.state.current != HERO_STATE_PACK_JUMP)) {
            hero_choose_next_move_after_landing_l00_pal();
        } else if ((g_hero.past_jump_apex != 0) && (g_hero.state_timer >= g_hero.fall_delay_frames) && (g_hero.ground_distance > g_hero.fall_start_distance)) {
            hero_set_move_state_l22_pal(HERO_STATE_FALL, 1);
        }
        if ((g_hero.state.current == HERO_STATE_PACK_LONG_JUMP) && (g_hero.state_timer >= 0x33) && (g_hero.ground_distance > 1.5f)) {
            hero_set_move_state_l22_pal(HERO_STATE_FALL, 1);
            break;
        }
        {
            u32 s = g_hero.state.current;
            s32 ok = 0;
            if ((s == HERO_STATE_JUMP) || (s == HERO_STATE_RUN_JUMP) || (s == HERO_STATE_WALL_JUMP)) {
                ok = 1;
            }
            if ((g_hero.wall_jump_window != 0) && (g_hero.frames_since_landing == 0) && (ok != 0) && ((g_hero.state.current != HERO_STATE_WALL_JUMP) || (g_hero.state_timer >= 0x16)) && (PadPressedWithin(PAD_CROSS, 6, &press_age) != 0) && (press_age < g_hero.state_timer)) {
                hero_set_move_state_l22_pal(HERO_STATE_WALL_JUMP, 1);
                break;
            }
        }
        if (((g_hero.state.current == HERO_STATE_PACK_JUMP) || (g_hero.state.current == HERO_STATE_PACK_LONG_JUMP)) && (g_hero.state_timer >= 0x16) && (g_hero.on_no_walk_moby != 0)) {
            g_hero.glide_min_frames = 0x11;
        }
        sc = g_hero.state.current;
        lim = 0x11;
        if (sc == HERO_STATE_PACK_LONG_JUMP) {
            lim = 7;
        }
        if ((sc == HERO_STATE_DOUBLE_JUMP) && (g_hero.ground_distance > 4.0f)) {
            if ((g_hero.past_jump_apex == 0) && (g_hero.anim_speed < 1.3f)) {
                ApproachValue(&g_hero.anim_speed, 1.3f, PAL_SPEED(0.1f));
            }
            lim = 0xE;
            g_hero.glide_min_frames = lim;
        }
        frames = g_hero.state_timer - 4;
        if (frames <= 1) {
            frames = 2;
        }
        if (frames >= 0x1A) {
            frames = 0x19;
        }
        if (!(*(s64 *)&g_hero.wall_jump_speed & 0xFF0000FF00000000LL)) {
            if ((PadPressedWithin(PAD_CROSS, frames, NULL) != 0) || (g_hero.state.current == HERO_STATE_DOUBLE_JUMP) || (g_hero.state.current == HERO_STATE_HELI_JUMP) || (g_hero.state.current == HERO_STATE_THRUSTER_JUMP)) {
                if ((g_hero.state.current != HERO_STATE_DOUBLE_JUMP) && (g_hero.item_anim_active == 0) && ((g_hero.on_slip_ground == 0) || (g_hero.ground_distance >= 0.4f)) && (g_hero.can_double_jump != 0) && (g_hero.state_timer >= 0xD) && ((g_hero.past_jump_apex == 0) || ((g_hero.ground_distance > 0.7f) && (math_fabs(cam_get_view_space_height((s8 *)g_hero.motion.velocity)) < PAL_SPEED(PER_SEC(5.8f)))))) {
                    hero_set_move_state_l22_pal(HERO_STATE_DOUBLE_JUMP, 1);
                } else if ((g_item_owned_flags[ITEM_HELI_PACK] != 0) && (hero_slot_item_id(3) != ITEM_HYDRO_PACK) && (g_hero.pack_disabled == 0) && (g_pad_state.held & PAD_CROSS) && (lim < g_hero.state_timer) && (g_hero.glide_min_frames < g_hero.state_timer)) {
                    f32 need = 0.6f;
                    if ((g_hero.state.current == HERO_STATE_RUN_JUMP) || (g_hero.state.current == HERO_STATE_JUMP)) {
                        need = 1.0f;
                    }
                    if (g_hero.state.current == HERO_STATE_DOUBLE_JUMP) {
                        need = 1.5f;
                    }
                    if (need < g_hero.ground_distance) {
                        hero_set_move_state_l22_pal(HERO_STATE_PACK_GLIDE, 1);
                    }
                }
            }
        }
        if ((FLD(&g_hero, s32, 0x576) != 0) && (g_hero.state.current != HERO_STATE_HIGH_JUMP)) {
            hero_set_move_state_l22_pal(HERO_STATE_LEDGE_HANG_ENTRY, 1);
        }
        break;
    }
    case HERO_STATE_HURT:
        if ((g_hero.anim_frame > 12.5f) && (g_hero.hover_active == 0) && (g_hero.air_frames != 0) && (g_hero.ground_distance > 1.0f)) {
            hero_set_move_state_l22_pal(HERO_STATE_FALL, 1);
            break;
        }
        if (g_hero.state_timer >= 0x17) {
            if (g_hero.health.hp <= 0) {
                if (g_hero.on_burning_ground != 0) {
                    hero_set_move_state_l22_pal(HERO_STATE_BURN_DEATH, 1);
                } else {
                    hero_set_move_state_l22_pal(HERO_STATE_DYING, 1);
                }
            } else if (g_hero.hover_active != 0) {
                hero_set_move_state_l22_pal(HERO_STATE_LEVITATOR, 1);
            } else {
                hero_set_move_state_l22_pal(HERO_STATE_IDLE, 0);
            }
        }
        break;
    case HERO_STATE_SURFACE_HURT:
        if (g_hero.anim_flags & MOBY_ANIM_ENDED) {
            set_hero_animation_pal(HERO_ANIM_SURFACE_HURT_LOOP, 0, 2.0f);
        }
        if ((g_hero.state_timer >= 0x2B) && (g_hero.move_lock_timer == 0)) {
            if (g_hero.health.hp <= 0) {
                hero_set_move_state_l22_pal(HERO_STATE_DYING, 1);
            } else if (hero_set_move_state_l22_pal(HERO_STATE_IDLE, 0) != 0) {
                set_hero_animation_pal(shop_get_entry_for_state(0), 0, 11.0f);
            }
        }
        break;
    case HERO_STATE_BIKE_85:
        if ((g_hero.state_timer >= 4) && (g_pad_state.pressed & PAD_TRIANGLE)) {
            text_play_mode_message(0);
        }
        break;
    case HERO_STATE_CLANK_IDLE:
    {
        s16 t = g_hero.antenna_flash_timer;
        if (t >= 0x24) {
            set_hero_animation_pal(CLANK_ANIM_ANTENNA_FLASH, 0, 8.0f);
            break;
        }
        if ((t == 0) && (g_hero.anim_flags & MOBY_ANIM_ENDED)) {
            if (g_hero.moby->next_seq != CLANK_ANIM_IDLE) {
                set_hero_animation_pal(CLANK_ANIM_IDLE, 0, PAL_TO_USA_SPEED(12.0f));
            } else if (math_random_float_range(0.0f, 1.0f) < 0.5f) {
                set_hero_animation_pal(CLANK_ANIM_IDLE_FIDGET, 0, 7.0f);
            }
        }
        if (g_hero.on_slip_ground != 0) {
            hero_set_move_state_l22_pal(HERO_STATE_CLANK_SLIP, 1);
            break;
        }
        if ((g_pad_state.held & PAD_L1) && (g_hero.item_mode == 0) && (cam_is_look_skipped() == 0)) {
            hero_set_move_state_l22_pal(HERO_STATE_LOOK, 1);
            break;
        }
        if (g_hero.air_frames != 0) {
            hero_set_move_state_l22_pal(HERO_STATE_CLANK_FALL, 1);
            break;
        }
        if (PadPressedWithin(PAD_CROSS, 7, NULL) != 0) {
            hero_set_move_state_l22_pal(HERO_STATE_CLANK_JUMP, 1);
            break;
        }
        if (PadPressedWithin(PAD_SQUARE, 7, NULL) != 0) {
            hero_set_move_state_l22_pal(HERO_STATE_CLANK_ATTACK, 1);
            break;
        }
        hero_resolve_stick_direction(0, 1.0f);
        if ((g_hero.stick_magnitude > 0.2f) && (g_hero.target_speed > 0.0f)) {
            hero_set_move_state_l22_pal(HERO_STATE_CLANK_RUN, 1);
            break;
        }
        if ((g_hero.antenna_flash_timer == 0) && (g_hero.moby->next_seq == CLANK_ANIM_ANTENNA_FLASH)) {
            set_hero_animation_pal(CLANK_ANIM_IDLE, 0, PAL_TO_USA_SPEED(12.0f));
        }
        break;
    }
    case HERO_STATE_CLANK_ATTACK:
    {
        HeroAttack *rec;
        s32 frames;
        if (g_hero.on_slip_ground != 0) {
            hero_set_move_state_l22_pal(HERO_STATE_CLANK_SLIP, 1);
            break;
        }
        rec = &g_hero_anim_records[g_hero.attack_record];
        if (g_hero.anim_changing == 0) {
            s32 busy;
            if ((f32)rec->end_frame < g_hero.anim_frame) {
                hero_set_move_state_l22_pal(HERO_STATE_CLANK_IDLE, 0);
            }
            busy = g_hero.anim_changing;
            if ((busy == 0) && ((f32)rec->next_frame <= g_hero.anim_frame)) {
                s32 n = FloatToInt(g_hero.anim_frame) - rec->buffer_frame;
                if (n < 1) {
                    n = 1;
                }
                if (PadPressedWithin(PAD_SQUARE, (n < 0xD) ? n : 0xC, NULL) != 0) {
                    hero_set_move_state_l22_pal(HERO_STATE_CLANK_ATTACK, 1);
                }
            }
        }
        frames = (FloatToInt(g_hero.anim_frame) - rec->buffer_frame) * 2;
        if (((f32)rec->jump_frame < g_hero.anim_frame) && (g_hero.anim_changing == 0) && (PadPressedWithin(PAD_CROSS, frames, NULL) != 0)) {
            hero_set_move_state_l22_pal(HERO_STATE_CLANK_JUMP, 1);
        }
        break;
    }
    case HERO_STATE_CLANK_JUMP:
    case HERO_STATE_CLANK_LEDGE_JUMP:
    {
        s16 lo = g_hero.takeoff_frame;
        s32 state_frames = g_hero.state_timer;
        if (!(lo < state_frames)) {
            break;
        }
        if (state_frames == lo + 1) {
            EvaluateQuantizedHeight(g_hero.motion.pos, g_hero.motion.velocity, &rise_frames_45, g_hero.jump_gravity);
            AdjustHeroAnimationSpeedForTargetFrame(g_hero.apex_anim_frame, (f32)rise_frames_45, g_hero.jump_anim_retime_scale, -1.0f);
            break;
        }
        if ((g_hero.velocity_keys_active != 0) && (state_frames >= g_hero.velocity_keys_start_frame) && (state_frames < g_hero.velocity_keys_end_frame)) {
            f32 left = (f32)(g_hero.keyed_anim_target_frame - g_hero.velocity_keys_start_frame);
            if (left > 0.0f) {
                AdjustHeroAnimationSpeedForTargetFrame(g_hero.apex_anim_frame, left, g_hero.jump_anim_retime_scale, -1.0f);
            }
            break;
        }
        {
            u8 landed_frames = g_hero.frames_since_landing;
            if (landed_frames != 0) {
                g_hero.frames_since_landing = landed_frames + 1;
            } else if ((g_hero.air_frames == 0) && (g_hero.past_jump_apex != 0)) {
                s32 k;
                g_hero.frames_since_landing = 1;
                k = FloatToInt(g_hero.jump_land_anim_frame) + 3;
                if (g_hero.anim_frame < g_hero.target_anim_frame) {
                    set_hero_animation_pal(hero_moby->next_seq, k, 5.0f);
                }
            }
        }
        if (g_hero.frames_since_landing != 0) {
            g_hero.anim_speed = 1.0f;
        } else if (g_hero.past_jump_apex != 0) {
            s32 a;
            if ((s32)hero_moby->next_frame < FloatToInt(g_hero.jump_land_anim_frame)) {
                s32 k;
                g_hero.past_apex_frames = FloatToInt(hero_find_collision_time(60.0f, g_hero.jump_gravity, -1.0f));
                AdjustHeroAnimationSpeedForTargetFrame(g_hero.target_anim_frame, (f32)g_hero.past_apex_frames, g_hero.jump_anim_retime_scale, -1.0f);
                k = FloatToInt(g_hero.jump_land_anim_frame) + 1;
                if (g_hero.anim_speed > 1.8f) {
                    set_hero_animation_pal(hero_moby->next_seq, k, (f32)(g_hero.past_apex_frames + 2));
                }
                if (g_hero.anim_speed < 0.2f) {
                    g_hero.anim_speed = 0.2f;
                }
                if (g_hero.anim_speed > 2.7f) {
                    g_hero.anim_speed = 2.7f;
                }
            }
            a = FloatToInt(g_hero.anim_frame);
            if (a == FloatToInt(g_hero.target_anim_frame)) {
                g_hero.anim_speed = 0;
            }
        }
        if ((g_hero.frames_since_landing != 0) && (g_hero.move_lock_timer == 0) && (g_hero.on_slip_ground == 0) && (PadPressedWithin(PAD_CROSS, 3, NULL) != 0) && (g_hero.air_frames < 3)) {
            hero_resolve_stick_direction(0, 1.0f);
            hero_set_move_state_l22_pal(HERO_STATE_CLANK_JUMP, 1);
            break;
        }
        if (g_hero.frames_since_landing >= 2) {
            g_hero.camera_id = HERO_CAMERA_FOLLOW;
            hero_resolve_stick_direction(0, 1.0f);
            if ((g_hero.target_speed > g_hero_distance_params[0][2]) && (g_hero.stick_magnitude > 0.5f) && (g_hero.on_slip_ground == 0) && (g_hero.move_lock_timer == 0) && (FastDiffRots(g_hero.motion.move_yaw, FLD(&g_hero, f32, 0x97)) < (PI / 2))) {
                hero_set_move_state_l22_pal(HERO_STATE_CLANK_RUN, 1);
            } else if (g_hero.frames_since_landing >= 0xB) {
                hero_set_move_state_l22_pal(HERO_STATE_CLANK_IDLE, 1);
            }
        }
        if ((g_hero.ground_distance > 2.0f) && (g_hero.past_jump_apex != 0) && (g_hero.state_timer >= 0x22)) {
            hero_set_move_state_l22_pal(HERO_STATE_CLANK_FALL, 1);
            break;
        }
        if ((g_hero.past_jump_apex != 0) && (g_hero.ground_distance < 0.2f) && (PadPressedWithin(PAD_SQUARE, 4, NULL) != 0)) {
            hero_set_move_state_l22_pal(HERO_STATE_CLANK_ATTACK, 1);
            break;
        }
        if (g_hero.ledge_found != 0) {
            hero_set_move_state_l22_pal(HERO_STATE_CLANK_LEDGE_HANG_ENTRY, 1);
            break;
        }
        if ((g_hero.state.current != HERO_STATE_CLANK_LEDGE_JUMP) && (PadPressedWithin(PAD_CROSS, 4, NULL) != 0) && (g_hero.ground_distance > 0.55f)) {
            hero_set_move_state_l22_pal(HERO_STATE_CLANK_GLIDE, 1);
        }
        break;
    }
    case HERO_STATE_CLANK_GLIDE:
        if ((g_hero.state_timer >= 0x1A) && !(g_pad_state.held & PAD_CROSS)) {
            hero_set_move_state_l22_pal(HERO_STATE_CLANK_FALL, 1);
            break;
        }
        if (g_hero.ledge_found != 0) {
            hero_set_move_state_l22_pal(HERO_STATE_CLANK_LEDGE_HANG_ENTRY, 1);
            break;
        }
        if ((g_hero.air_frames != 0) && !((g_hero.motion.pos[2] - g_hero.ground_z) < 0.0f)) {
            break;
        }
        if (g_hero.state_timer < 0x8) {
            g_hero.jump_buffer_lockout = 0xA - g_hero.state_timer;
        }
        if (g_hero.stick_magnitude > 0.3f) {
            hero_set_move_state_l22_pal(HERO_STATE_CLANK_RUN, 1);
            break;
        }
        if (g_hero.air_frames == 0) {
            hero_set_move_state_l22_pal(HERO_STATE_CLANK_IDLE, 1);
        }
        break;
    case HERO_STATE_CLANK_FALL:
        if (g_hero.air_frames == 0) {
            if (g_hero.motion.displacement[2] < -PAL_SPEED(0.15f)) {
                g_hero.motion.displacement[2] = -PAL_SPEED(0.15f);
            }
            if (g_hero.motion.velocity[2] < -PAL_SPEED(0.15f)) {
                g_hero.motion.velocity[2] = -PAL_SPEED(0.15f);
            }
            if (g_hero.health.hp <= 0) {
                hero_set_move_state_l22_pal(HERO_STATE_CLANK_DYING, 1);
            } else if (g_hero.stick_magnitude > 0.5f) {
                if (g_hero.move_lock_timer == 0) {
                    hero_set_move_state_l22_pal(HERO_STATE_CLANK_RUN, 1);
                } else {
                    hero_set_move_state_l22_pal(HERO_STATE_CLANK_IDLE, 1);
                }
            } else {
                hero_set_move_state_l22_pal(HERO_STATE_CLANK_IDLE, 1);
            }
        } else if (g_hero.health.hp > 0) {
            if (g_hero.ledge_found != 0) {
                hero_set_move_state_l22_pal(HERO_STATE_CLANK_LEDGE_HANG_ENTRY, 1);
                break;
            }
            if ((PadPressedWithin(PAD_CROSS, 4, NULL) != 0) && (g_hero.ground_distance > 0.6f)) {
                hero_set_move_state_l22_pal(HERO_STATE_CLANK_GLIDE, 1);
            }
        }
        break;
    case 0x44:
        if ((g_hero.motion.velocity[2] < 0.0f) && (g_hero.grounded_frames != 0)) {
            hero_set_move_state_l22_pal(HERO_STATE_CLANK_IDLE, 1);
        }
        break;
    case HERO_STATE_CLANK_SLIP:
        if (g_hero.state_timer >= 0xFB) {
            hero_record_play_counters_pal();
        }
        if (g_hero.on_slip_ground == 0) {
            if (g_hero.air_frames != 0) {
                hero_set_move_state_l22_pal(HERO_STATE_CLANK_FALL, 1);
            } else {
                hero_set_move_state_l22_pal(HERO_STATE_CLANK_IDLE, 1);
            }
        }
        break;
    case HERO_STATE_CLANK_RUN:
    {
        f32 speed;
        Moby *hero_obj;
        s32 anim;
        if (g_hero.on_slip_ground != 0) {
            hero_set_move_state_l22_pal(HERO_STATE_CLANK_SLIP, 1);
            break;
        }
        if ((g_hero.anim_changing == 0) && (g_hero.motion.full_speed < 0.030000001f) && (hero_obj = g_hero.moby)->next_seq != CLANK_ANIM_WALK) {
            MobyClass *info = hero_obj->pclass;
            s32 n = info->seqs[CLANK_ANIM_WALK]->nframes;
            set_hero_animation_pal(CLANK_ANIM_WALK, (hero_obj->next_frame * n / info->seqs[CLANK_ANIM_RUN]->nframes + 1) % n, 7.0f);
        } else if ((g_hero.anim_changing == 0) && (g_hero.motion.full_speed > 0.036000002f) && (hero_obj = g_hero.moby)->next_seq != CLANK_ANIM_RUN) {
            MobyClass *info = hero_obj->pclass;
            s32 n = info->seqs[CLANK_ANIM_RUN]->nframes;
            set_hero_animation_pal(CLANK_ANIM_RUN, (hero_obj->next_frame * n / info->seqs[CLANK_ANIM_WALK]->nframes + 7) % n, 7.0f);
        }
        speed = g_hero.motion.full_speed;
        if (g_hero.run_quick_turn != 0) {
            speed = 0.060000002f;
        }
        anim = g_hero.moby->next_seq;
        if (anim == 2) {
            g_hero.anim_speed = speed * PAL_TO_USA_SPEED(90.0f);
        } else if (anim == 3) {
            g_hero.anim_speed = speed * 16.666668f;
        }
        if (g_hero.anim_speed < 0.57f) {
            g_hero.anim_speed = 0.57f;
        }
        if (PadPressedWithin(PAD_CROSS, 7, NULL) != 0) {
            hero_set_move_state_l22_pal(HERO_STATE_CLANK_JUMP, 1);
            break;
        }
        if (PadPressedWithin(PAD_SQUARE, 7, NULL) != 0) {
            hero_set_move_state_l22_pal(HERO_STATE_CLANK_ATTACK, 1);
            break;
        }
        if ((g_hero.air_frames >= 4) && ((g_hero.ground_distance > 0.8f) || (g_hero.ground_slope > DEG(50)))) {
            hero_set_move_state_l22_pal(HERO_STATE_CLANK_FALL, 1);
            break;
        }
        if ((g_hero.air_frames == 0) && (g_hero.stick_magnitude < 0.17f)) {
            hero_set_move_state_l22_pal(HERO_STATE_CLANK_IDLE, 1);
        }
        break;
    }
    case HERO_STATE_CLANK_HURT:
        if ((g_hero.state_timer >= 0x1B) && (g_hero.air_frames != 0) && (g_hero.ground_distance > 1.0f)) {
            hero_set_move_state_l22_pal(HERO_STATE_CLANK_FALL, 1);
            break;
        }
        if (g_hero.state_timer >= 0x1E) {
            if (g_hero.health.hp <= 0) {
                hero_set_move_state_l22_pal(HERO_STATE_CLANK_DYING, 1);
            } else {
                hero_set_move_state_l22_pal(HERO_STATE_CLANK_IDLE, 0);
            }
        }
        break;
    case HERO_STATE_CLANK_LEDGE_HANG_ENTRY:
        if (g_hero.anim_flags & MOBY_ANIM_ENDED) {
            hero_set_move_state_l22_pal(HERO_STATE_CLANK_LEDGE_HANG, 1);
        }
        break;
    case HERO_STATE_CLANK_LEDGE_HANG:
        hero_resolve_stick_direction(0, 1.0f);
        *(VecQuad *)point = FLD(g_hero.motion.pos, VecQuad, 0);
        if (hero_find_ledge_grab_pal((s8 *)point, (s8 *)g_hero.motion.rot, NULL) == 0) {
            hero_set_move_state_l22_pal(HERO_STATE_CLANK_FALL, 1);
            g_hero.ledge_probe_cooldown = 0x8;
            break;
        }
        if (((g_hero.stick_magnitude > 0.5f) && (PadPressedWithin(PAD_CROSS, 7, NULL) != 0) && (FastDiffRots(g_hero.motion.move_yaw, g_hero.motion.rot[2]) > DEG_PER_SEC(8100))) || (g_pad_state.held & PAD_R1)) {
            hero_set_move_state_l22_pal(HERO_STATE_CLANK_FALL, 1);
            g_hero.ledge_probe_cooldown = 0x8;
            break;
        }
        if (PadPressedWithin(PAD_CROSS, 7, NULL) != 0) {
            hero_set_move_state_l22_pal(HERO_STATE_CLANK_LEDGE_JUMP, 1);
            break;
        }
        if (g_hero.stick_magnitude > 0.5f) {
            if (FastDiffRots(g_hero.motion.move_yaw, FastAddRotations(FLD(&g_hero, f32, 0x97), DEG(90))) < DEG(45)) {
                qcopy(other_point, g_hero.motion.pos);
                other_point[0] += FastCos(FastAddRotations(g_hero.motion.rot[2], DEG(90))) * 0.3f;
                other_point[1] += FastSin(FastAddRotations(g_hero.motion.rot[2], DEG(90))) * 0.3f;
                if (hero_find_ledge_grab_pal((s8 *)other_point, (s8 *)g_hero.motion.rot, NULL) != 0) {
                    hero_set_move_state_l22_pal(HERO_STATE_CLANK_LEDGE_SHIMMY_YAW_PLUS_90, 1);
                }
                break;
            }
        }
        if (g_hero.stick_magnitude > 0.5f) {
            if (FastDiffRots(g_hero.motion.move_yaw, FastAddRotations(FLD(&g_hero, f32, 0x97), -DEG(90))) < DEG(45)) {
                qcopy(other_point, g_hero.motion.pos);
                other_point[0] += FastCos(FastAddRotations(g_hero.motion.rot[2], -DEG(90))) * 0.3f;
                other_point[1] += FastSin(FastAddRotations(g_hero.motion.rot[2], -DEG(90))) * 0.3f;
                if (hero_find_ledge_grab_pal((s8 *)other_point, (s8 *)g_hero.motion.rot, NULL) != 0) {
                    hero_set_move_state_l22_pal(HERO_STATE_CLANK_LEDGE_SHIMMY_YAW_MINUS_90, 1);
                }
            }
        }
        break;
    case HERO_STATE_CLANK_LEDGE_SHIMMY_YAW_PLUS_90:
    case HERO_STATE_CLANK_LEDGE_SHIMMY_YAW_MINUS_90:
    {
        f32 side;
        *(VecQuad *)point = FLD(g_hero.motion.pos, VecQuad, 0);
        side = DEG(90);
        if (g_hero.state.current == HERO_STATE_CLANK_LEDGE_SHIMMY_YAW_MINUS_90) {
            side = -DEG(90);
        }
        point[0] += FastCos(FastAddRotations(g_hero.motion.rot[2], side)) * 0.3f;
        point[1] += FastSin(FastAddRotations(g_hero.motion.rot[2], side)) * 0.3f;
        hero_resolve_stick_direction(0, 1.0f);
        if ((g_hero.stick_magnitude < 0.5f) || (FastDiffRots(g_hero.motion.move_yaw, FastAddRotations(g_hero.motion.rot[2], side)) > DEG(45)) || (hero_find_ledge_grab_pal((s8 *)point, (s8 *)g_hero.motion.rot, NULL) == 0)) {
            if (g_hero.anim_flags & MOBY_ANIM_ENDED) {
                hero_set_move_state_l22_pal(HERO_STATE_CLANK_LEDGE_HANG, 1);
                break;
            }
        }
        if ((g_hero.stick_magnitude > 0.5f) && (PadPressedWithin(PAD_CROSS, 7, NULL) != 0) && (FastDiffRots(g_hero.motion.move_yaw, g_hero.motion.rot[2]) > DEG_PER_SEC(8100))) {
            hero_set_move_state_l22_pal(HERO_STATE_CLANK_FALL, 1);
            g_hero.ledge_probe_cooldown = 0x21;
            break;
        }
        if (PadPressedWithin(PAD_CROSS, 7, NULL) != 0) {
            hero_set_move_state_l22_pal(HERO_STATE_CLANK_LEDGE_JUMP, 1);
        }
        break;
    }
    case HERO_STATE_GIANT_CLANK_IDLE:
        if (g_hero.move_lock_timer != 0) {
            return;
        }
        if (g_hero.anim_flags & MOBY_ANIM_ENDED) {
            if (g_hero.moby->next_seq != GIANT_CLANK_ANIM_IDLE) {
                set_hero_animation_pal(GIANT_CLANK_ANIM_IDLE, 0, PAL_TO_USA_SPEED(12.0f));
            } else if (g_hero.state_timer >= 0x2B) {
                f32 r = math_random_float_range(0.0f, 1.0f);
                if (r < 0.1f) {
                    set_hero_animation_pal(GIANT_CLANK_ANIM_IDLE_FIDGET_1, 0, 7.0f);
                } else if (r < 0.5f) {
                    set_hero_animation_pal(GIANT_CLANK_ANIM_IDLE_FIDGET_2, 0, 7.0f);
                }
            }
        }
        if (PadPressedWithin(PAD_CROSS, 0xC, NULL) != 0) {
            hero_set_move_state_l22_pal(HERO_STATE_GIANT_CLANK_JUMP, 1);
            break;
        }
        if (PadPressedWithin(PAD_SQUARE, 0xC, NULL) != 0) {
            hero_set_move_state_l22_pal(HERO_STATE_GIANT_CLANK_PUNCH, 1);
            break;
        }
        if ((PadPressedWithin(PAD_TRIANGLE, 7, NULL) != 0) && (player_slot_has_object(g_hero.moby) == 0)) {
            if (g_hero.giant_clank_weapon[3] != 0) {
                hero_set_move_state_l22_pal(HERO_STATE_GIANT_CLANK_TRIANGLE_ATTACK, 1);
                g_hero.giant_clank_weapon[3]--;
            }
            break;
        }
        if ((g_hero.air_frames != 0) && (g_hero.ground_distance > 2.0f)) {
            hero_set_move_state_l22_pal(HERO_STATE_GIANT_CLANK_FALL, 1);
            break;
        }
        hero_resolve_stick_direction(0, 1.0f);
        if ((g_hero.stick_magnitude > 0.22f) && (g_hero.target_speed > 0.0f)) {
            hero_set_move_state_l22_pal(HERO_STATE_GIANT_CLANK_RUN, 1);
            break;
        }
        break;
    case HERO_STATE_GIANT_CLANK_JUMP:
    {
        s32 lo;
        s32 state_frames;
        FLD(g_hero_joint_eases_l22, f32, 0x1334) = PAL_ACCEL(0.015f);
        FLD(g_hero_joint_eases_l22, f32, 0x1338) = PAL_ACCEL(0.3f);
        FLD(g_hero_joint_eases_l22, f32, 0x12F4) = DEG(40);
        if (g_hero.giant_clank_high_jump != 0) {
            FLD(g_hero_joint_eases_l22, f32, 0x1504) = DEG(30);
            FLD(g_hero_joint_eases_l22, f32, 0x15B4) = DEG(30);
        }
        if (g_hero.past_jump_apex != 0) {
            qcopy(point, g_hero.motion.pos);
            point[2] = point[2] - 1.5f;
            coll_sweep_from_object(g_hero.moby, (char *)point, 0x90000, 0, 3.7f, 100.0f, 1.0f, 1, 0);
        }
        lo = g_hero.takeoff_frame;
        state_frames = g_hero.state_timer;
        if (!(lo < state_frames)) {
            break;
        }
        if ((state_frames >= lo + 1) && (g_hero.motion.vertical_speed > PAL_SPEED(0.05f))) {
            EvaluateQuantizedHeight(g_hero.motion.pos, g_hero.motion.velocity, &rise_frames_5b, g_hero.jump_gravity);
            AdjustHeroAnimationSpeedForTargetFrame(g_hero.apex_anim_frame, (f32)rise_frames_5b, g_hero.jump_anim_retime_scale, -1.0f);
            break;
        }
        {
            u8 landed_frames = g_hero.frames_since_landing;
            if (landed_frames != 0) {
                g_hero.frames_since_landing = landed_frames + 1;
            } else if ((g_hero.air_frames == 0) && (g_hero.past_jump_apex != 0)) {
                s32 k;
                g_hero.frames_since_landing = 1;
                FLD(g_camera_l22, f32, 0x160) = 0.15f;
                FLD(g_camera_l22, s32, 0x168) = 0x19;
                FLD(g_camera_l22, s32, 0x16C) = 0;
                k = FloatToInt(g_hero.jump_land_anim_frame) + 3;
                if (g_hero.anim_frame < g_hero.target_anim_frame) {
                    set_hero_animation_pal(hero_moby->next_seq, k, 5.0f);
                }
            }
        }
        if (g_hero.frames_since_landing != 0) {
            g_hero.anim_speed = 1.0f;
        } else if (g_hero.past_jump_apex != 0) {
            s32 a;
            if ((s32)hero_moby->next_frame < FloatToInt(g_hero.target_anim_frame)) {
                s32 k;
                g_hero.past_apex_frames = FloatToInt(hero_find_collision_time(90.0f, g_hero.jump_gravity, -1.0f));
                AdjustHeroAnimationSpeedForTargetFrame(g_hero.target_anim_frame, (f32)g_hero.past_apex_frames, g_hero.jump_anim_retime_scale, -1.0f);
                k = FloatToInt(g_hero.jump_land_anim_frame) + 1;
                if (g_hero.anim_speed > 1.8f) {
                    set_hero_animation_pal(hero_moby->next_seq, k, (f32)(g_hero.past_apex_frames + 2));
                }
                if (g_hero.anim_speed < 0.2f) {
                    g_hero.anim_speed = 0.2f;
                }
                if (g_hero.anim_speed > 2.7f) {
                    g_hero.anim_speed = 2.7f;
                }
            }
            a = FloatToInt(g_hero.anim_frame);
            if (a == FloatToInt(g_hero.target_anim_frame)) {
                g_hero.anim_speed = 0;
            }
        }
        if ((g_hero.frames_since_landing != 0) && (g_hero.move_lock_timer == 0) && (PadPressedWithin(PAD_CROSS, 3, NULL) != 0) && (g_hero.air_frames < 0xC)) {
            hero_resolve_stick_direction(0, 1.0f);
            hero_set_move_state_l22_pal(HERO_STATE_GIANT_CLANK_JUMP, 1);
            break;
        }
        if (g_hero.frames_since_landing >= 0x9) {
            g_hero.camera_id = HERO_CAMERA_FOLLOW;
            hero_resolve_stick_direction(0, 1.0f);
            if ((g_hero.anim_flags & MOBY_ANIM_ENDED) || (g_hero.frames_since_landing >= 0xD)) {
                hero_set_move_state_l22_pal(HERO_STATE_GIANT_CLANK_IDLE, 1);
                break;
            }
            if ((g_hero.target_speed > g_hero_distance_params[0][2]) && (g_hero.stick_magnitude > 0.5f) && (g_hero.move_lock_timer == 0) && (FastDiffRots(g_hero.motion.move_yaw, g_hero.motion.rot[2]) < (PI / 2))) {
                hero_set_move_state_l22_pal(HERO_STATE_GIANT_CLANK_RUN, 1);
                break;
            }
        }
        break;
    }
    case HERO_STATE_GIANT_CLANK_FALL:
        if (g_hero.past_jump_apex != 0) {
            qcopy(point, g_hero.motion.pos);
            point[2] = point[2] - 1.0f;
            coll_sweep_from_object(g_hero.moby, (char *)point, 0x30000, 0, 3.5f, 2.0f, 1.0f, 1, 0);
        }
        if ((g_hero.still_frames != 0) && (PadPressedWithin(PAD_CROSS, 0x8, NULL) != 0)) {
            hero_set_move_state_l22_pal(HERO_STATE_GIANT_CLANK_JUMP, 1);
            break;
        }
        if (g_hero.air_frames != 0) {
            break;
        }
        if (g_hero.motion.displacement[2] < -PAL_SPEED(0.15f)) {
            g_hero.motion.displacement[2] = -PAL_SPEED(0.15f);
        }
        if (g_hero.motion.velocity[2] < -PAL_SPEED(0.15f)) {
            g_hero.motion.velocity[2] = -PAL_SPEED(0.15f);
        }
        FLD(g_camera_l22, f32, 0x160) = 0.15f;
        FLD(g_camera_l22, s32, 0x168) = 0x19;
        FLD(g_camera_l22, s32, 0x16C) = 0;
        if (g_hero.vehicle_hud_time <= 0) {
            hero_set_move_state_l22_pal(HERO_STATE_GIANT_CLANK_DYING, 1);
            break;
        }
        if ((g_hero.stick_magnitude > 0.5f) && (g_hero.move_lock_timer == 0)) {
            hero_set_move_state_l22_pal(HERO_STATE_GIANT_CLANK_RUN, 1);
        } else {
            hero_set_move_state_l22_pal(HERO_STATE_GIANT_CLANK_IDLE, 1);
        }
        break;
    case HERO_STATE_GIANT_CLANK_PUNCH:
    {
        f32 lim = 15.0f;
        if (g_hero.moby->next_seq == GIANT_CLANK_ANIM_PUNCH + 2) {
            lim = 25.5f;
        }
        if ((g_hero.anim_changing == 0) && (g_hero.anim_frame > lim) && (g_hero.state_timer >= 0x12) && (PadPressedWithin(PAD_SQUARE, 0xE, NULL) != 0)) {
            hero_set_move_state_l22_pal(HERO_STATE_GIANT_CLANK_PUNCH, 1);
        }
        if (((g_hero.anim_frame > 28.5f) && (g_hero.anim_changing == 0)) || (g_hero.anim_flags & MOBY_ANIM_ENDED)) {
            hero_set_move_state_l22_pal(HERO_STATE_GIANT_CLANK_IDLE, 0);
            break;
        }
        if ((g_hero.anim_frame > 19.0f) && (g_hero.anim_changing == 0) && (g_hero.stick_magnitude > 0.75f)) {
            hero_set_move_state_l22_pal(HERO_STATE_GIANT_CLANK_RUN, 0);
            set_hero_animation_pal(GIANT_CLANK_ANIM_RUN, 0x12, 9.0f);
        }
        break;
    }
    case HERO_STATE_GIANT_CLANK_TRIANGLE_ATTACK:
        if (g_hero.anim_flags & MOBY_ANIM_ENDED) {
            hero_set_move_state_l22_pal(HERO_STATE_GIANT_CLANK_IDLE, 1);
            break;
        }
        if (g_hero.anim_changing != 0) {
            break;
        }
        if (g_hero.anim_frame > 32.0f) {
            hero_set_move_state_l22_pal(HERO_STATE_GIANT_CLANK_IDLE, 1);
        }
        break;
    case HERO_STATE_GIANT_CLANK_RUN:
        g_hero.anim_speed = g_hero.motion.full_speed * 6.666667f;
        if (g_hero.anim_speed < 0.75f) {
            g_hero.anim_speed = 0.75f;
        }
        if (PadPressedWithin(PAD_CROSS, 0xC, NULL) != 0) {
            hero_set_move_state_l22_pal(HERO_STATE_GIANT_CLANK_JUMP, 1);
            break;
        }
        if (PadPressedWithin(PAD_SQUARE, 7, NULL) != 0) {
            hero_set_move_state_l22_pal(HERO_STATE_GIANT_CLANK_PUNCH, 1);
            break;
        }
        if (PadPressedWithin(PAD_TRIANGLE, 7, NULL) != 0) {
            if (g_hero.giant_clank_weapon[3] != 0) {
                hero_set_move_state_l22_pal(HERO_STATE_GIANT_CLANK_TRIANGLE_ATTACK, 1);
                g_hero.giant_clank_weapon[3]--;
            }
            break;
        }
        if ((g_hero.air_frames >= 4) && (g_hero.ground_distance > 1.5f) && ((g_hero.ground_distance > 1.5f) || (g_hero.ground_slope > DEG(50)))) {
            hero_set_move_state_l22_pal(HERO_STATE_GIANT_CLANK_FALL, 1);
            break;
        }
        if (g_hero.air_frames != 0) {
            break;
        }
        if ((g_hero.stick_magnitude < 0.17f) && (g_hero.state_timer >= 0x12)) {
            hero_set_move_state_l22_pal(HERO_STATE_GIANT_CLANK_IDLE, 1);
        }
        break;
    case HERO_STATE_GIANT_CLANK_HURT:
    case 0x5A:
        if ((g_hero.grounded_frames != 0) && (g_hero.state_timer >= 0x2B)) {
            hero_set_move_state_l22_pal(HERO_STATE_GIANT_CLANK_IDLE, 1);
            break;
        }
        if ((g_hero.state_timer >= 0x22) || (g_hero.anim_flags & MOBY_ANIM_ENDED)) {
            if (g_hero.vehicle_hud_time <= 0) {
                hero_set_move_state_l22_pal(HERO_STATE_GIANT_CLANK_DYING, 1);
                break;
            }
            set_hero_animation_pal(0xE, 0, 9.0f);
        }
        break;
    case HERO_STATE_LOOK_WITH_WEAPON:
        if ((g_hero.vehicle_mode == HERO_AS_RATCHET) && ((g_hero.item_anim_held == 0) || (g_hero.hide_hero != 0))) {
            if (g_pad_state.held & PAD_R1) {
                set_hero_animation_pal(HERO_ANIM_CROUCH, 0, 7.0f);
            } else {
                set_hero_animation_pal(shop_get_entry_for_state(1), 0, 7.0f);
            }
        }
        if (!(g_pad_state.held & PAD_L1)) {
            if (g_hero.state.current == HERO_STATE_LOOK_WITH_WEAPON) {
                s32 anim;
                hero_set_move_state_l22_pal(HERO_STATE_IDLE, 0);
                anim = shop_get_entry_for_state(1);
                if (g_hero.moby->next_seq != anim) {
                    set_hero_animation_pal(anim, 0, 7.0f);
                }
            }
            g_hero_action_flag_l22 = 0;
        }
        break;
    case HERO_STATE_WALLOPER_ATTACK:
        if (((s32)g_hero.items[0].moby != 0) && (g_hero.anim_changing == 0) && (g_hero.anim_frame > 20.0f)) {
            hero_set_move_state_l22_pal(HERO_STATE_IDLE, 0);
        }
        break;
    case HERO_STATE_GLOVE_THROW:
        if (g_hero.anim_frame > 19.0f) {
            if (PadPressedWithin(PAD_CROSS, 0x9, NULL) != 0) {
                if (g_pad_state.held & PAD_R1) {
                    hero_choose_jump_or_roll_move_pal();
                    break;
                }
                hero_set_move_state_l22_pal(HERO_STATE_JUMP, 1);
                break;
            }
        }
        if (g_hero.anim_frame >= 21.0f) {
            hero_set_move_state_l22_pal(HERO_STATE_IDLE, 0);
        }
        break;
    default:
        break;
    }
end:
    if (old_action != g_hero.state.control_mode) {
        hero_clear_tracked_slots();
    }
    previous_state = g_hero.state.prev;
    if (((previous_state == HERO_STATE_FIDGET) && (g_hero.state.current != HERO_STATE_FIDGET_END)) || ((previous_state == HERO_STATE_FIDGET_END) && (g_hero.fidget_moby != 0))) {
        hero_clear_target_flags();
    }
    if (old_step != g_hero.state.step) {
        g_hero.step_frames = 0;
    }
    if (old_anim != hero_moby->next_seq) {
        g_hero.anim_seq_frames = 0;
    }
}
