#include "common.h"
#include "structs/moby_trail.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "vector_math.h"
#include "game/camera.h"
#include "game/collision.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "game/particles.h"
#include "game/audio.h"
#include "game/ui.h"
#include "structs/camera.h"
#include "enums/hero_anim.h"
#include "structs/usage_stat.h"
#include "structs/voice.h"
#include "structs/pad.h"
#include "structs/vector.h"
#include "structs/moby.h"
#include "enums/item_id.h"
#include "structs/hero_attack.h"
#include "structs/hero.h"
#include "structs/hit_info.h"

extern int moby_is_in_special_class_range(struct Moby *moby);
extern void moby_trail_start(void *target, struct MobyTrail *object);
extern void moby_trail_update(int, int);

extern f32 g_hero_speed_by_step[];
extern char g_drive_velocity_view[];
extern UsageStat g_progress_statistics[];
extern u32 g_frame_counter MACRO_ADDR;
extern s32 g_current_map_index MACRO_ADDR;
extern u8 g_status_flag_b[0x40] MACRO_ADDR;
extern u8 g_hero_override_flag MACRO_ADDR;
extern f32 g_hero_walk_speed_ranges_l11[][4] MACRO_ADDR;
extern s32 g_spherical_world_l11 MACRO_ADDR;
extern u8 g_hero_state_table_l11[];
extern s32 g_level_frame_count_l11 MACRO_ADDR;
extern CameraSystem g_camera_l11;
extern u8 g_nearby_mobys_l11[];
extern HeroEase g_hero_joint_eases_l11[];
extern HeroAttack g_hero_state_params_l11[];
extern s32 coll_process_hit(f32, s32, s32, s32, s32);
extern void make_hit_descriptor(s32, s32, s32, f32, s32);
extern int coll_sweep_from_object(s32, s32, s32, f32, f32, f32, s32, s32, s32);
extern void moby_queue_hit(s32, s32, s32, s32, s32, f32);
extern void part_spawn_white_flash_pal(s32, s32, s32, f32);
extern void pad_clamp_stick_to_unit_range(s32, s32, f32);
extern float AdjustHeroAnimationSpeedForTargetFrame(f32, f32, f32, f32);
extern void hero_start_pose_offset(f32, f32, f32);
extern void EmitHeroTimedEffects_pal(void);
extern void ProbeHeroAirborneWallContact_pal(void);
extern s32 hero_find_ledge_grab_pal(s32, s32, s32);
extern s32 hero_slot_item_id(s32);
extern void hero_update_turn_from_anim_pal(void);
extern void hero_resolve_stick_direction(f32, s32);
extern void hero_refresh_speed_from_timer_pal(void);
extern void hero_rotate_matrix(f32, f32, f32);
extern void hero_steer_heading(s32, f32, f32, f32);
extern void hero_set_turn_rates_pal(void);
extern void hero_approach_speed(f32, f32);
extern void hero_compute_push_direction(f32);
extern void hero_set_push_direction(s32);
extern void hero_cancel_velocity_into_wall_pal(void);
extern void hero_build_move_impulse(f32, f32);
extern f32 hero_get_speed_along_forward(s32);
extern void hero_approach_velocity_pal(f32);
extern void ApplyHeroGravityAndJumpMotion_pal(void);
extern void hero_update_hop_velocity_pal(void);
extern void hero_select_aim_target_l00(f32, f32, f32);
extern void hero_apply_mode_pose_offsets_pal(void);
extern void UpdateHeroMotionResponseParameters_pal(void);
extern void UpdateHeroLeanAndSwayParameters(void);
extern void hero_apply_reference_tilt_rotation(s32, s32, s32, f32, f32, f32);
extern void hero_shrink_vector_by_amount(f32);
extern f32 hero_get_direction_angle_delta(s32, s32);
extern s32 hero_play_sound(s32, s32);
extern void hero_try_surface_push_response(f32, f32, f32);
extern void part_emit_effects_at_nearby_mobys_pal(s32, s32);
extern void part_emit_hero_radial_particles_pal(void);
extern void hero_setup_attached_object_transform_pal(void);
extern s32 hero_try_start_grab_pal(void);
extern void set_hero_animation_pal(s32, s32, f32);
extern void hero_apply_mode_transform(s32, s32, f32);
extern void hero_build_relative_point(s32, s32, f32, f32, f32);
extern void hero_apply_mode_transform_reversed(s32, s32, f32);
extern void moby_trail_add_copy(s32, s32, s32, f32);
extern void UpdateHeroAimTarget(f32, f32, f32);
extern s32 hero_get_gadget_value(s32);
extern void DeflectHeroOffSteepSurface_pal(s32);
extern char g_impact_effect_data[] MACRO_ADDR;
extern void moby_raise_state_to_8_l00();
extern void moby_raise_state_to_eight_copy();

/* Runs every frame for the hero (PAL). It looks at the current hero state and moves, animates and
   switches the hero accordingly. */
void hero_update_state_machine_l11_pal(void) {
    f32 speed62;
    s32 lim67;
    s32 *cnt32;
    f32 spray_angle;
    f32 spray_speed;
    f32 offset_length;
    f32 negated_offset_length;
    s32 next_path_node;
    s32 frames_past_path_end;
    f32 v0[4] __attribute__((aligned(16)));
    f32 v10[4] __attribute__((aligned(16)));
    f32 v20[4] __attribute__((aligned(16)));
    f32 v30[4] __attribute__((aligned(16)));
    f32 v40[4] __attribute__((aligned(16)));
    f32 v50[4] __attribute__((aligned(16)));
    f32 m60[16] __attribute__((aligned(16)));
    f32 yaw_angles[4] __attribute__((aligned(16)));
    f32 vB0[4] __attribute__((aligned(16)));
    f32 anchor_offset[4] __attribute__((aligned(16)));
    f32 side_offset[4] __attribute__((aligned(16)));
    f32 stick_turn;
    f32 k03;
    s32 next_anim;
    s32 next_anim_blend;
    f32 speed_accel;
    void *pending_impulse;
    Moby *face_moby_aa4;
    void* var_s1_5_u2;
    f32 launch_accel;
    void* var_a1_5_u2;
    s32 var_a0_2_u2;
    void* var_s0_3_u2;
    s32 var_v0_8_u2;
    s32 var_v1_4_u2;
    void* var_a0_13_u2;
    s32 var_a0_2_u3;
    void* var_s0_3_u3;
    s32 lim;
    s32 trail_switch_frame;
    s32 gravity_start_frame;
    s32 trail_mode;
    f32 k02;
    s32 cntA40;

    f32 spE0;
    f32 spE4;
    f32 solve_root;
    f32 spEC;
    f32 clamped_speed;
    f32 horizontal_speed;
    f32 vertical_speed_s14;
    s32 spFC;
    f32 sp100;
    s32 sp104;
    f32 sp108;
    f32 sp10C;
    f32 glide_vertical_speed;
    s32 entry_substate;
    s32 entry_anim;
    s32 sp11C;
    f32 turn_anim_rate;
    f32 side_angle;
    f32 side_offset_y;
    f32 swing_speed_2d;
    f32 swing_push_y;
    f32 air_target_distance;
    f32 hit_y_ahead;
    f32 temp_f0_16;
    f32 hit_y_right;
    f32 temp_f0_18;
    f32 hit_y_left;
    f32 half_lean;
    f32 temp_f0_21;
    f32 temp_f0_22;
    f32 temp_f0_23;
    f32 temp_f0_24;
    f32 temp_f0_25;
    f32 temp_f0_26;
    f32 temp_f0_27;
    f32 temp_f0_28;
    f32 raised_z;
    f32 temp_f0_2;
    f32 goal_distance;
    f32 temp_f0_3;
    f32 target_distance;
    f32 pull_offset_y;
    f32 frames_left;
    f32 temp_f0_7;
    f32 push_y;
    f32 speed_now;
    f32 max_speed;
    f32 temp_f12_2;
    f32 temp_f12_3;
    f32 hover_vertical_speed;
    f32 hero_height;
    f32 damped_speed;
    f32 temp_f12_7;
    f32 temp_f1;
    f32 temp_f1_10;
    f32 temp_f1_11;
    f32 sink_ratio_override;
    f32 temp_f1_13;
    f32 temp_f1_14;
    f32 hero_z;
    f32 landing_value;
    f32 attack_frame_4d;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f1_5;
    f32 height_above_ground;
    f32 attack_frame;
    f32 combo_turn_size;
    f32 temp_f1_9;
    f32 temp_f20;
    f32 temp_f20_10;
    f32 temp_f20_11;
    f32 temp_f20_12;
    f32 temp_f20_13;
    f32 temp_f20_14;
    f32 temp_f20_15;
    f32 saved_speed;
    f32 temp_f20_17;
    f32 prior_stick_angle;
    f32 temp_f20_19;
    f32 temp_f20_2;
    f32 drag_amount;
    f32 prev_rope_length;
    f32 rope_length_change;
    f32 swing_period_frames;
    f32 temp_f20_7;
    f32 reach_error;
    f32 stick_angle;
    f32 temp_f21;
    f32 temp_f21_2;
    f32 temp_f21_3;
    f32 temp_f22;
    f32 hit_yaw;
    f32 temp_f22_3;
    f32 prev_vertical_speed;
    f32 temp_f2;
    f32 turn_error;
    f32 sharp_turn_error;
    f32 temp_f2_4;
    f32 temp_f2_5;
    f32 hover_height;
    f32 tracked_z;
    f32 temp_f3;
    f32 var_f0;
    f32 hover_damping;
    f32 var_f0_11;
    f32 decel_s16;
    f32 var_f0_13;
    f32 var_f0_14;
    f32 var_f0_15;
    f32 var_f0_2;
    f32 turn_needed_other_way;
    f32 attack_reach;
    f32 turn_needed_s13;
    f32 var_f0_6;
    f32 var_f0_7;
    f32 var_f0_8;
    f32 var_f0_9;
    f32 ramp_scale;
    f32 var_f12_10;
    f32 var_f12_11;
    f32 target_gap;
    f32 var_f12_14;
    f32 lunge_scale;
    f32 var_f12_16;
    f32 var_f12_17;
    f32 pose_pitch_target;
    f32 hover_accel;
    f32 var_f12_20;
    f32 turn_accel_s40;
    f32 var_f12_22;
    f32 var_f12_4;
    f32 var_f12_5;
    f32 var_f12_6;
    f32 var_f12_7;
    f32 target_lean;
    f32 var_f12_9;
    f32 var_f14;
    f32 var_f14_2;
    f32 frames_to_stop;
    f32 skid_scale;
    f32 turn_slowdown;
    f32 var_f1_4;
    f32 var_f1_5;
    f32 decel;
    f32 var_f20_10;
    f32 var_f20_11;
    f32 var_f20_12;
    f32 slide_speed;
    f32 target_yaw;
    f32 anchor_yaw;
    f32 push_strength;
    f32 max_fall_speed;
    f32 turn_needed;
    f32 accel_factor;
    f32 run_decel;
    f32 var_f20_9;
    f32 rise_speed;
    f32 var_f21_2;
    f32 reach_window;
    f32 turn_rate;
    f32 var_f21_5;
    f32 var_f21_6;
    f32 var_f21_7;
    f32 max_lunge_scale;
    f32 glide_speed;
    f32 sink_ratio;
    f32 var_f2;
    f32 skid_speed_cap;
    f32 lean_amount;
    f32 air_skid_cap;
    f32 var_f2_5;
    s16 temp_a2_5;
    s32 temp_v0_4;
    s16 pending_swing;
    s32 temp_v1_10;
    s32 temp_v1_9;
    s32 attack_kind_4d;
    s32 turn_anim;
    s32 temp_a0_5;
    s32 temp_a0_7;
    s32 temp_a0_8;
    s32 temp_a0_9;
    s32 temp_a1_3;
    Moby *air_target;
    Moby *combo_target;
    s32 temp_a1_7;
    s32 jump_frames;
    s32 temp_a2;
    s32 temp_a2_2;
    s32 voice_slot_weapon;
    s32 voice_slot_default;
    s32 temp_s0_5;
    s32 hit_joint;
    s32 temp_s7;
    s32 temp_v0;
    s32 hit_count;
    s32 temp_v0_13;
    s32 temp_v0_14;
    s32 temp_v0_15;
    s32 temp_v0_16;
    s32 swipe_hit_count;
    s32 temp_v0_2;
    s32 temp_v1_12;
    s32 temp_v1_14;
    s32 substate_s24;
    s32 attack_frames;
    s32 attack_kind;
    s32 attack_kind_switch;
    s32 combo_frames;
    s32 temp_v1_23;
    s32 strike_frames;
    s32 temp_v1_26;
    s32 flip_frames;
    s32 long_jump_frames;
    s32 temp_v1_4;
    s32 temp_v1_5;
    s32 temp_v1_6;
    s32 temp_v1_7;
    s32 temp_v1_8;
    s32 var_a0;
    s32 var_a0_10;
    s32 var_a0_11;
    s32 thrust_held;
    s32 ground_velocity;
    s32 var_a0_4;
    s32 var_a0_5;
    s32 skip_aim;
    s32 should_aim;
    s32 var_a1_2;
    s32 var_a2;
    s32 hit_index;
    s32 swipe_hit_index;
    s32 var_s1;
    s32 force_lunge;
    s32 turn_other_way;
    s32 below_anchor;
    s32 var_v0;
    s32 var_v0_2;
    s32 swinging_forward;
    s32 var_v0_5;
    s32 var_v0_6;
    s32 var_v0_7;
    s32 table_offset;
    s32 var_v1;
    s32 var_v1_2;
    s32 may_aim_combo;
    s32 speed_table;
    s32* var_s1_4;
    s32* var_s1_6;
    u16 temp_v0_3;
    u16 temp_v1_11;
    u16 temp_v1_2;
    u32 temp_a0;
    u32 state_idle;
    u32 temp_v1_13;
    u32 temp_v1_27;
    u32 temp_v1_28;
    u32 temp_v1_29;
    u32 temp_v1_30;
    u32 temp_v1_31;
    u32 jump_state;
    u32 jump_state_2;
    u32 state_stop;
    u32 var_a1_3;
    u8 temp_a0_14;
    u8 anim_now;
    u8 temp_v1_25;
    u8 var_a0_6;
    void* temp_a0_10;
    void* temp_a0_11;
    void* temp_a0_12;
    void* temp_a0_13;
    void* temp_a0_15;
    VoicePoolRow *voice_record_weapon;
    VoicePoolRow *voice_record_default;
    Moby *walk_moby;
    void* temp_a0_6;
    void* temp_a1;
    Moby *carrier_moby;
    void* temp_a1_6;
    Moby *hero_moby;
    void* hero7C;
    f32 pitch_to_target;
    f32 gauge_angle;
    f32 min_swing_speed;
    void* heroA30;
    void* temp_s0;
    void* temp_s0_2;
    void* temp_s0_3;
    MobyTrail *history_record;
    void* temp_s0_6;
    void* temp_s0_7;
    void* temp_s0_8;
    void* temp_s1;
    void* temp_s1_2;
    void* temp_s1_3;
    void* temp_s1_4;
    HeroMotion *attack_position;
    HeroMotion *position_s1f;
    void* temp_s1_7;
    void* temp_s1_8;
    void* temp_s2;
    HeroMotion *swing_position;
    HeroAttack *attack_entry;
    Moby *weapon_moby;
    void* temp_s2_5;
    void* temp_s4;
    void* temp_s4_2;
    HeroMotion *swing_base_position;
    Moby *moby_swing_back;
    Moby *target_s24;
    void* temp_v0_6;
    Moby *speed_limit_moby;
    Moby *moby_swing_fwd;
    Moby *anim_moby;
    Moby *anchor_moby;
    void* temp_v1_32;
    HeroAttack *attack_params_4d;
    Hero *hero_base;
    void* temp_v1_39;
    void* var_a0_13;
    void* var_a0_7;
    void* var_a1_5;
    void* var_s0_3;
    void* var_s1_5;
    Moby *face_moby_b10;

    entry_substate = g_hero.state.step;
    hero_moby = g_hero.moby;
    entry_anim = (s32) hero_moby->next_seq;
    switch (g_hero.state.current) {
    case HERO_STATE_IDLE:
    case HERO_STATE_LOOK:
    case HERO_STATE_STOP:
    case HERO_STATE_CROUCH:
    case HERO_STATE_VISIBOMB:
    case HERO_STATE_LOOK_WITH_WEAPON:
    case HERO_STATE_STAND_STILL_30:
    case HERO_STATE_DYING:
    case HERO_STATE_MAGNET_ATTACK:
    case HERO_STATE_STAND_STILL:
    case HERO_STATE_ELECTRIC_DEATH:
        hero_build_move_impulse(0.5f, PAL_SPEED(PER_SEC(2)));
        hero_try_surface_push_response(3.7f, 0.0f, 0.35f);
        hero_resolve_stick_direction(1.0f, 0);
        state_idle = g_hero.state.current;
        if ((state_idle == HERO_STATE_LOOK) || (state_idle == HERO_STATE_LOOK_WITH_WEAPON)) {
            if (g_hero.hide_hero != 0) {
                (*(VecQuad*)v0) = 0;
                v0[0] = 1.0f;
                matrix_mul_vec3((s32) g_hero.motion.move_dir, (s32)((VecQuad*)v0), (s32)g_camera_l11.matrix[0]);
                g_hero.motion.move_yaw = g_camera_l11.rot[2];
                hero_steer_heading(0, PAL_ACCEL(1.0f), 0.0f, PAL_SPEED(PER_SEC(DEG(10000))));
                if ((g_hero.item_hands != 0) && (g_hero.state_timer == 0x64)) {
                    if (g_progress_statistics[18].count < 0xFFFF) {
                        g_progress_statistics[18].count++;
                    }
                    if (PAL_FRAMES(g_frame_counter) > g_progress_statistics[18].last_time) {
                        g_progress_statistics[18].last_time = PAL_FRAMES(g_frame_counter);
                    }
                    g_progress_statistics[18].level_mask = g_progress_statistics[18].level_mask | (1 << g_current_map_index) | 0x80000000;
                }
            }
        }
        if (g_hero.state.current == HERO_STATE_STOP) {
            if (hero_try_start_grab_pal() != 0) {
                break;
            }
        }
        if (g_hero.state.current == HERO_STATE_CROUCH) {
            if ((g_hero.stick_magnitude > 0.2f) || (anim_now = g_hero.moby->next_seq, (anim_now == 0xE)) || (anim_now == 0xF)) {
                if (g_hero.state.current == HERO_STATE_CROUCH) {
                    hero_steer_heading(0, PAL_ACCEL(0.002f), PAL_ACCEL(0.07f), 0.13962635f);
                }
                if (math_fabs(g_hero.motion.yaw_rate) > 0.0069813184f) {
                    turn_anim = g_hero.motion.yaw_rate < 0.0f;
                    turn_anim += 0xE;
                    if (g_hero.moby->next_seq != turn_anim) {
                        set_hero_animation_pal(turn_anim, 0, 4.0f);
                    }
                    turn_anim_rate = math_fabs(g_hero.motion.yaw_rate) * 12.564863f;
                    g_hero.anim_speed = turn_anim_rate;
                    if (turn_anim_rate < 0.55f) {
                        g_hero.anim_speed = 0.55f;
                    }
                    if (g_hero.anim_speed > 2.5f) {
                        g_hero.anim_speed = 2.5f;
                    }
                } else if (g_hero.motion.yaw_rate == 0.0f) {
                    if (g_hero.moby->next_seq != HERO_ANIM_CROUCH) {
                        set_hero_animation_pal(HERO_ANIM_CROUCH, 0, 6.0f);
                    }
                }
            }
        }
            state_stop = g_hero.state.current;
            g_hero.target_speed = 0.0f;
            if (state_stop == HERO_STATE_STOP) {
                ramp_scale = g_hero.motion.move_slope + 1.0f;
                if (ramp_scale > 1.0f) {
                    ramp_scale = 1.0f;
                }
                walk_moby = g_hero.moby;
                decel = ramp_scale * 0.0108f;
                g_hero.stop_decel = decel;
                if (walk_moby->seq == walk_moby->next_seq) {
                    frames_to_stop = g_hero.motion.flat_speed / decel;
                    if ((frames_to_stop > 4.0f) && ((f32) walk_moby->next_frame < 5.5f)) {
                        AdjustHeroAnimationSpeedForTargetFrame(13.0f, frames_to_stop, 0.5f, -1.0f);
                        if (g_hero.anim_speed > 1.1f) {
                            g_hero.anim_speed = 1.1f;
                        }
                    } else if ((f32) g_hero.moby->next_frame > 6.5f) {
                        g_hero.anim_speed = 1.0f;
                    }
                }
            } else {
                decel = (state_stop == HERO_STATE_CROUCH) ? 0.0108f : PAL_ACCEL(PER_SEC_SQ(17.7f));
            }
            hero_approach_speed(0.0f, decel);
            vec_clear_128((s32)g_hero.motion.velocity);
            hero_shrink_vector_by_amount(decel);
            if ((g_hero.on_magnet_ground != 0) && (g_status_flag_b[3] != 0)) {
                ground_velocity = g_hero.motion.velocity;
                if (g_hero.ground_distance > 0.2f) {
                    hero_apply_mode_transform(ground_velocity, ground_velocity + 0x30, 0.0088f);
                } else {
                    hero_apply_mode_transform((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, 0.0216f);
                    if (g_hero.ground_moby != 0) {
                        qcopy(g_hero.motion.pos, g_hero.ground_point);
                        g_hero.ground_distance = 0.0f;
                        g_hero.air_frames = 0;
                    }
                }
            } else {
                DeflectHeroOffSteepSurface_pal(0);
                if (g_hero.air_frames == 0) {
                    hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.velocity, 0.0216f);
                } else {
                    hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.resolved_velocity_z, PAL_ACCEL(PER_SEC_SQ(25)));
                    hero_cancel_velocity_into_wall_pal();
                }
            }
        break;
    case HERO_STATE_BIKE_85:
        carrier_moby = g_hero.ship_moby;
        qcopy(g_hero.motion.pos, carrier_moby->position);
        qcopy(g_hero.motion.rot, carrier_moby->rot);
        break;
    case HERO_STATE_BIKE_RACE:
        FastVecScale((s32)((VecQuad*)v0), (s32)g_hero.gravity_dir, -1.0f);
        target_lean = 0.0f;
        if (g_hero.stick_magnitude > 0.2f) {
            target_lean = -g_hero.stick_y * 0.75f;
        }
        math_spring_float_to_goal((s32)&g_hero.slip_lean, (s32)&g_hero.slip_lean_vel, target_lean, 0.01008f, PAL_ACCEL(0.3f), PAL_SPEED(0.03f));
        FastVecScale((s32) ((VecQuad*)v50), (s32)((u8 *)&g_hero), g_hero.slip_lean);
        FastVecAdd((s32)((VecQuad*)v0), (s32)((VecQuad*)v0), (s32) ((VecQuad*)v50));
        vec_scale_to_length((s32)((VecQuad*)v0), (s32)((VecQuad*)v0), 1.0f);
        hero_apply_reference_tilt_rotation((s32)((VecQuad*)v0), (s32) ((VecQuad*)v10), 0, PAL_ACCEL(0.025f), PAL_ACCEL(0.4f), 0.0f);
        g_hero.ground_speed = PAL_SPEED(PER_SEC(13));
        vec_scale_to_length((s32)g_hero.motion.velocity, (s32)((u8 *)&g_hero), PAL_SPEED(PER_SEC(13)));
        cam_set_view_space_height((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, 0.0f);
        vec_clear_128((s32)((VecQuad*)v0));
        v0[1] = -g_hero.stick_x;
        matrix_mul_vec3((s32)g_hero.motion.move_dir, (s32)((VecQuad*)v0), (s32)g_camera_l11.matrix[0]);
        hero_steer_heading(0, PAL_ACCEL(0.02f), PAL_ACCEL(0.3f), 0.04188791f);
        break;
    case HERO_STATE_WAIT_FOR_ITEM_RELEASE_THEN_IDLE:
        next_anim = -1;
        next_anim_blend = 0;
        if (g_hero.on_ice_ground != 0) {
            hero_build_move_impulse(0.7f, 0.0f);
        } else {
            hero_build_move_impulse(0.5f, PAL_SPEED(PER_SEC(2)));
        }
        hero_try_surface_push_response(3.7f, 0.0f, 0.35f);
        hero_resolve_stick_direction(1.0f, 0);
        hero_approach_speed(PAL_ACCEL(PER_SEC_SQ(17.7f)), PAL_ACCEL(PER_SEC_SQ(17.7f)));
        vec_clear_128((s32)g_hero.motion.velocity);
        hero_shrink_vector_by_amount(PAL_ACCEL(PER_SEC_SQ(17.7f)));
        if (g_hero.air_frames != 0) {
            hero_apply_mode_transform((s32)g_hero.motion.velocity, (s32) g_hero.motion.displacement, PAL_ACCEL(PER_SEC_SQ(25)));
            hero_cancel_velocity_into_wall_pal();
        } else {
            hero_apply_mode_transform((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, 0.0216f);
        }
        if ((next_anim != -1) && (g_hero.moby->seq != HERO_ANIM_ITEM_RELEASE)) {
            set_hero_animation_pal(next_anim, 0, (f32) next_anim_blend);
        } else {
            anim_moby = g_hero.moby;
            if ((anim_moby->anim_flags & 2) && (anim_moby->seq == 0x36)) {
                set_hero_animation_pal(hero_get_gadget_value(0), 0, 4.0f);
            }
        }
        break;
    case HERO_STATE_PULL_SHOOT:
    case HERO_STATE_PULL:
        hero_try_surface_push_response(3.7f, 0.0f, 0.35f);
        g_hero.target_speed = 0.0f;
        hero_approach_speed(PAL_ACCEL(PER_SEC_SQ(17.7f)), PAL_ACCEL(PER_SEC_SQ(17.7f)));
        vec_clear_128((s32)g_hero.motion.velocity);
        hero_shrink_vector_by_amount(PAL_ACCEL(PER_SEC_SQ(17.7f)));
        if (g_hero.air_frames != 0) {
            hero_apply_mode_transform((s32)g_hero.motion.velocity, (s32) g_hero.motion.resolved_velocity, 0.0088f);
            hero_cancel_velocity_into_wall_pal();
        } else {
            hero_apply_mode_transform((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, 0.0216f);
        }
        face_moby_b10 = g_hero.pull_target;
        if (face_moby_b10 != 0) {
            g_hero.motion.move_yaw = fast_arc_tan(face_moby_b10->position[0] - hero_moby->position[0], face_moby_b10->position[1] - hero_moby->position[1]);
            hero_steer_heading(0, PAL_ACCEL(0.02f), PAL_ACCEL(0.15f), PAL_SPEED(PER_SEC(DEG(360))));
        }
        break;
    case HERO_STATE_GRAPPLE_SHOOT:
        hero_try_surface_push_response(3.7f, 0.0f, 0.35f);
        g_hero.target_speed = 0.0f;
        hero_approach_speed(PAL_ACCEL(PER_SEC_SQ(17.7f)), PAL_ACCEL(PER_SEC_SQ(17.7f)));
        vec_clear_128((s32)g_hero.motion.velocity);
        hero_shrink_vector_by_amount(PAL_ACCEL(PER_SEC_SQ(17.7f)));
        if (g_hero.air_frames != 0) {
            hero_apply_mode_transform((s32)g_hero.motion.velocity, (s32) g_hero.motion.resolved_velocity, 0.0088f);
            hero_cancel_velocity_into_wall_pal();
        } else {
            hero_apply_mode_transform((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, 0.0216f);
        }
        face_moby_aa4 = g_hero.grapple_target;
        if (face_moby_aa4 != 0) {
            g_hero.motion.move_yaw = fast_arc_tan(face_moby_aa4->position[0] - hero_moby->position[0], face_moby_aa4->position[1] - hero_moby->position[1]);
            hero_steer_heading(0, PAL_ACCEL(0.02f), PAL_ACCEL(0.15f), PAL_SPEED(PER_SEC(DEG(360))));
        }
        break;
    case HERO_STATE_GRAPPLE_PULL:
        qcopy(v0, g_hero.grapple_target->position);
        target_distance = fast_vec_dist((s32) g_hero.motion.pos, (s32)((VecQuad*)v0));
        g_hero.grapple_distance = target_distance;
        g_hero.target_arrival_frames = 50.0f;
        if (g_hero.grapple_pull_speed > 0.0f) {
            g_hero.target_arrival_frames = (f32) (target_distance / g_hero.motion.full_speed);
        }
        substate_s24 = g_hero.state.step;
        if (substate_s24 == 0) {
            ApproachValue((s32) &g_hero.grapple_pull_speed, PAL_SPEED(PER_SEC(27)), PAL_ACCEL(PER_SEC_SQ(80)));
            target_s24 = g_hero.grapple_target;
            target_yaw = fast_arc_tan(target_s24->position[0] - hero_moby->position[0], target_s24->position[1] - hero_moby->position[1]);
            if (g_hero.platform_moby != 0) {
                if (FastDiffRots(g_hero.motion.rot[2], target_yaw) > (PI / 2)) {
                    target_yaw = FastAddRotations(target_yaw, PI);
                }
            }
            g_hero.motion.move_yaw = target_yaw;
            hero_steer_heading(0, PAL_ACCEL(0.03f), PAL_ACCEL(0.15f), 0.14660768f);
        } else if (substate_s24 == 1) {
            ApproachValue((s32) &g_hero.grapple_pull_speed, 0.0f, PAL_ACCEL(PER_SEC_SQ(42)));
        }
        if ((math_solve_quadratic((s32) &solve_root, (s32) &spEC, -PAL_SPEED(0.007f), g_hero.grapple_pull_speed, 1.9f - g_hero.grapple_distance) > 0) && (solve_root > 0.0f)) {
            g_hero.target_arrival_frames = solve_root;
            g_hero.state.step = 1;
        }
        g_hero.grapple_pull_timer = 3;
        if (g_hero.target_arrival_frames < 17.0f) {
            g_hero.grapple_pull_ending = 1;
        }
        if (g_hero.grapple_pull_ending != 0) {
            StepAngleTowardTarget((s32) &g_hero.motion.rot[1], 0, 0.0f, PAL_SPEED(DEG_PER_SEC(220)));
        } else {
            pitch_to_target = FastAddRotations(-fast_arc_tan(vec_distance_xy((s32) g_hero.motion.pos, (s32)((VecQuad*)v0)), v0[2] - g_hero.motion.pos[2]), DEG(90));
            StepAngleTowardTarget((s32) &g_hero.motion.rot[1], 0, pitch_to_target, PAL_SPEED(DEG_PER_SEC(370)));
        }
        v20[0] = FastCos(FastAddRotations(g_hero.motion.rot[2], -DEG(90))) * -0.57f;
        pull_offset_y = FastSin(FastAddRotations(g_hero.motion.rot[2], -DEG(90))) * -0.57f;
        v20[2] = 0;
        v20[1] = pull_offset_y;
        FastVecAdd((s32) ((VecQuad*)v20), (s32) ((VecQuad*)v20), (s32) g_hero.motion.pos);
        FastVecSub((s32) ((VecQuad*)v10), (s32) g_hero.grapple_target->position, (s32) ((VecQuad*)v20));
        vec_scale_to_length((s32) g_hero.motion.velocity, (s32) ((VecQuad*)v10), g_hero.grapple_pull_speed);
        frames_left = g_hero.target_arrival_frames;
        if (frames_left < 25.0f) {
            g_hero.motion.velocity[2] = (f32) (g_hero.motion.velocity[2] - ((25.0f - frames_left) * PAL_ACCEL(PER_SEC_SQ(29))));
        }
        break;
    case HERO_STATE_GRAPPLE_HANG:
        ApproachValue((s32)&g_hero.tether_radius, g_hero.grapple_target_radius, PAL_SPEED(PER_SEC(10)));
        qcopy(g_hero.motion.velocity, g_hero.motion.displacement);
        FastVecScale((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, 0.9f);
        g_hero.motion.velocity[2] = (f32) (g_hero.motion.velocity[2] - 0.006f);
        qcopy(v0, g_hero.grapple_target->position);
        g_hero.grapple_distance = fast_vec_dist((s32)g_hero.motion.pos, (s32)((VecQuad*)v0));
        FastVecAdd((s32) ((VecQuad*)v10), (s32)g_hero.motion.pos, (s32)g_hero.motion.velocity);
        FastVecSub((s32) ((VecQuad*)v30), (s32) ((VecQuad*)v10), (s32)((VecQuad*)v0));
        vec_scale_to_length((s32) ((VecQuad*)v30), (s32) ((VecQuad*)v30), g_hero.tether_radius);
        FastVecAdd((s32) ((VecQuad*)v20), (s32)((VecQuad*)v0), (s32) ((VecQuad*)v30));
        FastVecSub((s32)g_hero.motion.velocity, (s32) ((VecQuad*)v20), (s32)g_hero.motion.pos);
        break;
    case HERO_STATE_GRAPPLE_SWING:
        if ((g_hero.anim_flags & 2) && (hero_moby->next_seq == 0x34)) {
            set_hero_animation_pal(HERO_ANIM_SWING_ON, 0xA, PAL_TO_USA_SPEED(12.0f));
            g_hero.anim_speed = 0.3f;
        }
        anchor_moby = g_hero.swing_target_moby;
        prev_vertical_speed = g_hero.motion.velocity[2];
        if (anchor_moby != 0) {
            temp_v0_6 = anchor_moby->pvars;
            if ((temp_v0_6 != 0) && ((*(s32*)((s8 *)temp_v0_6 + 0x34)) != 0)) {
                anchor_yaw = anchor_moby->rot[2];
                if (FastDiffRots(anchor_yaw, g_hero.motion.rot[2]) > 90.0f) {
                    anchor_yaw = FastAddRotations(anchor_yaw, PI);
                }
                math_approach_with_velocity((s32) &g_hero.swing_yaw, anchor_yaw, (s32) &g_hero.swing_yaw_vel, PAL_ACCEL(0.02f), PAL_ACCEL(0.3f), 0.0f, 0);
            }
        }
        g_hero.motion.move_yaw = (f32) g_hero.swing_yaw;
        hero_steer_heading(0, PAL_ACCEL(0.02f), PAL_ACCEL(0.3f), PAL_SPEED(DEG_PER_SEC(270)));
        FastVecSub((s32)((VecQuad*)v0), (s32) g_hero.swing_target_moby->position, (s32) g_hero.motion.pos);
        vec_scale_to_length((s32)((VecQuad*)v0), (s32)((VecQuad*)v0), 1.0f);
        if (v0[2] < 0.23f) {
            v0[2] = 0.23f;
        }
        vec_clear_128((s32) ((VecQuad*)yaw_angles));
        yaw_angles[2] = g_hero.motion.rot[2];
        euler_to_matrix((s32) ((VecQuad*)v20), (s32) ((VecQuad*)yaw_angles));
        matrix_from_basis_rows((s32) ((VecQuad*)m60), (s32) ((VecQuad*)v20));
        transform_vector((s32)((VecQuad*)v0), (s32)((VecQuad*)v0), (s32) ((VecQuad*)m60));
        v10[0] = -fast_arc_tan(square_root((v0[0] * v0[0]) + (v0[2] * v0[2])), v0[1]);
        temp_f0_7 = fast_arc_tan(v0[2], v0[0]);
        v10[1] = temp_f0_7;
        math_approach_with_velocity((s32) &g_hero.motion.rot[1], temp_f0_7, (s32) &g_hero.motion.rot_spring_vel[1], PAL_ACCEL(0.04f), PAL_ACCEL(0.2f), PAL_SPEED(DEG_PER_SEC(550)), 0);
        math_approach_with_velocity((s32) g_hero.motion.rot, v10[0], (s32) g_hero.motion.rot_spring_vel, PAL_ACCEL(0.04f), PAL_ACCEL(0.2f), PAL_SPEED(DEG_PER_SEC(550)), 0);
        below_anchor = g_hero.motion.pos[2] < g_hero.swing_target_moby->position[2];
        if (g_hero.swing_hooked != 0) {
            if ((below_anchor != 0) && (g_hero.state_timer >= 0x22) && (g_hero.stick_magnitude > 0.25f)) {
                hero_resolve_stick_direction(1.0f, 0);
                push_strength = g_hero.stick_magnitude * PAL_SPEED(0.0035f);
                if (push_strength > PAL_SPEED(PER_SEC(5))) {
                    push_strength = PAL_SPEED(PER_SEC(5));
                }
                vB0[0] = FastCos(g_hero.motion.move_yaw) * push_strength;
                push_y = FastSin(g_hero.motion.move_yaw) * push_strength;
                temp_a0_10 = g_hero.motion.velocity;
                vB0[2] = 0;
                vB0[1] = push_y;
                FastVecAdd((s32) temp_a0_10, (s32) temp_a0_10, (s32) ((VecQuad*)vB0));
            }
            if (g_hero.swing_hooked != 0) {
                swing_position = &g_hero.motion;
                if ((vec_distance_xy((s32)swing_position, (s32) g_hero.swing_target_moby->position) < (g_hero.swing_rest_length * 1.57f)) || (g_hero.ground_distance > 1.5f)) {
                    temp_s1_2 = g_hero.motion.velocity;
                    hero_apply_mode_transform((s32) temp_s1_2, (s32) g_hero.motion.displacement, 0.016f);
                    if ((g_hero.swing_entry_push != 0) && (cam_get_view_space_height((s32) temp_s1_2) > 0.0f)) {
                        FastVecSub((s32) ((VecQuad*)vB0), (s32)swing_position, (s32) g_hero.swing_target_moby->position);
                        hero_apply_mode_transform((s32) temp_s1_2, (s32) temp_s1_2, 0.0228f);
                    }
                }
                drag_amount = FastVecLength((s32)g_hero.motion.velocity) * 0.0003f;
                FastVecScale((s32) ((VecQuad*)vB0), (s32)g_hero.motion.velocity, -1.0f);
                vec_scale_to_length((s32) ((VecQuad*)vB0), (s32) ((VecQuad*)vB0), drag_amount);
                FastVecAdd((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, (s32) ((VecQuad*)vB0));
            }
        }
        speed_limit_moby = g_hero.swing_target_moby;
        if (speed_limit_moby != 0) {
            temp_s0 = speed_limit_moby->pvars;
            temp_s1_3 = g_hero.motion.velocity;
            if (temp_s0 != 0) {
                speed_now = FastVecLength((s32) temp_s1_3);
                max_speed = (*(f32*)((s8 *)temp_s0 + 0xC));
                clamped_speed = speed_now;
                if (max_speed < speed_now) {
                    ApproachValue((s32) &clamped_speed, max_speed, 0.006f);
                    vec_scale_to_length((s32) temp_s1_3, (s32) temp_s1_3, clamped_speed);
                }
            }
        }
        side_angle = FastAddRotations(g_hero.motion.rot[2], -DEG(90));
        swing_base_position = &g_hero.motion;
        temp_s4_2 = g_hero.motion.velocity;
        side_offset[0] = FastCos(side_angle) * 0.15f;
        side_offset_y = FastSin(side_angle) * 0.15f;
        side_offset[2] = 0;
        side_offset[1] = side_offset_y;
        FastVecAdd((s32) side_offset, (s32) side_offset, (s32)swing_base_position);
        FastVecAdd((s32) ((VecQuad*)vB0), (s32) side_offset, (s32) temp_s4_2);
        FastVecSub((s32) ((VecQuad*)anchor_offset), (s32) ((VecQuad*)vB0), (s32) g_hero.swing_target_moby->position);
        vec_scale_to_length((s32) ((VecQuad*)anchor_offset), (s32) ((VecQuad*)anchor_offset), g_hero.swing_length);
        FastVecAdd((s32) ((VecQuad*)vB0), (s32) g_hero.swing_target_moby->position, (s32) ((VecQuad*)anchor_offset));
        FastVecSub((s32) temp_s4_2, (s32) ((VecQuad*)vB0), (s32) side_offset);
        prev_rope_length = g_hero.swing_length;
        math_spring_float_to_goal((s32) &g_hero.swing_length, (s32) &g_hero.swing_length_vel, g_hero.swing_rest_length, g_hero.swing_rope_spring_k, g_hero.swing_rope_damping, g_hero.swing_rope_max_speed);
        rope_length_change = g_hero.swing_length - prev_rope_length;
        if (g_hero.swing_length < FastVecLength((s32) ((VecQuad*)anchor_offset))) {
            vec_scale_to_length((s32) ((VecQuad*)anchor_offset), (s32) ((VecQuad*)anchor_offset), rope_length_change);
            FastVecAdd((s32)swing_base_position, (s32)swing_base_position, (s32) ((VecQuad*)anchor_offset));
        }
        if ((g_hero.swing_entry_push != 0) && (below_anchor != 0)) {
            min_swing_speed = PAL_SPEED(PER_SEC(14));
            swing_speed_2d = vec_length_xy((s32) temp_s4_2);
            horizontal_speed = swing_speed_2d;
            if (swing_speed_2d < min_swing_speed) {
                math_spring_float_to_goal((s32) &horizontal_speed, (s32) &g_hero.swing_push_speed, min_swing_speed, 0.06768f, PAL_ACCEL(0.3f), 0.0f);
                vB0[0] = FastCos(g_hero.swing_yaw) * g_hero.swing_push_speed;
                swing_push_y = FastSin(g_hero.swing_yaw);
                vB0[2] = 0.0f;
                vB0[1] = swing_push_y * g_hero.swing_push_speed;
                FastVecAdd((s32) temp_s4_2, (s32) temp_s4_2, (s32) ((VecQuad*)vB0));
            }
        }
        if ((g_hero.swing_hooked != 0) && (g_hero.air_frames != 0) && (((prev_vertical_speed < 0.0f) && (g_hero.motion.velocity[2] > 0.0f)) || (g_hero.swing_anim_dir != 0))) {
            g_hero.swing_entry_push = 0;
            swing_period_frames = square_root(g_hero.swing_rest_length / g_hero.swing_gravity) * PI;
            pending_swing = g_hero.swing_anim_dir;
            if (pending_swing != 0) {
                swinging_forward = pending_swing == 1;
            } else {
                (*(VecQuad*)vB0) = *(VecQuad *)g_hero.motion.displacement;
                swinging_forward = hero_get_speed_along_forward((s32) ((VecQuad*)vB0)) > 0.0f;
            }
            if (swinging_forward != 0) {
                if (hero_moby->next_seq != 0x35) {
                    set_hero_animation_pal(HERO_ANIM_SWING_ON, 6, 14.0f);
                    g_hero.swing_anim_dir = 1;
                } else {
                    moby_swing_fwd = g_hero.moby;
                    if (moby_swing_fwd->seq == moby_swing_fwd->next_seq) {
                        AdjustHeroAnimationSpeedForTargetFrame(42.0f, swing_period_frames, 0.5f, -1.0f);
                        g_hero.swing_anim_dir = 0;
                    }
                }
            } else if (hero_moby->next_seq != 0x35) {
                set_hero_animation_pal(HERO_ANIM_SWING_ON, 0x15, 7.0f);
                g_hero.swing_anim_dir = 2;
            } else {
                moby_swing_back = g_hero.moby;
                if (moby_swing_back->seq == moby_swing_back->next_seq) {
                    AdjustHeroAnimationSpeedForTargetFrame(12.0f, swing_period_frames, 0.5f, -1.0f);
                    g_hero.swing_anim_dir = 0;
                }
            }
        }
        break;
    case HERO_STATE_WRENCH_SLAM:
        if ((g_hero.anim_changing != 0) || (g_hero.anim_frame < (f32) g_hero_state_params_l11[g_hero.attack_record].end_frame)) {
            g_hero.items[0].timer = 2;
        }
        g_hero.target_speed = 0.0f;
        force_lunge = 0;
        if ((*(s64 *)&g_hero.ground_type & (0xFFFFULL << 40)) || (g_hero.on_deadly_ground != 0) || (g_hero.ground_distance > 4.0f)) {
            force_lunge = 1;
        }
        air_target = g_hero.melee_target;
        if (air_target != 0) {
            FastVecSub((s32)((VecQuad*)v0), (int)air_target->position, (s32) g_hero.motion.pos);
            air_target_distance = cam_get_view_space_vector_length((s32)((VecQuad*)v0));
            if (((air_target_distance > 2.0f) && (air_target_distance < 5.0f)) || (force_lunge != 0)) {
                g_hero.target_speed = PAL_SPEED(0.075f);
            }
            hero_approach_speed(PAL_ACCEL(PER_SEC_SQ(25)), PAL_ACCEL(PER_SEC_SQ(25)));
            vec_scale_to_length((s32) ((VecQuad*)v10), (s32)((u8 *)&g_hero), g_hero.ground_speed);
            cam_set_view_space_vector_length((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, 0.0f);
            FastVecAdd((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, (s32) ((VecQuad*)v10));
        } else {
            if ((force_lunge != 0) && (g_hero.state_timer < 0x3a)) {
                g_hero.target_speed = PAL_SPEED(0.075f);
            }
            hero_approach_speed(0.006f, 0.006f);
            cam_set_view_space_vector_length((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, g_hero.ground_speed);
        }
    
        if ((g_hero.heading_locked != 0) || (g_hero.melee_target != 0)) {
            g_hero.motion.move_yaw = g_hero.attack_target_yaw;
            qcopy(g_hero.motion.move_dir, g_hero.melee_target_dir);
            hero_steer_heading(0, PAL_ACCEL(0.05f), PAL_ACCEL(0.2f), PAL_SPEED(DEG_PER_SEC(970)));
        } else if (g_hero.anim_frame < 25.0f) {
            hero_select_aim_target_l00(8.0f, DEG(60), DEG(60));
        }
        height_above_ground = g_hero.ground_distance;
        rise_speed = 0.15400001f;
        if (height_above_ground > 2.25f) {
            rise_speed = 0.07700001f;
        } else if (height_above_ground > 1.8f) {
            rise_speed = 0.10780001f;
        }
        if ((g_hero.anim_changing == 0) && (g_hero.anim_frame > 23.5f) && (g_hero.motion.displacement[2] < 0.0f) && (g_hero.air_frames != 0)) {
            qcopy(v0, g_hero.motion.pos);
            hero_apply_mode_transform_reversed((s32)((VecQuad*)v0), (s32)((VecQuad*)v0), -0.5f);
            vec_scale_to_length((s32) v40, (s32)((u8 *)&g_hero), 2.0f);
            make_hit_descriptor((s32) ((VecQuad*)v10), (s32) g_hero.moby, 0x10000, 2.0f, (s32) v40);
            v10[3] = HIT_PUSH_MARK;
            (*(u8*)((u8*)v20+9)) = 1;
            (*(u16*)((u8*)v20+0xA)) = 0x47;
            (*(u8*)((u8*)v20+8)) = 0;
            coll_process_hit(0.4f, (s32)((VecQuad*)v0), 0x10, (s32) g_hero.moby, (s32) ((VecQuad*)v10));
        }
        if (math_is_below_plane_within_depth(25.7f) != 0) {
            actuator_play_pattern(0x19);
            g_hero.item_hold_up_timer = 0x2a;
            if (g_hero_override_flag != 0) {
                g_camera_l11.shake[2].amplitude = 0.1f;
                g_camera_l11.shake[2].frames = 0x19;
                g_hero.charge_hit_timer = 0x1d;
                g_camera_l11.shake[0].frames_max = 0;
            }
        }
        attack_frames = g_hero.state_timer;
        gravity_start_frame = 0xc;
        if (attack_frames < 7) {
            temp_s0_2 = g_hero.motion.velocity;
            vertical_speed_s14 = cam_get_view_space_height((s32) temp_s0_2);
            ApproachValue((s32) &vertical_speed_s14, rise_speed, PAL_SPEED(0.05f));
            cam_set_view_space_height((s32) temp_s0_2, (s32) temp_s0_2, vertical_speed_s14);
        } else if (attack_frames > gravity_start_frame) {
            temp_s1_4 = g_hero.motion.velocity;
            hero_apply_mode_transform((s32) temp_s1_4, (s32) temp_s1_4, 0.052f);
            if (cam_get_view_space_height((s32) temp_s1_4) < 0.0f) {
                g_hero.slam_descending = 1.0f;
            }
            max_fall_speed = -0.74000007f;
            if (g_spherical_world_l11 != 0) {
                max_fall_speed = -PAL_SPEED(PER_SEC(70));
            }
            if (cam_get_view_space_height((s32) temp_s1_4) < max_fall_speed) {
                cam_set_view_space_height((s32) temp_s1_4, (s32) temp_s1_4, max_fall_speed);
            }
        }
        break;
    case HERO_STATE_WRENCH_THROW:
    case HERO_STATE_AIMED_ATTACK:
        g_hero.target_speed = 0.0f;
        if ((g_hero.anim_changing != 0) || (g_hero.anim_frame < (f32) g_hero_state_params_l11[g_hero.attack_record].end_frame)) {
            g_hero.items[0].timer = 2;
        }
        skip_aim = (g_hero.state.prev == HERO_STATE_LOOK) && (g_hero.state.prev_timer >= 0x12);
        if (skip_aim == 0) {
            if ((g_hero.heading_locked != 0) || (g_hero.melee_target != 0)) {
                turn_other_way = 0;
                if (g_hero.gravity_mode != HERO_GRAVITY_WORLD_DOWN) {
                    temp_s0_3 = g_hero.melee_target_dir;
                    turn_needed = hero_get_direction_angle_delta((s32) temp_s0_3, 0);
                    turn_needed_other_way = hero_get_direction_angle_delta((s32) temp_s0_3, 1);
                } else {
                    turn_needed = fast_subtract_rotations(g_hero.attack_target_yaw, g_hero.motion.rot[2]);
                    turn_needed_other_way = math_shortest_angle_delta(1, g_hero.attack_target_yaw, g_hero.motion.rot[2]);
                }
                if (turn_needed_other_way < DEG(250)) {
                    turn_other_way = 1;
                }
                if (turn_needed > 0.0f) {
                    g_hero.anim_speed = (f32) (1.0f / (turn_needed_other_way + 1.0f));
                }
                g_hero.motion.move_yaw = (f32) g_hero.attack_target_yaw;
                qcopy(g_hero.motion.move_dir, g_hero.melee_target_dir);
                if (turn_other_way != 0) {
                    hero_steer_heading(1, PAL_ACCEL(0.057f), PAL_ACCEL(0.2f), PAL_SPEED(DEG_PER_SEC(970)));
                } else {
                    hero_steer_heading(0, PAL_ACCEL(0.057f), PAL_ACCEL(0.2f), PAL_SPEED(DEG_PER_SEC(970)));
                }
            } else {
                    should_aim = 1;
                    if ((g_hero.state.current == HERO_STATE_AIMED_ATTACK) && (g_hero.state_timer >= 0xa)) {
                        should_aim = 0;
                    } else if ((g_hero.anim_changing == 0) && (g_hero.anim_frame > 6.0f)) {
                        should_aim = 0;
                    }
                    if (should_aim != 0) {
                        if (g_hero.state.current == HERO_STATE_WRENCH_THROW) {
                            hero_select_aim_target_l00(14.0f, DEG(30), DEG(45));
                        } else {
                            UpdateHeroAimTarget(64.0f, DEG(10), DEG(20));
                        }
                    }
                }
        }
        if ((g_hero.anim_changing == 0) && (g_hero.moby->next_seq == HERO_ANIM_WRENCH_THROW) && (math_is_below_plane_within_depth(33.0f) != 0)) {
            if (g_hero.state.current == HERO_STATE_WRENCH_THROW) {
                hero_setup_attached_object_transform_pal();
            }
        }
        hero_approach_speed(PAL_ACCEL(PER_SEC_SQ(37)), PAL_ACCEL(PER_SEC_SQ(28)));
        hero_compute_push_direction(99999.0f);
        if (g_hero.air_frames != 0) {
            hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.resolved_velocity_z, PAL_ACCEL(PER_SEC_SQ(25)));
        } else {
            hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.velocity, 0.0216f);
            break;
        }
        break;
    case HERO_STATE_WRENCH_COMBO:
        if ((g_hero.anim_changing != 0) || (g_hero.anim_frame < (f32) g_hero_state_params_l11[g_hero.attack_record].hit_end_frame)) {
            g_hero.items[0].timer = 2;
        }
        combo_target = g_hero.melee_target;
        g_hero.target_speed = 0.0f;
        attack_entry = &g_hero_state_params_l11[g_hero.attack_record];
        if (((s32)combo_target != 0) && (g_hero.state_timer < 3)) {
            attack_position = &g_hero.motion;
            target_gap = vec_distance_xy((int)combo_target->position, (s32)attack_position);
            if (g_spherical_world_l11 != 0) {
                target_gap = fast_vec_dist(g_hero.melee_target->position, (s32)attack_position);
            }
            target_gap = target_gap - 0.5f;
            if (target_gap < 0.0f) {
                target_gap = 0.0f;
            }
            attack_kind = (attack_entry->swing);
            if (attack_kind == 0) {
                attack_reach = 0.75f;
                reach_window = 0.8f;
                max_lunge_scale = 4.0f;
            } else if (attack_kind == 1) {
                attack_reach = 0.6f;
                reach_window = 1.7f;
                max_lunge_scale = 4.0f;
            } else {
                attack_reach = 1.3f;
                reach_window = 1.7f;
                max_lunge_scale = 1.9f;
            }
            reach_error = target_gap - attack_reach;
            if (math_fabs(reach_error) < (reach_window + 3.0f)) {
                lunge_scale = reach_error * PER_SEC_SQ(4000);
                if (max_lunge_scale < lunge_scale) {
                    lunge_scale = max_lunge_scale;
                }
                if (lunge_scale > 1.0f) {
                    g_hero.speed_scale = lunge_scale;
                }
            }
        }
        attack_kind_switch = (attack_entry->swing);
        switch (attack_kind_switch) {
        case 0:
            if (g_hero.anim_frame < 18.0f) {
                g_hero.target_speed = g_hero.speed_scale * PAL_SPEED(PER_SEC(4.4f));
            }
            break;
        case 1:
            attack_frame = g_hero.anim_frame;
            if ((g_hero.anim_changing != 0) || (attack_frame < 9.0f)) {
                if (attack_frame > 8.0f) {
                    g_hero.target_speed = g_hero.speed_scale * 0.060000002f;
                } else if (attack_frame > 7.0f) {
                    g_hero.target_speed = g_hero.speed_scale * PAL_SPEED(0.075f);
                } else {
                    g_hero.target_speed = g_hero.speed_scale * 0.11400001f;
                }
            }
            break;
        case 2:
            if ((g_hero.anim_changing != 0) || (g_hero.anim_frame < 12.0f)) {
                g_hero.target_speed = g_hero.speed_scale * PAL_SPEED(PER_SEC(3.7f));
            }
            break;
        }
        ApproachValue((s32)&g_hero.anim_speed, 1.0f, 0.2f);
        if ((g_hero.heading_locked != 0) || (g_hero.melee_target != 0)) {
        if (g_hero.gravity_mode != HERO_GRAVITY_WORLD_DOWN) {
            turn_needed_s13 = hero_get_direction_angle_delta((s32)g_hero.melee_target_dir, 0);
        } else {
            turn_needed_s13 = fast_subtract_rotations(g_hero.attack_target_yaw, g_hero.motion.rot[2]);
        }
        combo_turn_size = math_fabs(turn_needed_s13);
        if (((attack_entry->swing) == 1) && (turn_needed_s13 > 0.0f)) {
            g_hero.anim_speed = (f32) (1.0f / (combo_turn_size + 1.0f));
        }
        g_hero.motion.move_yaw = (f32) g_hero.attack_target_yaw;
        qcopy(g_hero.motion.move_dir, g_hero.melee_target_dir);
        hero_steer_heading(0, PAL_ACCEL(0.05f), PAL_ACCEL(0.2f), PAL_SPEED(DEG_PER_SEC(970)));
    } else {
        may_aim_combo = 1;
        if (((attack_entry->swing) == 1) && (g_hero.anim_changing == 0) && (g_hero.anim_frame > 7.0f)) {
            may_aim_combo = 0;
        }
        if (may_aim_combo != 0) {
            hero_select_aim_target_l00(5.0f, DEG(45), DEG(45));
        }
    }
        hero_approach_speed(PAL_ACCEL(PER_SEC_SQ(37)), PAL_ACCEL(PER_SEC_SQ(28)));
        if (g_hero.heading_locked != 0) {
            if (g_hero.gravity_mode != HERO_GRAVITY_WORLD_DOWN) {
                hero_set_push_direction((s32) g_hero.melee_target_dir);
            } else {
                hero_compute_push_direction(g_hero.attack_target_yaw);
            }
        } else {
            hero_compute_push_direction(99999.0f);
        }
        if (g_hero.air_frames != 0) {
            hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.resolved_velocity_z, PAL_ACCEL(PER_SEC_SQ(25)));
        } else {
            temp_a0_12 = g_hero.motion.velocity;
            hero_apply_mode_transform((s32) temp_a0_12, (s32) temp_a0_12, 0.0216f);
        }
        hero_try_surface_push_response(3.7f, 0.0f, 0.35f);
            break;
    case HERO_STATE_WALL_BONK:
        ApproachValue((s32)&g_hero.ground_speed, 0.0f, PAL_ACCEL(0.006666667f));
        if (g_spherical_world_l11 != 0) {
            vec_scale_to_length((s32)g_hero.motion.velocity, (s32)g_hero.pushback_dir, g_hero.ground_speed);
            if (g_hero.ground_distance > 0.0f) {
                hero_apply_mode_transform((s32)g_hero.motion.velocity, (s32)g_hero.motion.resolved_velocity_z, PAL_ACCEL(PER_SEC_SQ(25)));
            } else {
                cam_set_view_space_height((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, 0.0f);
            }
            FastVecScale((s32)g_hero.motion.move_dir, (s32)g_hero.pushback_dir, -1.0f);
        } else {
            g_hero.motion.velocity[0] = (f32) (FastCos(g_hero.pushback_yaw) * g_hero.ground_speed);
            g_hero.motion.velocity[1] = (f32) (FastSin(g_hero.pushback_yaw) * g_hero.ground_speed);
            if (g_hero.ground_distance > 0.0f) {
                g_hero.motion.velocity[2] = (f32) (g_hero.motion.resolved_velocity[2] - PAL_ACCEL(PER_SEC_SQ(25)));
            } else {
                g_hero.motion.velocity[2] = 0.0f;
            }
            g_hero.motion.move_yaw = FastAddRotations(g_hero.pushback_yaw, PI);
        }
        hero_steer_heading(0, PAL_ACCEL(0.05f), PAL_ACCEL(0.2f), PAL_SPEED(DEG_PER_SEC(970)));
        break;
    case HERO_STATE_WALLOPER_ATTACK:
        if ((g_hero.heading_locked != 0) || (g_hero.melee_target != 0)) {
            g_hero.motion.move_yaw = g_hero.attack_target_yaw;
            hero_steer_heading(0, PAL_ACCEL(0.05f), PAL_ACCEL(0.2f), PAL_SPEED(DEG_PER_SEC(970)));
        } else if (g_hero.state_timer < 3) {
            hero_select_aim_target_l00(11.0f, 0.8726647f, -1.0f);
        }
        lim = 0x8;
        trail_switch_frame = 0xF;
        combo_frames = g_hero.state_timer;
        g_hero.target_speed = 0.0f;
        if (combo_frames > lim) {
            if (combo_frames < 0xf) {
                g_hero.target_speed = PAL_SPEED(0.3f);
            }
        }
        if ((g_hero.state_timer == 7) && (g_hero.motion.platform_speed < PAL_SPEED(PER_SEC(20)))) {
            history_record = &g_hero.trail;
            moby_trail_start((s32) g_hero.moby, (s32)history_record);
            moby_trail_add_copy((s32)history_record, 0x30, 2, 0.0f);
            moby_trail_add_copy((s32)history_record, 0x17, 4, 0.0f);
            moby_trail_add_copy((s32)history_record, 0xC, 6, 0.0f);
        }
        trail_mode = (g_hero.state_timer > trail_switch_frame) ? 5 : 0;
        moby_trail_update((s32) (&g_hero.trail), trail_mode);
        if (g_hero.state_timer > lim) {
            hero_approach_speed(PAL_ACCEL(PER_SEC_SQ(190)), PAL_ACCEL(0.025f));
        }
        if (g_hero.heading_locked != 0) {
            hero_compute_push_direction(g_hero.attack_target_yaw);
        } else {
            hero_compute_push_direction(99999.0f);
        }
        if (g_hero.state.current == HERO_STATE_WALLOPER_ATTACK) {
            strike_frames = g_hero.state_timer;
            if ((strike_frames > lim) && (strike_frames < 0x12)) {
                weapon_moby = g_hero.items[0].moby;
                if (weapon_moby != 0) {
                    position_s1f = &g_hero.motion;
                    v30[0] = 2.0f * FastCos(g_hero.motion.rot[2]);
                    v30[1] = 2.0f * FastSin(g_hero.motion.rot[2]);
                    v30[2] = 1.3f;
                    make_hit_descriptor((s32)((VecQuad*)v0), (s32) g_hero.moby, 0x30000, 3.0f, (s32) ((VecQuad*)v30));
                    (*(u8*)((u8*)v10+9)) = 3;
                    v0[3] = HIT_PUSH_MARK;
                    (*(u8*)((u8*)v10+8)) = 0;
                    hit_yaw = g_hero.motion.rot[2];
                    (*(u16*)((u8*)v10+0xA)) = ((u16)weapon_moby->oclass);
                    v40[0] = FastCos(hit_yaw) * 0.8f;
                    hit_y_ahead = FastSin(hit_yaw) * 0.8f;
                    v40[2] = 0.55f;
                    v40[1] = hit_y_ahead;
                    FastVecAdd((s32) v40, (s32) v40, (s32)position_s1f);
                    part_emit_effects_at_nearby_mobys_pal((s32) weapon_moby, coll_process_hit(0.8f, (s32) v40, 0, (s32) weapon_moby, (s32)((VecQuad*)v0)));
                    hit_yaw = FastAddRotations(g_hero.motion.rot[2], -0.8726647f);
                    v40[0] = FastCos(hit_yaw) * 0.8f;
                    hit_y_right = FastSin(hit_yaw) * 0.8f;
                    v40[2] = 0.55f;
                    v40[1] = hit_y_right;
                    FastVecAdd((s32) v40, (s32) v40, (s32)position_s1f);
                    part_emit_effects_at_nearby_mobys_pal((s32) weapon_moby, coll_process_hit(0.8f, (s32) v40, 0, (s32) g_hero.moby, (s32)((VecQuad*)v0)));
                    hit_yaw = FastAddRotations(g_hero.motion.rot[2], 0.8726647f);
                    v40[0] = FastCos(hit_yaw) * 0.8f;
                    hit_y_left = FastSin(hit_yaw) * 0.8f;
                    v40[2] = 0.55f;
                    v40[1] = hit_y_left;
                    FastVecAdd((s32) v40, (s32) v40, (s32)position_s1f);
                    part_emit_effects_at_nearby_mobys_pal((s32) weapon_moby, coll_process_hit(0.8f, (s32) v40, 0, (s32) weapon_moby, (s32)((VecQuad*)v0)));
                }
            }
        }
        if (g_hero.state_timer >= 0x9) {
            hero_try_surface_push_response(3.7f, 0.0f, 0.35f);
        }
        DeflectHeroOffSteepSurface_pal(1);
        if (g_hero.air_frames != 0) {
            hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.resolved_velocity, 0.0088f);
            hero_cancel_velocity_into_wall_pal();
            break;
        }
        hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.velocity, 0.0216f);
        break;
    case HERO_STATE_GLOVE_THROW:
        g_hero.target_speed = 0.0f;
        if (g_hero.heading_locked != 0) {
            g_hero.motion.move_yaw = (f32) g_hero.attack_target_yaw;
            qcopy(g_hero.motion.move_dir, g_hero.melee_target_dir);
            hero_steer_heading(0, PAL_ACCEL(0.04f), PAL_ACCEL(0.2f), PAL_SPEED(DEG_PER_SEC(970)));
        } else {
            hero_select_aim_target_l00(11.0f, 0.8726647f, -1.0f);
        }
        hero_approach_speed(0.012f, 0.014f);
        hero_compute_push_direction(99999.0f);
        if (g_hero.air_frames != 0) {
            hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.displacement, 0.0216f);
            hero_cancel_velocity_into_wall_pal();
            break;
        }
        hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.velocity, 0.0216f);
        break;
    case HERO_STATE_RUN:
    case HERO_STATE_WADE:
        if (g_hero.locked_on == 0) {
            if (g_hero.motion.flat_speed < 0.034f) {
                g_hero.run_turning = 1;
                if ((math_fabs(g_hero.motion.yaw_error) > DEG(120)) && (g_hero.stick_magnitude == 1.0f)) {
                    g_hero.run_quick_turn = 1;
                }
            }
            stick_angle = ReadPadFloatHistory(1);
            if ((FastDiffRots(stick_angle, ReadPadFloatHistory(7)) > DEG(110)) && (math_fabs(g_hero.motion.yaw_error) > DEG(70)) && (g_hero.stick_magnitude == 1.0f)) {
                g_hero.run_quick_turn = 1;
                g_hero.run_turning = 1;
            }
            if (math_fabs(g_hero.motion.yaw_error) < DEG(5)) {
                g_hero.run_turning = 0;
            }
        }
        if ((g_hero.run_quick_turn != 0) && (math_fabs(g_hero.motion.yaw_error) < DEG(4))) {
            g_hero.run_quick_turn = 0;
        }
        if (g_hero.stick_magnitude < 0.2f) {
            if (g_hero.run_dir_held != 0) {
                g_hero.run_quick_turn = 1;
            }
            g_hero.target_speed = 0.0f;
            qcopy(g_hero.motion.move_dir, g_hero.run_start_dir);
            g_hero.motion.move_yaw = (f32) g_hero.run_yaw;
        } else {
            hero_refresh_speed_from_timer_pal();
            if ((hero_slot_item_id(0) == ITEM_WRENCH) && ((g_hero.raw_stick_magnitude == 1.0f) || (g_hero.run_dir_held != 0)) && (g_hero.item_anim_held == 0)) {
                qcopy(g_hero.run_start_dir, g_hero.motion.move_dir);
                g_hero.run_dir_held = 1;
                g_hero.run_yaw = g_hero.motion.move_yaw;
            } else {
                qcopy(g_hero.run_start_dir, g_hero.rot_matrix);
                g_hero.run_yaw = g_hero.motion.rot[2];
            }
        }
        if (g_hero.impulse_speed > 0.0f) {
            pending_impulse = g_hero.move_impulse;
            hero_build_move_impulse(0.7f, 0.0f);
            (*(VecQuad*)v0) = *(VecQuad *)g_hero.move_impulse;
            temp_f1_9 = g_hero.target_speed + hero_get_speed_along_forward((s32)((VecQuad*)v0));
            g_hero.target_speed = temp_f1_9;
            if (temp_f1_9 < 0.014f) {
                g_hero.target_speed = PAL_SPEED(PER_SEC_SQ(42));
            }
            vec_clear_128((s32) pending_impulse);
        }
        accel_factor = 1.0f;
        if (g_hero.locked_on != 0) {
            hero_update_turn_from_anim_pal();
        } else {
            g_hero.lock_yaw = (f32) g_hero.motion.rot[2];
            qcopy(g_hero.lock_dir, g_hero.rot_matrix);
            if ((g_hero.state.step == 1) && (g_hero.run_quick_turn == 0) && (g_hero.item_anim_held == 0)) {
                hero_steer_heading(0, PAL_ACCEL(0.02f), PAL_ACCEL(0.17f), 0.19896756f);
            } else {
                turn_error = math_fabs(g_hero.motion.yaw_error);
                if (((g_hero.stick_magnitude < 0.9f) || ((g_hero.item_anim_held != 0) && (g_hero.run_quick_turn == 0))) && (turn_error > DEG(45))) {
                    accel_factor = 0.0f;
                }
                hero_set_turn_rates_pal();
            }
        }
        hero_apply_mode_pose_offsets_pal();
        UpdateHeroLeanAndSwayParameters();
        if (g_hero.run_quick_turn != 0) {
            skid_speed_cap = 0.119f - (math_fabs(g_hero.motion.yaw_error) * PAL_SPEED(0.029178405f));
            if (skid_speed_cap < 0.0f) {
                skid_speed_cap = 0.0f;
            }
            if (skid_speed_cap < g_hero.target_speed) {
                g_hero.target_speed = skid_speed_cap;
            }
        }
        speed_accel = accel_factor * PAL_ACCEL(0.005f);
        run_decel = 0.008f;
        if (g_hero.run_quick_turn != 0) {
            skid_scale = DEG(150) - g_hero.motion.yaw_error;
            if (skid_scale > 1.0f) {
                skid_scale = 1.0f;
            }
            if (skid_scale < 0.2f) {
                skid_scale = 0.2f;
            }
            run_decel = 0.0068000006f;
            g_hero.target_speed = (f32) (g_hero.target_speed * skid_scale);
        }
        sharp_turn_error = math_fabs(g_hero.motion.yaw_error);
        if ((g_hero.stick_magnitude < 0.75f) && (sharp_turn_error > DEG(35))) {
            turn_slowdown = 1.0f - (sharp_turn_error * 0.4f);
            if (turn_slowdown < 0.0f) {
                turn_slowdown = 0.0f;
            }
            g_hero.target_speed = (f32) (g_hero.target_speed * turn_slowdown);
        }
        hero_approach_speed(speed_accel, run_decel);
        if ((g_hero.run_turning != 0) || (g_hero.locked_on != 0)) {
            if (g_hero.gravity_mode == HERO_GRAVITY_WORLD_DOWN) {
                if (g_hero.locked_on != 0) {
                    hero_compute_push_direction(g_hero.lock_yaw);
                } else {
                    hero_compute_push_direction(g_hero.motion.move_yaw);
                }
            } else if (g_hero.locked_on != 0) {
                hero_set_push_direction((s32) g_hero.lock_dir);
            } else {
                hero_set_push_direction((s32) g_hero.motion.move_dir);
            }
        } else {
            hero_compute_push_direction(99999.0f);
        }
        DeflectHeroOffSteepSurface_pal(1);
        if (g_hero.carried_timer != 0) {
            hero_try_surface_push_response(5.0f, 0.2f, 0.35f);
        }
        if (g_hero.air_frames != 0) {
            hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.resolved_velocity_z, PAL_ACCEL(PER_SEC_SQ(25)));
            hero_cancel_velocity_into_wall_pal();
            break;
        }
        hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.velocity, 0.0216f);
        break;
    case HERO_STATE_CHARGE_BOOTS:
        snd_update_slot_object(4, (s32) g_hero.moby, 0xD);
        hero_resolve_stick_direction(1.0f, 0);
        g_hero.target_speed = PAL_SPEED(PER_SEC(11.5f));
        pad_clamp_stick_to_unit_range((s32)((VecQuad*)v0), (s32) g_hero.swim_stick, PAL_ACCEL(0.17f));
        turn_rate = (g_hero.stick_magnitude * 0.024434613f) * v0[0];
        if (g_spherical_world_l11 == 0) {
            if (g_hero.state_timer < 0x32) {
                turn_rate *= 0.1f;
                g_hero.target_speed = PAL_SPEED(0.5f);
            }
        }
        if (g_hero.stick_magnitude > 0.2f) {
            hero_rotate_matrix(0.0f, 0.0f, turn_rate);
        }
        hero_approach_speed(PAL_ACCEL(PER_SEC_SQ(100)), 0.006f);
        hero_compute_push_direction(99999.0f);
        if (g_spherical_world_l11 != 0) {
            qcopy(v10, g_hero.ground_point);
            hero_apply_mode_transform_reversed((s32) ((VecQuad*)v10), (s32) ((VecQuad*)v10), 0.17f);
            vec_spring_to_target((s32) g_hero.motion.pos, (s32) ((VecQuad*)v10), (s32) g_hero.swim_pos_vel, PAL_ACCEL(0.04f), PAL_ACCEL(0.3f), PAL_SPEED(0.125f));
        } else {
            math_spring_float_to_goal((s32) &g_hero.motion.pos[2], (s32) g_hero.swim_pos_vel, g_hero.ground_z + 0.17f, PAL_ACCEL(0.04f), PAL_ACCEL(0.3f), PAL_SPEED(0.125f));
        }
        FastVecScale((s32) ((VecQuad*)v10), (s32)g_hero.motion.displacement, 3.0f);
        FastVecAdd((s32) ((VecQuad*)v10), (s32) ((VecQuad*)v10), (s32)g_hero.motion.body_center);
        hit_count = coll_process_hit(0.57f, (s32) ((VecQuad*)v10), 0, (s32) g_hero.moby, 0);
        if (hit_count != 0) {
            FastVecScale((s32) ((VecQuad*)v20), (s32)g_hero.motion.displacement, 7.0f);
            for (hit_index = 0; hit_index < hit_count; hit_index++) {
                if (moby_is_in_special_class_range(((s32 *)g_nearby_mobys_l11)[hit_index]) != 0) {
                    moby_queue_hit(((s32 *)g_nearby_mobys_l11)[hit_index], (s32) g_hero.moby, 0x10000, (s32) g_hero.motion.pos, (s32) ((VecQuad*)v20), 1.0f);
                }
            }
        }
        cam_set_limits_first(PAL_ACCEL(0.017f), PAL_ACCEL(0.3f));
        cam_set_limits_third(PAL_ACCEL(0.025f), PAL_ACCEL(0.3f));
        cam_set_limits_fourth(PAL_ACCEL(0.03f), PAL_ACCEL(0.27f));
        lean_amount = turn_rate * 27.0f;
        if (lean_amount > 1.7f) {
            lean_amount = 1.7f;
        } else if (lean_amount < -1.7f) {
            lean_amount = -1.7f;
        }
        half_lean = lean_amount * 0.5f;
        g_hero_joint_eases_l11[HERO_JOINT_BASE].rot_target.f[0] = (f32) -lean_amount;
        g_hero_joint_eases_l11[HERO_JOINT_HEAD].rot_target.f[2] = half_lean;
        g_hero_joint_eases_l11[HERO_JOINT_HEAD_BASE].rot_target.f[2] = half_lean;
        break;
    case HERO_STATE_ZIPLINE:
        hero_get_overhead_hand_pos((s32)v0);
        if (g_hero.moby->next_seq == HERO_ANIM_ZIPLINE) {
            snd_update_slot_object(0, (s32)g_hero.moby, 0);
            if (g_level_frame_count_l11 & 1) {
                qcopy(&v10, &v0);
                FastVecScale((s32)v20, (s32)g_hero.motion.displacement, 0.4f);
                spray_angle = math_random_signed_float_range(0.0f, DEG(30));
                spray_angle = FastAddRotations(g_hero.grab_rail_yaw, spray_angle);
                spray_speed = math_random_float_range(0.0f, PAL_SPEED(PER_SEC(4)));
                v20[0] += FastCos(spray_angle) * spray_speed;
                v20[1] += FastSin(spray_angle) * spray_speed;
                v20[2] = math_random_float_range(0.060000002f, PAL_SPEED(PER_SEC(5)));
                v20[3] = -0.014f;
                part_spawn_white_flash_pal((s32)v10, (s32)v20, 0, -1.0f);
            }
        }
        find_nearest_path_point((s32)g_hero.zipline_spline, (s32)v0, (s32)g_hero.grab_rail_point, (s32)&g_hero.zipline_segment, (s32)&g_hero.zipline_seg_frac, g_hero.zipline_loops, 999.0f, 8.0f, 2.5f);
        frames_past_path_end = g_hero.zipline_end_frames;
        if (frames_past_path_end != 0) {
            qcopy(g_hero.motion.velocity, g_hero.motion.resolved_velocity);
            g_hero.motion.velocity[2] -= 0.0088f;
            g_hero.zipline_end_frames = frames_past_path_end + 1;
        } else {
            /* retail evaluates the float (fifth) argument first */
            ((s32 (*)(s32, s32, s32, s32, f32, s32))Spline_AdvanceByDistance)((s32)g_hero.zipline_spline, (s32)v10, (s32)&g_hero.zipline_segment, (s32)&g_hero.zipline_seg_frac, g_hero.zipline_speed, g_hero.zipline_loops);
            next_path_node = path_advance_index((s32)g_hero.zipline_spline, g_hero.zipline_segment, 1, g_hero.zipline_loops);
            FastVecSub((s32)v20, (s32)((u8 *)g_hero.zipline_spline + (next_path_node * 16 + 0x10)), (s32)v10);
            if (FastVecLength((s32)v20) < 0.001f) {
                if (g_hero.zipline_segment == next_path_node) {
                    g_hero.zipline_end_frames = 1;
                    break;
                }
            } else {
                g_hero.grab_rail_yaw = fast_arc_tan(v20[0], v20[1]);
                g_hero.zipline_pitch = fast_arc_tan(vec_length_xy((s32)v20), v20[2]);
            }
            g_hero.motion.move_yaw = g_hero.grab_rail_yaw;
            hero_steer_heading(0, PAL_ACCEL(0.018f), PAL_ACCEL(0.2f), PAL_SPEED(DEG_PER_SEC(370)));
            ApproachValue((s32)&g_hero.zipline_speed, PAL_SPEED(PER_SEC(14)), PAL_ACCEL(0.0025f));
            FastVecSub((s32)g_hero.motion.velocity, (s32)v10, (s32)g_hero.grab_rail_point);
            FastVecSub((s32)v20, (s32)g_hero.grab_rail_point, (s32)v0);
            negated_offset_length = -FastVecLength((s32)v20);
            math_spring_float_to_goal((s32)&negated_offset_length, (s32)&g_hero.zipline_pull_speed, 0.0f, PAL_ACCEL(0.05f), PAL_ACCEL(0.3f), PAL_SPEED(PER_SEC(10)));
            offset_length = FastVecLength((s32)v20);
            if (offset_length < g_hero.zipline_pull_speed) {
                g_hero.zipline_pull_speed = offset_length;
            }
            if (g_hero.zipline_pull_speed < offset_length) {
                vec_scale_to_length((s32)v20, (s32)v20, g_hero.zipline_pull_speed);
            }
            FastVecAdd((s32)g_hero.motion.pos, (s32)g_hero.motion.pos, (s32)v20);
        }
        break;
    case HERO_STATE_LEDGE_HANG_ENTRY:
    case HERO_STATE_LEDGE_HANG:
        FastVecSub((s32)g_hero.motion.move_dir, (s32)g_hero.ledge_hang_pos, (s32)g_hero.ledge_pull_pos);
        g_hero.motion.move_yaw = fast_arc_tan(g_hero.motion.move_dir[0], g_hero.motion.move_dir[1]);
        hero_steer_heading(0, PAL_ACCEL(0.04f), PAL_ACCEL(0.2f), PAL_SPEED(PER_SEC(DEG(360))));
        if (g_hero.gravity_mode != HERO_GRAVITY_TOWARD_REFERENCE_POINT) {
            StepAngleTowardTarget((s32)&g_hero.motion.rot[1], 0, 0.0f, PAL_SPEED(DEG_PER_SEC(270)));
        }
        FastVecSub((s32)g_hero.motion.velocity, (s32)g_hero.ledge_pull_pos, (s32)g_hero.motion.pos);
        vec_clamp_length((s32)g_hero.motion.velocity, PAL_SPEED(PER_SEC(4)));
        ApproachValue((s32)&g_hero.ledge_smoothed_z, g_hero.motion.pos[2], 0.060000002f);
        break;
    case HERO_STATE_CLANK_LEDGE_HANG_ENTRY:
    case HERO_STATE_CLANK_LEDGE_HANG:
        FastVecSub((s32)g_hero.motion.move_dir, (s32)g_hero.ledge_hang_pos, (s32)g_hero.ledge_pull_pos);
        g_hero.motion.move_yaw = fast_arc_tan(g_hero.motion.move_dir[0], g_hero.motion.move_dir[1]);
        hero_steer_heading(0, PAL_ACCEL(0.02f), PAL_ACCEL(0.2f), PAL_SPEED(DEG_PER_SEC(270)));
        FastVecSub((s32)g_hero.motion.velocity, (s32)g_hero.ledge_pull_pos, (s32)g_hero.motion.pos);
        vec_clamp_length((s32)g_hero.motion.velocity, 0.034f);
        ApproachValue((s32)&g_hero.ledge_smoothed_z, g_hero.motion.pos[2], 0.060000002f);
        break;
    case HERO_STATE_LEDGE_SHIMMY_POSITIVE_YAW:
    case HERO_STATE_LEDGE_SHIMMY_NEGATIVE_YAW:
        FastVecSub((s32)g_hero.motion.move_dir, (s32)g_hero.ledge_hang_pos, (s32)g_hero.ledge_pull_pos);
        g_hero.motion.move_yaw = fast_arc_tan(g_hero.motion.move_dir[0], g_hero.motion.move_dir[1]);
        hero_steer_heading(0, PAL_ACCEL(0.02f), PAL_ACCEL(0.2f), PAL_SPEED(DEG_PER_SEC(270)));
        FastVecSub((s32) ((VecQuad*)m60), (s32)g_hero.ledge_hang_pos, (s32)g_hero.ledge_pull_pos);
        vec_clear_128((s32)g_hero.motion.velocity);
        if (g_hero.state.current == HERO_STATE_LEDGE_SHIMMY_POSITIVE_YAW) {
            FastVecCross((s32) v40, (s32)g_hero.gravity_dir, (s32) ((VecQuad*)m60));
        } else {
            FastVecCross((s32) v40, (s32) ((VecQuad*)m60), (s32)g_hero.gravity_dir);
        }
        vec_scale_to_length((s32) v40, (s32) v40, 0.2f);
        FastVecAdd((s32) v50, (s32)g_hero.motion.pos, (s32) v40);
        if ((hero_find_ledge_grab_pal((s32)g_hero.motion.pos, (s32)g_hero.motion.rot, 0) != 0) && (hero_find_ledge_grab_pal((s32) v50, (s32)g_hero.motion.rot, (s32)((VecQuad*)v0)) != 0)) {
            FastVecSub((s32)g_hero.motion.velocity, (s32)((VecQuad*)v0), (s32)g_hero.motion.pos);
            table_offset = FloatToInt(g_hero.anim_frame) * 4;
            speed_table = g_hero_state_table_l11;
            vec_scale_to_length((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, *(f32*)(table_offset + speed_table) * 0.5f);
        }
        break;
    case HERO_STATE_SLIP:
        g_hero.motion.move_yaw = g_hero.downhill_yaw;
        g_hero.target_speed = PAL_SPEED(PER_SEC(5.5f));
        hero_approach_velocity_pal(PAL_ACCEL(PER_SEC_SQ(25)));
        hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.resolved_velocity_z, PAL_ACCEL(0.005f));
        break;
    case HERO_STATE_FALL:
    case HERO_STATE_GRAPPLE_SWING_FALL:
        if (g_hero.state.current == HERO_STATE_GRAPPLE_SWING_FALL) {
            pose_pitch_target = 0.0f;
            if (g_hero.ground_distance > 4.0f) {
                pose_pitch_target = 0.43633235f;
            }
            qcopy(v0, g_hero.motion.rot);
            math_approach_with_velocity((s32) &v0[1], pose_pitch_target, (s32) &g_hero.motion.rot_spring_vel[1], PAL_ACCEL(0.02f), PAL_ACCEL(0.3f), PAL_SPEED(DEG_PER_SEC(150)), 0);
            math_approach_with_velocity((s32)((VecQuad*)v0), 0.0f, (s32) g_hero.motion.rot_spring_vel, PAL_ACCEL(0.02f), PAL_ACCEL(0.3f), PAL_SPEED(DEG_PER_SEC(150)), 0);
            hero_start_pose_offset(g_hero.motion.rot_spring_vel[0], g_hero.motion.rot_spring_vel[1], 0.0f);
            if (g_hero.ground_distance > 1.0f) {
                g_hero.state.step = 1;
            }
        }
        hero_refresh_speed_from_timer_pal();
        if (g_hero.move_lock_timer == 0) {
            hero_update_hop_velocity_pal();
        }
        var_s1_5 = g_hero.motion.velocity;
        hero_apply_mode_pose_offsets_pal();
        hero_build_move_impulse(0.7f, 0.0f);
        hero_apply_mode_transform((s32) var_s1_5, (s32) var_s1_5, g_hero.fall_state_gravity);
        if (cam_get_view_space_height((s32) var_s1_5) < -PAL_SPEED(PER_SEC(50))) {
            cam_set_view_space_height((s32) var_s1_5, (s32) var_s1_5, -PAL_SPEED(PER_SEC(50)));
        }
        break;
    case HERO_STATE_FATAL_FALL:
        g_hero.item_use_locked = 1;
        var_s1_5_u2 = g_hero.motion.velocity;
        ApproachValue((s32) &g_hero.fatal_fall_roll_rate, g_hero.pivot_rot_x_target, PAL_ACCEL(DEG_PER_SEC_SQ(500)));
        ApproachValue((s32) &g_hero.fixed_pivot_rot_y, g_hero.fatal_fall_tumble_target_y, PAL_ACCEL(DEG_PER_SEC_SQ(500)));
        hero_start_pose_offset(g_hero.fatal_fall_roll_rate, g_hero.fixed_pivot_rot_y, 0.0f);
        clamp_vec_length_xy((s32) var_s1_5_u2, (s32) var_s1_5_u2, vec_length_xy((s32) var_s1_5_u2) * 0.88f);
        hero_apply_mode_transform((s32) var_s1_5_u2, (s32) var_s1_5_u2, g_hero.fall_state_gravity);
        if (cam_get_view_space_height((s32) var_s1_5_u2) < -PAL_SPEED(PER_SEC(50))) {
            cam_set_view_space_height((s32) var_s1_5_u2, (s32) var_s1_5_u2, -PAL_SPEED(PER_SEC(50)));
        }
        break;
    case HERO_STATE_LEVITATOR:
        snd_update_slot_object(4, (s32) g_hero.moby, 0xD);
        gauge_angle = (f32) math_lerp_int(0x2D0, 0xB4, g_hero.levitator_power * 0.02f) * PAL_SPEED(DEG_PER_SEC(1));
        gauge_popup_show(2, math_update_angle_and_blend((s32) (&g_hero.levitator_gauge_angle), 0x60FFFFFF, 0x40FFC0A0, gauge_angle), 0, 1.0f - (g_hero.levitator_power * 0.02f));
        thrust_held = g_pad_state.held & PAD_CROSS;
        if (g_hero.levitator_power == 0.0f) {
            thrust_held = 0;
        }
        if (thrust_held != 0) {
            ApproachValue((s32) &g_hero.levitator_power, 0.0f, PAL_SPEED(0.1f));
            temp_a0_15 = g_hero.motion.velocity;
            cam_offset_point_in_view_space((s32) temp_a0_15, (s32) temp_a0_15, PAL_SPEED(0.03f));
        } else {
            ApproachValue((s32) &g_hero.levitator_power, 0.0f, PAL_SPEED(0.02f));
        }
        if (g_pad_state.pressed & PAD_CROSS) {
            ApproachValue((s32)&g_hero.levitator_power, 0.0f, PAL_SPEED(0.5f));
        }
        hero_apply_mode_transform((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, 0.0108f);
        if (cam_get_view_space_height((s32)g_hero.motion.velocity) > 0.120000005f) {
            cam_set_view_space_height((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, 0.120000005f);
        }
        if (cam_get_view_space_height((s32)g_hero.motion.velocity) < -0.24000001f) {
            cam_set_view_space_height((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, -0.24000001f);
        }
        hover_vertical_speed = cam_get_view_space_height((s32)g_hero.motion.velocity);
        if ((g_hero.levitator_power > 25.0f) && (g_hero.levitator_low_frames < 0x4b) && (hover_vertical_speed < 0.0f) && (hover_height = g_hero.ground_distance, (hover_height < 1.2f))) {
            hover_damping = (hover_height - 0.25f) * 1.0526315f;
            g_hero.levitator_low_frames = (s16) ((u16) g_hero.levitator_low_frames + 1);
            if (hover_damping < 0.0f) {
                hover_damping = 0.0f;
            }
            cam_set_view_space_height((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, hover_vertical_speed * hover_damping);
            if (g_hero.ground_distance < 0.25f) {
                math_spring_float_to_goal((s32)&g_hero.motion.pos[2], (s32)&g_hero.levitator_power_vel, g_hero.ground_z + 0.25f, PAL_ACCEL(0.027f), PAL_ACCEL(0.3f), PAL_SPEED(PER_SEC(5)));
            }
        } else if (hover_vertical_speed > 0.0f) {
            g_hero.levitator_low_frames = 0;
        }
        (g_camera_l11.water_offset) = cam_get_view_space_height((s32)g_hero.motion.velocity);
        hero_apply_mode_pose_offsets_pal();
        hero_resolve_stick_direction(g_hero.stick_magnitude * 0.24000001f, 0);
        if (g_hero.stick_magnitude < 0.2f) {
            g_hero.motion.move_yaw = (f32) g_hero.motion.rot[2];
        }
        hero_steer_heading(0, PAL_ACCEL(0.027f), PAL_ACCEL(0.3f), g_hero.stick_magnitude * PAL_SPEED(DEG(5)));
        hover_accel = 0.002f;
        if (g_hero.stick_magnitude < 0.2f) {
            hover_accel = PAL_ACCEL(PER_SEC_SQ(2));
        }
        hero_approach_velocity_pal(hover_accel);
        break;
    case HERO_STATE_PACK_GLIDE:
        if (hero_slot_item_id(3) == ITEM_HELI_PACK) {
            voice_slot_weapon = g_hero.sound_slots[4];
            if (voice_slot_weapon != -1) {
                voice_record_weapon = VOICE_ROW(voice_slot_weapon);
                if ((((s32)voice_record_weapon->voice.moby) == g_hero.moby) && (voice_record_weapon->voice.state != VOICE_FREE)) {
                    snd_stop_voice(voice_slot_weapon);
                }
            }
            g_hero.sound_slots[4] = -1;
            snd_update_slot_object(3, (s32) g_hero.moby, 2);
        } else {
            voice_slot_default = g_hero.sound_slots[3];
            if (voice_slot_default != -1) {
                voice_record_default = VOICE_ROW(voice_slot_default);
                if ((((s32)voice_record_default->voice.moby) == g_hero.moby) && (voice_record_default->voice.state != VOICE_FREE)) {
                    snd_stop_voice(voice_slot_default);
                }
            }
            g_hero.sound_slots[3] = -1;
            snd_update_slot_object(4, (s32) g_hero.moby, 0xD);
        }
        glide_speed = PAL_SPEED(0.05f);
        if (g_hero.items[3].item_id == ITEM_THRUSTER_PACK) {
            glide_speed = PAL_SPEED(PER_SEC(5));
        }
        sink_ratio = 0.72f;
        sink_ratio_override = g_hero.glide_boost;
        if (g_hero.hover_active != 0) {
            glide_speed = 0.15400001f;
            sink_ratio = 0.98640007f;
        }
        if (sink_ratio_override != 0.0f) {
            sink_ratio = sink_ratio_override;
        }
        temp_s0_7 = g_hero.motion.velocity;
        glide_vertical_speed = cam_get_view_space_height((s32) temp_s0_7);
        hero_resolve_stick_direction(glide_speed, 0);
        hero_steer_heading(0, PAL_ACCEL(0.025f), PAL_ACCEL(0.3f), PAL_SPEED(PER_SEC(DEG(720))));
        hero_approach_speed(0.006f, PAL_ACCEL(PER_SEC_SQ(7)));
        hero_compute_push_direction(99999.0f);
        hero_apply_mode_pose_offsets_pal();
        cam_project_vector_onto_view_plane((s32) temp_s0_7, (s32) temp_s0_7);
        math_spring_float_to_goal((s32) &glide_vertical_speed, (s32) (&g_hero.glide_sink_vel), -glide_speed * sink_ratio, PAL_SPEED(0.03f), PAL_ACCEL(0.3f), PAL_SPEED(PER_SEC(17)));
        hero_apply_mode_transform((s32) temp_s0_7, (s32) temp_s0_7, -glide_vertical_speed);
        hero_height = g_hero.motion.pos[2];
        if (hero_height < g_hero.smoothed_ground_z) {
            ApproachValue((s32) &g_hero.smoothed_ground_z, hero_height, PAL_SPEED(PER_SEC(4)));
        }
        ProbeHeroAirborneWallContact_pal();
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
    case HERO_STATE_CLANK_JUMP:
    case HERO_STATE_CLANK_LEDGE_JUMP:
    case HERO_STATE_GIANT_CLANK_JUMP:
    case HERO_STATE_QUICKSAND_JUMP:
    case HERO_STATE_MAGNET_JUMP:
    case HERO_STATE_BOUNCE_JUMP:
    case HERO_STATE_JUMP_137:
    case HERO_STATE_JUMP_146:
        if ((g_hero.state.current == HERO_STATE_LEDGE_JUMP) && (g_hero.pack_disabled == 0) && (g_hero.items[3].item_id == ITEM_THRUSTER_PACK)) {
            if (math_is_below_plane_within_depth(10.0f) != 0) {
                hero_play_sound(4, 0);
            }
        }
        if ((g_hero.jump_from_ice != 0) && (g_hero.on_ice_ground != 0)) {
            g_hero.target_speed = (f32) g_hero.ground_speed;
        } else {
            if (g_hero.frames_since_landing != 0) {
                hero_resolve_stick_direction(0.119f, 0);
            }
            hero_resolve_stick_direction(g_hero.air_stick_speed, 0);
        }
        temp_a2_5 = g_hero.takeoff_frame;
        jump_frames = g_hero.state_timer;
        if (jump_frames == temp_a2_5) {
            qcopy(g_hero.fall_look_point, g_hero.motion.pos);
        }
        if ((g_hero.frames_since_landing != 0) || ((jump_frames < temp_a2_5) && (jump_state = g_hero.state.current, (jump_state != HERO_STATE_HIGH_JUMP)) && (jump_state != HERO_STATE_PACK_LONG_JUMP) && (jump_state != HERO_STATE_JUMP_12) && (jump_state != HERO_STATE_WALL_JUMP) && (jump_state != HERO_STATE_LEDGE_JUMP) && (jump_state != HERO_STATE_JUMP_137) && (jump_state != HERO_STATE_CLANK_LEDGE_JUMP))) {
            hero_steer_heading(0, PAL_ACCEL(0.015f), PAL_ACCEL(0.2f), 0.30019668f);
            saved_speed = g_hero.ground_speed;
            if ((u8) g_hero.frames_since_landing >= 2) {
                g_hero.ground_speed = (f32) (saved_speed * 0.4f);
            }
            if (g_hero.locked_on != 0) {
                hero_compute_push_direction(g_hero.lock_yaw);
            } else {
                hero_compute_push_direction(99999.0f);
            }
            g_hero.ground_speed = saved_speed;
            if (g_hero.frames_since_landing != 1) {
                hero_approach_speed(g_hero.air_speed_step_up, g_hero.jump_decel);
            }
            if (g_hero.frames_since_landing != 0) {
                if (g_pad_state.no_direction != 0) {
                    if (g_hero.on_no_walk_moby != 0) {
                        g_hero.ground_speed = 0.0f;
                    }
                }
                if (g_hero.frames_since_landing != 0) {
                    hero_shrink_vector_by_amount(g_hero.jump_decel);
                }
            }
            hero_build_move_impulse(0.5f, PAL_SPEED(PER_SEC(2)));
            if (g_hero.state.current == HERO_STATE_RUN_JUMP) {
                flip_frames = g_hero.state_timer;
                if (flip_frames < (g_hero.takeoff_frame + 3)) {
                    cam_offset_point_by_side_direction((s32) g_hero.motion.velocity, (s32) g_hero.motion.velocity, (f32) flip_frames * PAL_ACCEL(PER_SEC_SQ(16)));
                }
            }
            if (g_hero.state.current == HERO_STATE_PACK_JUMP) {
                long_jump_frames = g_hero.state_timer;
                if (long_jump_frames < 0x1c) {
                    cam_offset_point_by_side_direction((s32) g_hero.motion.velocity, (s32) g_hero.motion.velocity, (f32) long_jump_frames * PAL_ACCEL(PER_SEC_SQ(53)));
                }
            }
            if ((g_hero.state_timer < 0x8) && (g_hero.stick_magnitude > 0.2f)) {
                qcopy(v0, g_hero.motion.pos);
                cam_offset_point_in_view_space((s32)((VecQuad*)v0), (s32)((VecQuad*)v0), 0.5f);
                cam_offset_point_by_side_direction((s32) ((VecQuad*)v10), (s32)((VecQuad*)v0), 0.95f);
                if (CollLine((s32)((VecQuad*)v0), (s32) ((VecQuad*)v10), 4, (s32) g_hero.moby, 0) != 0) {
                    g_hero.jump_blocked_ahead = 1;
                }
            }
        } else {
            hero_update_hop_velocity_pal();
        }
        temp_f1_14 = g_hero.ground_z;
        tracked_z = g_hero.smoothed_ground_z;
        if (tracked_z < temp_f1_14) {
            raised_z = tracked_z + PAL_ACCEL(PER_SEC(5));
            g_hero.smoothed_ground_z = raised_z;
            if (temp_f1_14 < raised_z) {
                g_hero.smoothed_ground_z = temp_f1_14;
            }
        }
        hero_z = g_hero.motion.pos[2];
        if (hero_z < g_hero.smoothed_ground_z) {
            g_hero.smoothed_ground_z = hero_z;
        }
        if ((g_hero.takeoff_frame < g_hero.state_timer) && (cam_get_view_space_height((s32) g_hero.motion.velocity) < 0.001f) && ((g_hero.velocity_keys_active == 0) || (g_hero.state_timer > g_hero.velocity_keys_end_frame)) && ((g_hero.state.current != HERO_STATE_DOUBLE_JUMP) || (g_hero.state_timer >= 0xf))) {
            landing_value = g_hero.fall_gravity;
            g_hero.past_jump_apex = 1;
            if (landing_value != 0.0f) {
                g_hero.jump_gravity = landing_value;
            }
        }
        if (g_hero.vehicle_mode == HERO_AS_RATCHET) {
            hero_apply_mode_pose_offsets_pal();
        }
        if (g_hero.vehicle_mode == HERO_AS_CLANK) {
            UpdateHeroMotionResponseParameters_pal();
        }
        jump_state_2 = g_hero.state.current;
        if ((jump_state_2 == HERO_STATE_PACK_LONG_JUMP) || (jump_state_2 == HERO_STATE_THRUSTER_JUMP)) {
            moby_trail_update((s32) (&g_hero.trail), (g_hero.state_timer < 0xb) ? 0 : 2);
        }
        if (g_hero.state.current == HERO_STATE_BOUNCE_JUMP) {
            moby_trail_update((s32) (&g_hero.trail), (g_hero.state_timer < 0xc) ? 0 : 2);
        }
        if (g_hero.state.current == HERO_STATE_PACK_LONG_JUMP) {
            if (g_hero.state_timer >= 8) {
                if (g_hero.anim_frame < 28.0f) {
                    hero_build_relative_point((s32)((VecQuad*)v0), 1, 0.8f, 0.0f, 0.3f);
                    swipe_hit_count = coll_process_hit(0.9f, (s32)((VecQuad*)v0), 0, (s32) g_hero.moby, 0);
                    if (swipe_hit_count != 0) {
                        FastVecScale((s32) ((VecQuad*)v10), (s32) g_hero.motion.displacement, 7.0f);
                        for (swipe_hit_index = 0; swipe_hit_index < swipe_hit_count; swipe_hit_index++) {
                            if (moby_is_in_special_class_range(((s32 *)g_nearby_mobys_l11)[swipe_hit_index]) != 0) {
                                moby_queue_hit(((s32 *)g_nearby_mobys_l11)[swipe_hit_index], (s32) g_hero.moby, 0x10000, (s32) g_hero.motion.pos, (s32) ((VecQuad*)v10), 1.0f);
                            }
                        }
                    }
                }
            }
        }
        if ((g_hero.state.current == HERO_STATE_BURN_JUMP) && (g_hero.past_jump_apex == 0) && (g_hero.motion.velocity[2] > 0.030000001f)) {
            EmitHeroTimedEffects_pal();
        }
        ApplyHeroGravityAndJumpMotion_pal();
        ProbeHeroAirborneWallContact_pal();
        break;
    case HERO_STATE_HURT:
        slide_speed = cam_get_view_space_vector_length((s32)g_hero.motion.velocity);
        decel_s16 = PAL_ACCEL(PER_SEC_SQ(4));
        if ((g_hero.air_frames == 0) && (g_hero.state_timer >= 0x9)) {
            decel_s16 = 0.004f;
        }
        slide_speed = slide_speed - decel_s16;
        if (slide_speed < 0.0f) {
            slide_speed = 0.0f;
        }
        if (g_hero.on_magnet_ground != 0) {
            hero_try_surface_push_response(3.7f, 0.0f, 0.35f);
        }
        var_s0_3 = g_hero.motion.velocity;
        cam_set_view_space_vector_length((s32) var_s0_3, (s32) var_s0_3, slide_speed);
        hero_apply_mode_transform((s32) var_s0_3, (s32) var_s0_3, 0.004f);
        break;
    case HERO_STATE_SURFACE_HURT:
        qzero(g_drive_velocity_view);
        g_hero.motion.velocity[2] = -PAL_SPEED(PER_SEC(23));
        break;
    case HERO_STATE_APPROACH_TARGET_POSE:
        FastVecSub((s32)((VecQuad*)v0), (s32)g_hero.target_pose, (s32)g_hero.motion.pos);
        g_hero.motion.move_yaw = fast_arc_tan(v0[0], v0[1]);
        goal_distance = vec_length_xy((s32)((VecQuad*)v0));
        if (goal_distance > 0.2f) {
            g_hero.stick_magnitude = 1.0f;
            g_hero.motion.move_yaw = fast_arc_tan(v0[0], v0[1]);
            g_hero.target_speed = goal_distance;
            if (goal_distance < g_hero_walk_speed_ranges_l11[0][2]) {
                g_hero.target_speed = g_hero_walk_speed_ranges_l11[0][1] * PAL_SPEED(PER_SEC(1));
            } else {
                g_hero.target_speed = g_hero_walk_speed_ranges_l11[1][1] * PAL_SPEED(PER_SEC(1));
            }
            if (g_hero.vehicle_mode == HERO_AS_CLANK) {
                g_hero.target_speed = PAL_SPEED(PER_SEC(0.9f));
            }
        } else {
            g_hero.stick_magnitude = 1.0f;
            g_hero.motion.move_yaw = (f32) g_hero.target_pose[3];
            g_hero.target_speed = 0.0f;
        }
        speed62 = 1.0f;
        if (g_hero.vehicle_mode == HERO_AS_HOLOGUISE) {
            hero_steer_heading(0, PAL_ACCEL(0.03f), PAL_ACCEL(0.3f), 0.11170109f);
        } else if (g_hero.vehicle_mode == HERO_AS_CLANK) {
            hero_steer_heading(0, PAL_ACCEL(0.03f), PAL_ACCEL(0.3f), PAL_SPEED(DEG_PER_SEC(450)));
        } else if (g_hero.vehicle_mode == HERO_AS_RATCHET) {
            hero_steer_heading(0, PAL_ACCEL(0.03f), PAL_ACCEL(0.3f), PAL_SPEED(DEG_PER_SEC(450)));
        }
        if (g_hero.vehicle_mode == HERO_AS_RATCHET) {
            hero_apply_mode_pose_offsets_pal();
        }
        hero_approach_speed(speed62 * PAL_ACCEL(0.005f), 0.008f);
        hero_compute_push_direction(99999.0f);
        if (g_hero.vehicle_mode == HERO_AS_RATCHET) {
            DeflectHeroOffSteepSurface_pal(1);
        }
        if (g_hero.air_frames != 0) {
            hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.displacement, PAL_ACCEL(PER_SEC_SQ(25)));
            hero_cancel_velocity_into_wall_pal();
        } else {
            hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.velocity, 0.0216f);
        }
        {
            s32 found, k, m;
            qcopy(v10, g_hero.motion.body_center);
            found = coll_process_hit(g_hero.capsule_radius + 0.2f, (s32)((VecQuad*)v10), 0, (s32) g_hero.moby, 0);
            for (k = 0; k < found; k++) {
                m = ((s32 *)g_nearby_mobys_l11)[k];
                if (m != 0) {
                    switch (*(s16 *)(m + 0xAA)) {
                    case 0xCB:
                        moby_queue_hit(m, (s32) g_hero.moby, 0x10000, (s32) g_hero.motion.body_center, (s32) g_impact_effect_data, 100.0f);
                        break;
                    case 0x1366:
                        moby_raise_state_to_8_l00();
                        break;
                    case 0x1367:
                        moby_raise_state_to_eight_copy();
                        break;
                    }
                }
            }
        }
        break;
    case HERO_STATE_BRAKE_AT_TARGET_POSITION:
        FastVecSub((s32)((VecQuad*)v0), (s32)g_hero.target_pose, (s32)g_hero.motion.pos);
        if (FastVecDot((s32)((VecQuad*)v0), (s32)g_hero.motion.momentum) < 0.0f) {
            vec_clear_128((s32)g_hero.motion.momentum);
        }
        vec_clear_128((s32)g_hero.motion.velocity);
        hero_shrink_vector_by_amount(0.0108f);
        DeflectHeroOffSteepSurface_pal(0);
        if (g_hero.air_frames != 0) {
            hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.target_pose - 0x1790, PAL_ACCEL(PER_SEC_SQ(25)));
            hero_cancel_velocity_into_wall_pal();
            break;
        }
        hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.velocity, 0.0216f);
        break;
    case HERO_STATE_FIDGET:
    case HERO_STATE_AT_TARGET_POSE:
        vec_clear_128((s32)g_hero.motion.velocity);
        break;
    case HERO_STATE_QUICKSAND_STUCK:
        vec_clear_128((s32)g_hero.motion.velocity);
        if (((f32) g_hero.sink_jump_count * 0.5f) < (g_hero.sink_surface_z - g_hero.motion.pos[2])) {
            g_hero.motion.velocity[2] = -PAL_SPEED(PER_SEC_SQ(15));
        } else {
            g_hero.motion.velocity[2] = -PAL_SPEED(PER_SEC(1));
        }
        break;
    case HERO_STATE_BURN_DEATH:
        part_emit_hero_radial_particles_pal();
        /* fallthrough */
    case HERO_STATE_DEADLY_GROUND_SINK:
        vec_clear_128((s32)g_hero.motion.velocity);
        (*(f32*)((s8 *)((g_hero.motion.velocity)) + 8)) = -PAL_SPEED(PER_SEC(1));
        break;
    case HERO_STATE_CLANK_BURN_DEATH:
        vec_clear_128((s32)g_hero.motion.velocity);
        (*(f32*)((s8 *)((g_hero.motion.velocity)) + 8)) = -PAL_SPEED(PER_SEC_SQ(21));
        break;
    case HERO_STATE_CLANK_IDLE:
    case HERO_STATE_CLANK_DYING:
        hero_try_surface_push_response(3.7f, 0.0f, 0.35f);
        hero_resolve_stick_direction(1.0f, 0);
        g_hero.target_speed = 0.0f;
        hero_approach_speed(0.0f, PAL_ACCEL(0.0035f));
        vec_clear_128((s32)g_hero.motion.velocity);
        DeflectHeroOffSteepSurface_pal(0);
        if (g_hero.air_frames != 0) {
            hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.resolved_velocity_z, PAL_ACCEL(PER_SEC_SQ(25)));
            hero_cancel_velocity_into_wall_pal();
            break;
        }
        hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.velocity, 0.0216f);
        break;
    case HERO_STATE_CLANK_ATTACK:
        g_hero.target_speed = 0.0f;
        attack_params_4d = &g_hero_state_params_l11[g_hero.attack_record];
        attack_kind_4d = (attack_params_4d->swing);
        switch (attack_kind_4d) {
        case 0:
            if (g_hero.anim_frame < 5.5f) {
                g_hero.target_speed = PAL_SPEED(PER_SEC(3.5f));
            }
            break;
        case 1:
            if (g_hero.anim_frame < 5.5f) {
                g_hero.target_speed = PAL_SPEED(PER_SEC(3.5f));
            }
            break;
        }
        if (g_hero.anim_changing == 0) {
            attack_frame_4d = g_hero.anim_frame;
            if ((f32) (attack_params_4d->hit_start_frame) <= attack_frame_4d) {
                if (attack_frame_4d <= (f32) (attack_params_4d->hit_end_frame)) {
                    hit_joint = (((attack_params_4d->swing) ^ 1) == 0) ? 0 : 2;
                    moby_transform_joint_to_world((s32) g_hero.moby, hit_joint, (s32) ((VecQuad*)v10));
                    moby_transform_joint_to_world((s32) g_hero.moby, hit_joint | 1, (s32) ((VecQuad*)v20));
                    FastVecAdd((s32)((VecQuad*)v0), (s32) ((VecQuad*)v10), (s32) ((VecQuad*)v20));
                    FastVecScale((s32)((VecQuad*)v0), (s32)((VecQuad*)v0), 0.5f);
                    coll_sweep_from_object((s32) g_hero.moby, (s32)((VecQuad*)v0), 0x10000, 0.25f, 1.0f, 1.0f, 0, 1, 0);
                }
            }
        }
        ApproachValue((s32)&g_hero.anim_speed, 1.0f, 0.2f);
        if ((g_hero.heading_locked != 0) || (g_hero.melee_target != 0)) {
            g_hero.motion.move_yaw = (f32) g_hero.attack_target_yaw;
            hero_steer_heading(0, PAL_ACCEL(0.05f), PAL_ACCEL(0.2f), PAL_SPEED(DEG_PER_SEC(970)));
        } else {
            hero_select_aim_target_l00(5.0f, DEG(45), DEG(45));
        }
        hero_approach_speed(PAL_ACCEL(PER_SEC_SQ(37)), PAL_ACCEL(PER_SEC_SQ(28)));
        if (g_hero.heading_locked != 0) {
            if (g_hero.gravity_mode == HERO_GRAVITY_TOWARD_REFERENCE_POINT) {
                hero_set_push_direction((s32) g_hero.melee_target_dir);
            } else {
                hero_compute_push_direction(g_hero.attack_target_yaw);
            }
        } else {
            hero_compute_push_direction(99999.0f);
        }
        if (g_hero.air_frames != 0) {
            g_hero.motion.velocity[2] = (f32) (g_hero.motion.displacement[2] - PAL_ACCEL(PER_SEC_SQ(25)));
            hero_cancel_velocity_into_wall_pal();
        } else {
            g_hero.motion.velocity[2] = (f32) (g_hero.motion.velocity[2] - 0.0216f);
        }
        hero_try_surface_push_response(0.7f, 0.0f, 0.3f);
        break;
    case HERO_STATE_CLANK_GLIDE:
        hero_resolve_stick_direction(PAL_SPEED(PER_SEC(2)), 0);
        hero_steer_heading(0, PAL_ACCEL(0.04f), PAL_ACCEL(0.2f), 0.17453296f);
        hero_approach_speed(0.006f, PAL_ACCEL(PER_SEC_SQ(7)));
        hero_compute_push_direction(99999.0f);
        cam_project_vector_onto_view_plane((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity);
        hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.velocity, PAL_SPEED(0.024000002f));
        break;
    case HERO_STATE_CLANK_SLIP:
        g_hero.motion.move_yaw = (f32) g_hero.downhill_yaw;
        g_hero.target_speed = PAL_SPEED(PER_SEC(5.5f));
        hero_approach_velocity_pal(PAL_ACCEL(PER_SEC_SQ(25)));
        launch_accel = PAL_ACCEL(0.005f);
        var_a1_5_u2 = g_hero.motion.resolved_velocity_z;
        hero_apply_mode_transform((s32)g_hero.motion.velocity, (s32) var_a1_5_u2, launch_accel);
        break;
    case HERO_STATE_CLANK_FALL:
        hero_resolve_stick_direction(0.060000002f, 0);
        if (g_hero.move_lock_timer == 0) {
            hero_update_hop_velocity_pal();
        }
        hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.velocity, PAL_ACCEL(0.0033333334f));
        if (g_hero.motion.velocity[2] < -PAL_SPEED(PER_SEC(10))) {
            g_hero.motion.velocity[2] = -PAL_SPEED(PER_SEC(10));
        }
        break;
    case 0x44:
        if (g_hero.motion.velocity[2] > 0.0f) {
            hero_start_pose_offset(0.0f, PAL_SPEED(PER_SEC(DEG(720))), 0.0f);
        }
        hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.velocity, PAL_ACCEL(PER_SEC_SQ(20)));
        break;
    case HERO_STATE_CLANK_RUN:
    case 0x4C:
        hero_resolve_stick_direction(0.060000002f, 0);
        var_f14 = 0.19896756f;
        turn_accel_s40 = 0.04752f;
        if (g_hero.run_quick_turn != 0) {
            var_f14 = PAL_SPEED(PER_SEC(DEG(670)));
            turn_accel_s40 = PAL_ACCEL(0.037f);
        }
        hero_steer_heading(0, turn_accel_s40, PAL_ACCEL(0.15f), var_f14);
        hero_approach_speed(PAL_ACCEL(0.005f), PAL_ACCEL(PER_SEC_SQ(20)));
        if (g_hero.motion.flat_speed < PAL_SPEED(PER_SEC_SQ(42))) {
            g_hero.run_turning = 1;
            if ((math_fabs(g_hero.motion.yaw_error) > DEG(100)) && (g_hero.stick_magnitude > 0.8f)) {
                g_hero.run_quick_turn = 1;
            }
        }
        prior_stick_angle = ReadPadFloatHistory(0);
        if ((FastDiffRots(prior_stick_angle, ReadPadFloatHistory(2)) > DEG(150)) && (math_fabs(g_hero.motion.yaw_error) > DEG(70)) && (g_hero.stick_magnitude > 0.8f)) {
            g_hero.run_quick_turn = 1;
            g_hero.run_turning = 1;
        }
        if (math_fabs(g_hero.motion.yaw_error) < DEG(5)) {
            g_hero.run_turning = 0;
        }
        if (g_hero.run_quick_turn != 0) {
            if (math_fabs(g_hero.motion.yaw_error) < DEG(4)) {
                g_hero.run_quick_turn = 0;
            }
            if (g_hero.run_quick_turn != 0) {
                air_skid_cap = PAL_SPEED(0.05f) - (math_fabs(g_hero.motion.yaw_error) * 0.025464792f);
                if (air_skid_cap < 0.0f) {
                    air_skid_cap = 0.0f;
                }
                if (air_skid_cap < g_hero.target_speed) {
                    g_hero.target_speed = air_skid_cap;
                }
            }
        }
        if (g_hero.run_turning != 0) {
            hero_compute_push_direction(g_hero.motion.move_yaw);
        } else {
            hero_compute_push_direction(99999.0f);
        }
        DeflectHeroOffSteepSurface_pal(1);
        if (g_hero.air_frames != 0) {
            hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.resolved_velocity_z, PAL_ACCEL(PER_SEC_SQ(25)));
            hero_cancel_velocity_into_wall_pal();
        } else {
            hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.velocity, 0.0216f);
        }
        break;
    case HERO_STATE_CLANK_HURT:
        damped_speed = vec_length_xy((s32)g_hero.motion.velocity);
        if (g_hero.air_frames != 0) {
            damped_speed = damped_speed * 0.98800004f;
        } else {
            damped_speed = damped_speed * 0.90400004f;
        }
        clamp_vec_length_xy((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, damped_speed);
        hero_base = &g_hero;
        (*(s32 *)&hero_base->motion.velocity[2]) = 0;
        if ((hero_base->air_frames) != 0) {
            hero_apply_mode_transform((s32)g_hero.motion.velocity, (s32)g_hero.motion.resolved_velocity, 0.0088f);
        } else {
            hero_apply_mode_transform((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, 0.004f);
        }
        break;
    case HERO_STATE_CLANK_LEDGE_SHIMMY_YAW_PLUS_90:
    case HERO_STATE_CLANK_LEDGE_SHIMMY_YAW_MINUS_90:
        g_hero.anim_speed = 1.3f;
        FastVecSub((s32)g_hero.motion.move_dir, (s32)g_hero.ledge_hang_pos, (s32)g_hero.ledge_pull_pos);
        g_hero.motion.move_yaw = fast_arc_tan(g_hero.motion.move_dir[0], g_hero.motion.move_dir[1]);
        hero_steer_heading(0, PAL_ACCEL(0.02f), PAL_ACCEL(0.2f), PAL_SPEED(DEG_PER_SEC(270)));
        FastVecSub((s32) ((VecQuad*)m60), (s32)g_hero.ledge_hang_pos, (s32)g_hero.ledge_pull_pos);
        vec_clear_128((s32) g_hero.motion.velocity);
        if (g_hero.state.current == HERO_STATE_CLANK_LEDGE_SHIMMY_YAW_PLUS_90) {
            FastVecCross((s32) v40, (s32) g_hero.gravity_dir, (s32) ((VecQuad*)m60));
        } else {
            FastVecCross((s32) v40, (s32) ((VecQuad*)m60), (s32) g_hero.gravity_dir);
        }
        vec_scale_to_length((s32) v40, (s32) v40, 0.2f);
        FastVecAdd((s32) v50, (s32)g_hero.motion.pos, (s32) v40);
        if ((hero_find_ledge_grab_pal((s32)g_hero.motion.pos, (s32)g_hero.motion.rot, 0) != 0) && (hero_find_ledge_grab_pal((s32) v50, (s32)g_hero.motion.rot, (s32)((VecQuad*)v0)) != 0)) {
            FastVecSub((s32)g_hero.motion.velocity, (s32)((VecQuad*)v0), (s32)g_hero.motion.pos);
            vec_scale_to_length((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, g_hero_speed_by_step[FloatToInt(g_hero.anim_frame)] * 0.5f);
            break;
        }
        break;
    case 0x60:
    case HERO_STATE_CUTSCENE:
        vec_clear_128((s32)g_hero.motion.velocity);
        break;
    }
    if (entry_substate != g_hero.state.step) {
        g_hero.step_frames = 0;
    }
    if (entry_anim != hero_moby->next_seq) {
        g_hero.anim_seq_frames = 0;
    }
}
