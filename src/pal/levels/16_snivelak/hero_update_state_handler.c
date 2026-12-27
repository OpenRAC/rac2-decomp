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
#include "structs/weapon_row.h"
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

#define M2C_BITWISE(type, expr) ((type)(expr))
extern char g_drive_velocity_view[];
extern UsageStat g_progress_statistics[];
extern u32 g_frame_counter MACRO_ADDR;
extern s32 g_current_map_index MACRO_ADDR;
extern u8 g_status_flag_b[0x40] MACRO_ADDR;
extern u8 g_hero_override_flag MACRO_ADDR;
extern f32 g_hero_walk_speed_ranges_l16[][4] MACRO_ADDR;
extern s32 g_spherical_world_l16 MACRO_ADDR;
extern u8 g_hero_state_data_l16[];
extern CameraSystem g_camera_l16;
extern u8 g_nearby_mobys_l16[];
extern HeroEase g_hero_joint_eases_l16[];
extern u8 g_hero_speed_value_l16[];
extern u8 g_hero_signed_value[];
extern HeroAttack g_hero_state_params_l16[];
extern WeaponRow g_weapon_table_l16[];
extern s32 coll_process_hit(f32, s32, s32, s32, s32);
extern void make_hit_descriptor(s32, s32, s32, f32, s32);
extern void moby_queue_hit(s32, s32, s32, s32, s32, f32);
extern void part_spawn_white_flash_pal(s32, s32, s32, f32);
extern void pad_clamp_stick_to_unit_range(s32, s32, f32);
extern float AdjustHeroAnimationSpeedForTargetFrame(f32, f32, f32, f32);
extern void hero_start_pose_offset(f32, f32, f32);
extern void EmitHeroTimedEffects_pal(void);
extern void ProbeHeroAirborneWallContact_pal(void);
extern s32 ProbeLedgeGrab_pal(s32, s32, s32);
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
extern void UpdateHeroVelocityForStateWithYawSpring_pal(void);
extern void hero_select_aim_target_l00(f32, f32, f32);
extern void hero_apply_mode_pose_offsets_pal(void);
extern void hero_apply_mode_pose_offsets_pal(void);
extern void UpdateHeroLeanAndSwayParameters(void);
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
extern s32 hero_get_weapon_anim_id(s32);
extern void ClipHeroVelocityAgainstWall_pal(s32);
extern char g_impact_effect_data[] MACRO_ADDR;
extern void moby_raise_state_to_8_l00();
extern void moby_raise_state_to_eight_copy();

/* Runs the player's per-frame behaviour for the current action (walking, jumping, swinging, swimming and so on) (PAL). */
void hero_update_state_handler_pal(void) {
    f32 speed62;
    s32 lim67;
    s32 *cnt32;
    f32 vec_a[4] __attribute__((aligned(16)));
    f32 vec_b[4] __attribute__((aligned(16)));
    f32 vec_c[4] __attribute__((aligned(16)));
    f32 vec_d[4] __attribute__((aligned(16)));
    f32 vec_e[4] __attribute__((aligned(16)));
    f32 vec_f[4] __attribute__((aligned(16)));
    f32 vec_g[8] __attribute__((aligned(16)));
    f32 heading_matrix[16] __attribute__((aligned(16)));
    f32 vec_h[4] __attribute__((aligned(16)));
    f32 vec_i[4] __attribute__((aligned(16)));
    f32 stick_turn;
    f32 camera_blend;
    f32 k30;
    s32 next_anim;
    s32 next_anim_blend;
    f32 acceleration;
    void *impulse_vector;
    Moby *look_target_b;
    void* var_s1_5_u2;
    f32 var_f12_16_u2;
    void* var_a1_5_u2;
    s32 var_a0_2_u2;
    void* var_s0_3_u2;
    s32 var_v0_8_u2;
    s32 var_v1_4_u2;
    void* var_a0_13_u2;
    s32 var_a0_2_u3;
    void* var_s0_3_u3;
    s32 lunge_start_frame;
    s32 follower_switch_frame;
    s32 dive_start_frame;
    s32 follower_mode;
    f32 k02;
    s32 cntA40;

    f32 spE0;
    f32 spE4;
    f32 arrive_time_root;
    f32 spEC;
    f32 clamped_speed;
    f32 raised_planar_speed;
    f32 vertical_speed;
    s32 probe_path_index;
    f32 probe_path_offset;
    s32 lead_path_index;
    f32 lead_path_offset;
    f32 negated_path_gap;
    f32 glide_vertical_speed;
    s32 entry_substate;
    s32 entry_anim_id;
    s32 can_lean_on_path;
    f32 turn_anim_speed;
    f32 side_angle;
    f32 hand_offset_y;
    f32 planar_speed;
    f32 push_direction_y;
    f32 target_distance;
    f32 strike_offset_y;
    f32 temp_f0_16;
    f32 right_strike_offset_y;
    f32 temp_f0_18;
    f32 left_strike_offset_y;
    f32 half_lean;
    f32 temp_f0_21;
    f32 temp_f0_22;
    f32 spark_velocity_y;
    f32 slope_angle;
    f32 path_speed;
    f32 rope_gap;
    f32 switch_heading;
    f32 knock_angle;
    f32 raised_ground_height;
    f32 temp_f0_2;
    f32 distance_to_target;
    f32 temp_f0_3;
    f32 anchor_distance;
    f32 offset_y;
    f32 frames_to_arrive;
    f32 target_pitch;
    f32 push_y;
    f32 current_speed;
    f32 max_speed;
    f32 aim_yaw;
    f32 max_rope_gap;
    f32 vertical_velocity;
    f32 glide_height;
    f32 temp_f12_6;
    f32 temp_f12_7;
    f32 temp_f1;
    f32 path_direction;
    f32 new_height;
    f32 sink_scale_override;
    f32 temp_f1_13;
    f32 ground_height;
    f32 current_height;
    f32 pending_value;
    f32 temp_f1_17;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f1_5;
    f32 ground_clearance;
    f32 anim_time;
    f32 abs_facing_delta;
    f32 temp_f1_9;
    f32 temp_f20;
    f32 temp_f20_10;
    f32 temp_f20_11;
    f32 temp_f20_12;
    f32 spark_angle;
    f32 lookahead_distance;
    f32 previous_blend;
    f32 saved_speed;
    f32 temp_f20_17;
    f32 temp_f20_18;
    f32 temp_f20_19;
    f32 temp_f20_2;
    f32 drag_amount;
    f32 old_rope_length;
    f32 rope_length_change;
    f32 half_swing_frames;
    f32 temp_f20_7;
    f32 distance_error;
    f32 recent_stick_angle;
    f32 temp_f21;
    f32 temp_f21_2;
    f32 spark_speed;
    f32 temp_f22;
    f32 strike_angle;
    f32 temp_f22_3;
    f32 entry_vertical_velocity;
    f32 temp_f2;
    f32 abs_turn_angle;
    f32 abs_turn_angle_now;
    f32 path_floor_height;
    f32 path_height;
    f32 hover_clearance;
    f32 tracked_ground_height;
    f32 hero_height;
    f32 var_f0;
    f32 hover_damping;
    f32 var_f0_11;
    f32 friction;
    f32 var_f0_13;
    f32 var_f0_14;
    f32 var_f0_15;
    f32 var_f0_2;
    f32 wrapped_turn_delta;
    f32 ideal_distance;
    f32 facing_delta;
    f32 var_f0_6;
    f32 var_f0_7;
    f32 first_arm_angle;
    f32 lean_input;
    f32 accel_fraction;
    f32 var_f12_10;
    f32 var_f12_11;
    f32 target_gap;
    f32 var_f12_14;
    f32 lunge_scale;
    f32 var_f12_16;
    f32 slope_boost;
    f32 pitch_goal;
    f32 drift_accel;
    f32 var_f12_20;
    f32 var_f12_21;
    f32 var_f12_22;
    f32 var_f12_4;
    f32 var_f12_5;
    f32 var_f12_6;
    f32 var_f12_7;
    f32 var_f12_8;
    f32 var_f12_9;
    f32 var_f14;
    f32 var_f14_2;
    f32 stop_frames;
    f32 skid_factor;
    f32 turn_slowdown;
    f32 var_f1_4;
    f32 var_f1_5;
    f32 var_f20;
    f32 travel_distance;
    f32 bank_angle;
    f32 base_arm_angle;
    f32 slide_speed;
    f32 anchor_heading;
    f32 target_heading;
    f32 push_speed;
    f32 max_fall_speed;
    f32 turn_delta;
    f32 accel_scale;
    f32 deceleration;
    f32 var_f20_9;
    f32 rise_speed_goal;
    f32 var_f21_2;
    f32 reach_window;
    f32 steer_roll;
    f32 var_f21_5;
    f32 var_f21_6;
    f32 lean_scale;
    f32 max_lunge_scale;
    f32 glide_speed;
    f32 sink_scale;
    f32 var_f2;
    f32 skid_speed_cap;
    f32 lean_angle;
    f32 var_f2_4;
    f32 var_f2_5;
    s16 launch_frame;
    s32 temp_v0_4;
    s16 swing_anim_direction;
    s32 temp_v1_10;
    s32 temp_v1_9;
    s32 temp_a0_21;
    s32 turn_anim;
    s32 temp_a0_5;
    s32 temp_a0_7;
    s32 temp_a0_8;
    s32 temp_a0_9;
    s32 temp_a1_3;
    Moby *homing_target;
    Moby *attack_target;
    Moby *aim_target;
    s32 jump_frames;
    s32 temp_a2;
    s32 voice_slot;
    s32 other_voice_slot;
    s32 loop_voice_slot;
    s32 probe_result;
    s32 temp_s0_9;
    s32 item_poses_arm;
    s32 temp_v0;
    s32 hit_count;
    s32 fall_frames;
    s32 temp_v0_14;
    s32 next_node;
    s32 blend_frames;
    s32 kick_hit_count;
    s32 temp_v0_2;
    s32 temp_v1_12;
    s32 temp_v1_14;
    s32 pull_substate;
    s32 attack_frames;
    s32 attack_kind;
    s32 lunge_kind;
    s32 attack_frame;
    s32 temp_v1_23;
    s32 strike_frame;
    s32 temp_v1_26;
    s32 early_flip_frames;
    s32 long_flip_frames;
    s32 temp_v1_4;
    s32 temp_v1_5;
    s32 temp_v1_6;
    s32 temp_v1_7;
    s32 temp_v1_8;
    s32 var_a0;
    s32 var_a0_10;
    s32 var_a0_11;
    s32 button_held;
    s32 ground_velocity;
    s32 var_a0_4;
    s32 var_a0_5;
    s32 steering_locked;
    s32 may_select_target;
    s32 var_a1_2;
    s32 off_rail;
    s32 hit_index;
    s32 kick_hit_index;
    s32 var_s1;
    s32 force_forward;
    s32 use_turn_mode_1;
    s32 below_target;
    s32 var_v0;
    s32 var_v0_2;
    s32 swinging_forward;
    s32 var_v0_5;
    s32 var_v0_6;
    s32 var_v0_7;
    s32 table_offset;
    s32 var_v1;
    s32 var_v1_2;
    s32 may_auto_aim;
    s32 table_base;
    s32* var_s1_4;
    s32* var_s1_6;
    u16 temp_v0_3;
    u16 temp_v1_11;
    u16 temp_v1_2;
    u32 temp_a0;
    u32 temp_v1;
    u32 temp_v1_13;
    u32 rail_state;
    u32 burst_state;
    u32 fall_state;
    u32 pose_state;
    u32 steer_state;
    u32 jump_state;
    u32 landing_state;
    u32 ground_state;
    u32 var_a1_3;
    u8 hero_anim_id;
    u8 anim_id;
    u8 temp_v1_25;
    u8 var_a0_6;
    void* temp_a0_10;
    void* temp_a0_11;
    void* temp_a0_12;
    VoicePoolRow *voice_record;
    void* temp_a0_15;
    VoicePoolRow *other_voice_record;
    VoicePoolRow *loop_voice_record;
    Moby *anim_moby;
    void* temp_a0_6;
    void* temp_a1;
    Moby *carrier_moby;
    void* temp_a1_6;
    Moby *hero_moby;
    void* hero7C;
    f32 anchor_pitch;
    f32 gauge_angle;
    f32 min_planar_speed;
    void* heroA30;
    void* temp_s0;
    void* temp_s0_2;
    void* temp_s0_3;
    MobyTrail *follower_table;
    void* temp_s0_6;
    void* temp_s0_7;
    void* temp_s0_8;
    void* temp_s1;
    void* temp_s1_2;
    void* temp_s1_3;
    void* temp_s1_4;
    HeroMotion *own_position;
    HeroMotion *strike_origin;
    HeroMotion *rail_position;
    void* temp_s1_8;
    void* temp_s2;
    HeroMotion *hero_position;
    HeroAttack *temp_s2_3;
    Moby *weapon_moby;
    HeroMotion *swing_position;
    void* temp_s4;
    void* temp_s4_2;
    HeroMotion *tether_position;
    Moby *backward_anim_moby;
    Moby *anchor_moby;
    void* temp_v0_6;
    Moby *tether_target;
    Moby *forward_anim_moby;
    Moby *upper_anim_moby;
    Moby *swing_target;
    Hero *hero_base;
    void* temp_v1_37;
    void* temp_v1_38;
    void* temp_v1_39;
    void* var_a0_13;
    void* var_a0_7;
    void* var_a1_5;
    void* var_s0_3;
    void* var_s1_5;
    Moby *look_target;

    entry_substate = g_hero.state.step;
    hero_moby = g_hero.moby;
    entry_anim_id = (s32) hero_moby->next_seq;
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
        temp_v1 = g_hero.state.current;
        if ((temp_v1 == HERO_STATE_LOOK) || (temp_v1 == HERO_STATE_LOOK_WITH_WEAPON)) {
            if (g_hero.hide_hero != 0) {
                (*(VecQuad*)vec_a) = 0;
                vec_a[0] = 1.0f;
                matrix_mul_vec3((s32) g_hero.motion.move_dir, (s32)((VecQuad*)vec_a), (s32)g_camera_l16.matrix[0]);
                g_hero.motion.move_yaw = g_camera_l16.rot[2];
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
            if ((g_hero.stick_magnitude > 0.2f) || (anim_id = g_hero.moby->next_seq, (anim_id == 0xE)) || (anim_id == 0xF)) {
                if (g_hero.state.current == HERO_STATE_CROUCH) {
                    hero_steer_heading(0, PAL_ACCEL(0.002f), PAL_ACCEL(0.07f), 0.13962635f);
                }
                if (math_fabs(g_hero.motion.yaw_rate) > 0.0069813184f) {
                    turn_anim = g_hero.motion.yaw_rate < 0.0f;
                    turn_anim += 0xE;
                    if (g_hero.moby->next_seq != turn_anim) {
                        set_hero_animation_pal(turn_anim, 0, 4.0f);
                    }
                    turn_anim_speed = math_fabs(g_hero.motion.yaw_rate) * 12.564863f;
                    g_hero.anim_speed = turn_anim_speed;
                    if (turn_anim_speed < 0.55f) {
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
            ground_state = g_hero.state.current;
            g_hero.target_speed = 0.0f;
            if (ground_state == HERO_STATE_STOP) {
                accel_fraction = g_hero.motion.move_slope + 1.0f;
                if (accel_fraction > 1.0f) {
                    accel_fraction = 1.0f;
                }
                anim_moby = g_hero.moby;
                var_f20 = accel_fraction * 0.0108f;
                g_hero.stop_decel = var_f20;
                if (anim_moby->seq == anim_moby->next_seq) {
                    stop_frames = g_hero.motion.flat_speed / var_f20;
                    if ((stop_frames > 4.0f) && ((f32) anim_moby->next_frame < 5.5f)) {
                        AdjustHeroAnimationSpeedForTargetFrame(13.0f, stop_frames, 0.5f, -1.0f);
                        if (g_hero.anim_speed > 1.1f) {
                            g_hero.anim_speed = 1.1f;
                        }
                    } else if ((f32) g_hero.moby->next_frame > 6.5f) {
                        g_hero.anim_speed = 1.0f;
                    }
                }
            } else if (ground_state == HERO_STATE_CROUCH) {
                var_f20 = 0.0108f;
            } else {
                var_f20 = PAL_ACCEL(PER_SEC_SQ(17.7f));
            }
            hero_approach_speed(0.0f, var_f20);
            vec_clear_128((s32)g_hero.motion.velocity);
            hero_shrink_vector_by_amount(var_f20);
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
                ClipHeroVelocityAgainstWall_pal(0);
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
            upper_anim_moby = g_hero.moby;
            if ((upper_anim_moby->anim_flags & 2) && (upper_anim_moby->seq == 0x36)) {
                set_hero_animation_pal(hero_get_weapon_anim_id(0), 0, 4.0f);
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
        look_target = g_hero.pull_target;
        if (look_target != 0) {
            g_hero.motion.move_yaw = fast_arc_tan(look_target->position[0] - hero_moby->position[0], look_target->position[1] - hero_moby->position[1]);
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
        look_target_b = g_hero.grapple_target;
        if (look_target_b != 0) {
            g_hero.motion.move_yaw = fast_arc_tan(look_target_b->position[0] - hero_moby->position[0], look_target_b->position[1] - hero_moby->position[1]);
            hero_steer_heading(0, PAL_ACCEL(0.02f), PAL_ACCEL(0.15f), PAL_SPEED(PER_SEC(DEG(360))));
        }
        break;
    case HERO_STATE_GRAPPLE_PULL:
        qcopy(vec_a, g_hero.grapple_target->position);
        anchor_distance = fast_vec_dist((s32) g_hero.motion.pos, (s32)((VecQuad*)vec_a));
        g_hero.grapple_distance = anchor_distance;
        g_hero.target_arrival_frames = 50.0f;
        if (g_hero.grapple_pull_speed > 0.0f) {
            g_hero.target_arrival_frames = (f32) (anchor_distance / g_hero.motion.full_speed);
        }
        pull_substate = g_hero.state.step;
        if (pull_substate == 0) {
            ApproachValue((s32) &g_hero.grapple_pull_speed, PAL_SPEED(PER_SEC(27)), PAL_ACCEL(PER_SEC_SQ(80)));
            anchor_moby = g_hero.grapple_target;
            anchor_heading = fast_arc_tan(anchor_moby->position[0] - hero_moby->position[0], anchor_moby->position[1] - hero_moby->position[1]);
            if (g_hero.platform_moby != 0) {
                if (FastDiffRots(g_hero.motion.rot[2], anchor_heading) > (PI / 2)) {
                    anchor_heading = FastAddRotations(anchor_heading, PI);
                }
            }
            g_hero.motion.move_yaw = anchor_heading;
            hero_steer_heading(0, PAL_ACCEL(0.03f), PAL_ACCEL(0.15f), 0.14660768f);
        } else if (pull_substate == 1) {
            ApproachValue((s32) &g_hero.grapple_pull_speed, 0.0f, PAL_ACCEL(PER_SEC_SQ(42)));
        }
        if ((math_solve_quadratic((s32) &arrive_time_root, (s32) &spEC, -PAL_ACCEL(PER_SEC_SQ(21)), g_hero.grapple_pull_speed, 1.9f - g_hero.grapple_distance) > 0) && (arrive_time_root > 0.0f)) {
            g_hero.target_arrival_frames = arrive_time_root;
            g_hero.state.step = 1;
        }
        g_hero.grapple_pull_timer = 3;
        if (g_hero.target_arrival_frames < 17.0f) {
            g_hero.grapple_pull_ending = 1;
        }
        if (g_hero.grapple_pull_ending != 0) {
            StepAngleTowardTarget((s32) &g_hero.motion.rot[1], 0, 0.0f, PAL_SPEED(DEG_PER_SEC(220)));
        } else {
            anchor_pitch = FastAddRotations(-fast_arc_tan(vec_distance_xy((s32) g_hero.motion.pos, (s32)((VecQuad*)vec_a)), vec_a[2] - g_hero.motion.pos[2]), DEG(90));
            StepAngleTowardTarget((s32) &g_hero.motion.rot[1], 0, anchor_pitch, PAL_SPEED(DEG_PER_SEC(370)));
        }
        vec_c[0] = FastCos(FastAddRotations(g_hero.motion.rot[2], -DEG(90))) * -0.57f;
        offset_y = FastSin(FastAddRotations(g_hero.motion.rot[2], -DEG(90))) * -0.57f;
        vec_c[2] = 0;
        vec_c[1] = offset_y;
        FastVecAdd((s32) ((VecQuad*)vec_c), (s32) ((VecQuad*)vec_c), (s32) g_hero.motion.pos);
        FastVecSub((s32) ((VecQuad*)vec_b), (s32) g_hero.grapple_target->position, (s32) ((VecQuad*)vec_c));
        vec_scale_to_length((s32) g_hero.motion.velocity, (s32) ((VecQuad*)vec_b), g_hero.grapple_pull_speed);
        frames_to_arrive = g_hero.target_arrival_frames;
        if (frames_to_arrive < 25.0f) {
            g_hero.motion.velocity[2] = (f32) (g_hero.motion.velocity[2] - ((25.0f - frames_to_arrive) * PAL_ACCEL(PER_SEC_SQ(29))));
        }
        break;
    case HERO_STATE_GRAPPLE_HANG:
        ApproachValue((s32)&g_hero.tether_radius, g_hero.grapple_target_radius, PAL_SPEED(PER_SEC(10)));
        qcopy(g_hero.motion.velocity, g_hero.motion.displacement);
        FastVecScale((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, 0.9f);
        g_hero.motion.velocity[2] = (f32) (g_hero.motion.velocity[2] - 0.006f);
        qcopy(vec_a, g_hero.grapple_target->position);
        g_hero.grapple_distance = fast_vec_dist((s32)g_hero.motion.pos, (s32)((VecQuad*)vec_a));
        FastVecAdd((s32) ((VecQuad*)vec_b), (s32)g_hero.motion.pos, (s32)g_hero.motion.velocity);
        FastVecSub((s32) ((VecQuad*)vec_d), (s32) ((VecQuad*)vec_b), (s32)((VecQuad*)vec_a));
        vec_scale_to_length((s32) ((VecQuad*)vec_d), (s32) ((VecQuad*)vec_d), g_hero.tether_radius);
        FastVecAdd((s32) ((VecQuad*)vec_c), (s32)((VecQuad*)vec_a), (s32) ((VecQuad*)vec_d));
        FastVecSub((s32)g_hero.motion.velocity, (s32) ((VecQuad*)vec_c), (s32)g_hero.motion.pos);
        break;
    case HERO_STATE_GRAPPLE_SWING:
        if ((g_hero.anim_flags & 2) && (hero_moby->next_seq == 0x34)) {
            set_hero_animation_pal(HERO_ANIM_SWING_ON, 0xA, PAL_TO_USA_SPEED(12.0f));
            g_hero.anim_speed = 0.3f;
        }
        swing_target = g_hero.swing_target_moby;
        entry_vertical_velocity = g_hero.motion.velocity[2];
        if (swing_target != 0) {
            temp_v0_6 = swing_target->pvars;
            if ((temp_v0_6 != 0) && ((*(s32*)((s8 *)temp_v0_6 + 0x34)) != 0)) {
                target_heading = swing_target->rot[2];
                if (FastDiffRots(target_heading, g_hero.motion.rot[2]) > 90.0f) {
                    target_heading = FastAddRotations(target_heading, PI);
                }
                math_approach_with_velocity((s32) &g_hero.swing_yaw, target_heading, (s32) &g_hero.swing_yaw_vel, PAL_ACCEL(0.02f), PAL_ACCEL(0.3f), 0.0f, 0);
            }
        }
        g_hero.motion.move_yaw = (f32) g_hero.swing_yaw;
        hero_steer_heading(0, PAL_ACCEL(0.02f), PAL_ACCEL(0.3f), PAL_SPEED(DEG_PER_SEC(270)));
        FastVecSub((s32)((VecQuad*)vec_a), (s32) g_hero.swing_target_moby->position, (s32) g_hero.motion.pos);
        vec_scale_to_length((s32)((VecQuad*)vec_a), (s32)((VecQuad*)vec_a), 1.0f);
        if (vec_a[2] < 0.23f) {
            vec_a[2] = 0.23f;
        }
        vec_clear_128((s32) ((VecQuad*)vec_c));
        vec_c[2] = g_hero.motion.rot[2];
        euler_to_matrix((s32) ((VecQuad*)vec_e), (s32) ((VecQuad*)vec_c));
        matrix_from_basis_rows((s32) ((VecQuad*)heading_matrix), (s32) ((VecQuad*)vec_e));
        transform_vector((s32)((VecQuad*)vec_a), (s32)((VecQuad*)vec_a), (s32) ((VecQuad*)heading_matrix));
        vec_b[0] = -fast_arc_tan(square_root((vec_a[0] * vec_a[0]) + (vec_a[2] * vec_a[2])), vec_a[1]);
        target_pitch = fast_arc_tan(vec_a[2], vec_a[0]);
        vec_b[1] = target_pitch;
        math_approach_with_velocity((s32) &g_hero.motion.rot[1], target_pitch, (s32) &g_hero.motion.rot_spring_vel[1], PAL_ACCEL(0.04f), PAL_ACCEL(0.2f), PAL_SPEED(DEG_PER_SEC(550)), 0);
        math_approach_with_velocity((s32) g_hero.motion.rot, vec_b[0], (s32) g_hero.motion.rot_spring_vel, PAL_ACCEL(0.04f), PAL_ACCEL(0.2f), PAL_SPEED(DEG_PER_SEC(550)), 0);
        below_target = g_hero.motion.pos[2] < g_hero.swing_target_moby->position[2];
        if (g_hero.swing_hooked != 0) {
            if ((below_target != 0) && (g_hero.state_timer >= 0x22) && (g_hero.stick_magnitude > 0.25f)) {
                hero_resolve_stick_direction(1.0f, 0);
                push_speed = g_hero.stick_magnitude * PAL_SPEED(0.0035f);
                if (push_speed > PAL_SPEED(PER_SEC(5))) {
                    push_speed = PAL_SPEED(PER_SEC(5));
                }
                vec_d[0] = FastCos(g_hero.motion.move_yaw) * push_speed;
                push_y = FastSin(g_hero.motion.move_yaw) * push_speed;
                temp_a0_10 = g_hero.motion.velocity;
                vec_d[2] = 0;
                vec_d[1] = push_y;
                FastVecAdd((s32) temp_a0_10, (s32) temp_a0_10, (s32) ((VecQuad*)vec_d));
            }
            if (g_hero.swing_hooked != 0) {
                hero_position = &g_hero.motion;
                if ((vec_distance_xy((s32)hero_position, (s32) g_hero.swing_target_moby->position) < (g_hero.swing_rest_length * 1.57f)) || (g_hero.ground_distance > 1.5f)) {
                    temp_s1_2 = g_hero.motion.velocity;
                    hero_apply_mode_transform((s32) temp_s1_2, (s32) g_hero.motion.displacement, 0.016f);
                    if ((g_hero.swing_entry_push != 0) && (cam_get_view_space_height((s32) temp_s1_2) > 0.0f)) {
                        FastVecSub((s32) ((VecQuad*)vec_d), (s32)hero_position, (s32) g_hero.swing_target_moby->position);
                        hero_apply_mode_transform((s32) temp_s1_2, (s32) temp_s1_2, 0.0228f);
                    }
                }
                drag_amount = FastVecLength((s32)g_hero.motion.velocity) * 0.0003f;
                FastVecScale((s32) ((VecQuad*)vec_d), (s32)g_hero.motion.velocity, -1.0f);
                vec_scale_to_length((s32) ((VecQuad*)vec_d), (s32) ((VecQuad*)vec_d), drag_amount);
                FastVecAdd((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, (s32) ((VecQuad*)vec_d));
            }
        }
        tether_target = g_hero.swing_target_moby;
        if (tether_target != 0) {
            temp_s0 = tether_target->pvars;
            temp_s1_3 = g_hero.motion.velocity;
            if (temp_s0 != 0) {
                current_speed = FastVecLength((s32) temp_s1_3);
                max_speed = (*(f32*)((s8 *)temp_s0 + 0xC));
                clamped_speed = current_speed;
                if (max_speed < current_speed) {
                    ApproachValue((s32) &clamped_speed, max_speed, 0.006f);
                    vec_scale_to_length((s32) temp_s1_3, (s32) temp_s1_3, clamped_speed);
                }
            }
        }
        side_angle = FastAddRotations(g_hero.motion.rot[2], -DEG(90));
        tether_position = &g_hero.motion;
        temp_s4_2 = g_hero.motion.velocity;
        vec_i[0] = FastCos(side_angle) * 0.15f;
        hand_offset_y = FastSin(side_angle) * 0.15f;
        vec_i[2] = 0;
        vec_i[1] = hand_offset_y;
        FastVecAdd((s32) vec_i, (s32) vec_i, (s32)tether_position);
        FastVecAdd((s32) ((VecQuad*)vec_d), (s32) vec_i, (s32) temp_s4_2);
        FastVecSub((s32) ((VecQuad*)vec_h), (s32) ((VecQuad*)vec_d), (s32) g_hero.swing_target_moby->position);
        vec_scale_to_length((s32) ((VecQuad*)vec_h), (s32) ((VecQuad*)vec_h), g_hero.swing_length);
        FastVecAdd((s32) ((VecQuad*)vec_d), (s32) g_hero.swing_target_moby->position, (s32) ((VecQuad*)vec_h));
        FastVecSub((s32) temp_s4_2, (s32) ((VecQuad*)vec_d), (s32) vec_i);
        old_rope_length = g_hero.swing_length;
        math_spring_float_to_goal((s32) &g_hero.swing_length, (s32) &g_hero.swing_length_vel, g_hero.swing_rest_length, g_hero.swing_rope_spring_k, g_hero.swing_rope_damping, g_hero.swing_rope_max_speed);
        rope_length_change = g_hero.swing_length - old_rope_length;
        if (g_hero.swing_length < FastVecLength((s32) ((VecQuad*)vec_h))) {
            vec_scale_to_length((s32) ((VecQuad*)vec_h), (s32) ((VecQuad*)vec_h), rope_length_change);
            FastVecAdd((s32)tether_position, (s32)tether_position, (s32) ((VecQuad*)vec_h));
        }
        if ((g_hero.swing_entry_push != 0) && (below_target != 0)) {
            min_planar_speed = PAL_SPEED(PER_SEC(14));
            planar_speed = vec_length_xy((s32) temp_s4_2);
            raised_planar_speed = planar_speed;
            if (planar_speed < min_planar_speed) {
                math_spring_float_to_goal((s32) &raised_planar_speed, (s32) &g_hero.swing_push_speed, min_planar_speed, 0.06768f, PAL_ACCEL(0.3f), 0.0f);
                vec_d[0] = FastCos(g_hero.swing_yaw) * g_hero.swing_push_speed;
                push_direction_y = FastSin(g_hero.swing_yaw);
                vec_d[2] = 0.0f;
                vec_d[1] = push_direction_y * g_hero.swing_push_speed;
                FastVecAdd((s32) temp_s4_2, (s32) temp_s4_2, (s32) ((VecQuad*)vec_d));
            }
        }
        if ((g_hero.swing_hooked != 0) && (g_hero.air_frames != 0) && (((entry_vertical_velocity < 0.0f) && (g_hero.motion.velocity[2] > 0.0f)) || (g_hero.swing_anim_dir != 0))) {
            g_hero.swing_entry_push = 0;
            half_swing_frames = square_root(g_hero.swing_rest_length / g_hero.swing_gravity) * PI;
            swing_anim_direction = g_hero.swing_anim_dir;
            if (swing_anim_direction != 0) {
                swinging_forward = swing_anim_direction == 1;
            } else {
                (*(VecQuad*)vec_d) = *(VecQuad *)g_hero.motion.displacement;
                swinging_forward = hero_get_speed_along_forward((s32) ((VecQuad*)vec_d)) > 0.0f;
            }
            if (swinging_forward != 0) {
                if (hero_moby->next_seq != 0x35) {
                    set_hero_animation_pal(HERO_ANIM_SWING_ON, 6, 14.0f);
                    g_hero.swing_anim_dir = 1;
                } else {
                    forward_anim_moby = g_hero.moby;
                    if (forward_anim_moby->seq == forward_anim_moby->next_seq) {
                        AdjustHeroAnimationSpeedForTargetFrame(42.0f, half_swing_frames, 0.5f, -1.0f);
                        g_hero.swing_anim_dir = 0;
                    }
                }
            } else if (hero_moby->next_seq != 0x35) {
                set_hero_animation_pal(HERO_ANIM_SWING_ON, 0x15, 7.0f);
                g_hero.swing_anim_dir = 2;
            } else {
                backward_anim_moby = g_hero.moby;
                if (backward_anim_moby->seq == backward_anim_moby->next_seq) {
                    AdjustHeroAnimationSpeedForTargetFrame(12.0f, half_swing_frames, 0.5f, -1.0f);
                    g_hero.swing_anim_dir = 0;
                }
            }
        }
        break;
    case HERO_STATE_WRENCH_SLAM:
        if ((g_hero.anim_changing != 0) || (g_hero.anim_frame < (f32) g_hero_state_params_l16[g_hero.attack_record].end_frame)) {
            g_hero.items[0].timer = 2;
        }
        g_hero.target_speed = 0.0f;
        force_forward = 0;
        if ((*(s64 *)&g_hero.ground_type & (0xFFFFULL << 40)) || (g_hero.on_deadly_ground != 0) || (g_hero.ground_distance > 4.0f)) {
            force_forward = 1;
        }
        homing_target = g_hero.melee_target;
        if (homing_target != 0) {
            FastVecSub((s32)((VecQuad*)vec_a), (int)homing_target->position, (s32) g_hero.motion.pos);
            target_distance = cam_get_view_space_vector_length((s32)((VecQuad*)vec_a));
            if (((target_distance > 2.0f) && (target_distance < 5.0f)) || (force_forward != 0)) {
                g_hero.target_speed = PAL_SPEED(0.075f);
            }
            hero_approach_speed(PAL_ACCEL(PER_SEC_SQ(25)), PAL_ACCEL(PER_SEC_SQ(25)));
            vec_scale_to_length((s32) ((VecQuad*)vec_b), (s32)((u8 *)&g_hero), g_hero.ground_speed);
            cam_set_view_space_vector_length((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, 0.0f);
            FastVecAdd((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, (s32) ((VecQuad*)vec_b));
        } else {
            if ((force_forward != 0) && (g_hero.state_timer < 0x3a)) {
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
        ground_clearance = g_hero.ground_distance;
        rise_speed_goal = 0.15400001f;
        if (ground_clearance > 2.25f) {
            rise_speed_goal = 0.07700001f;
        } else if (ground_clearance > 1.8f) {
            rise_speed_goal = 0.10780001f;
        }
        if ((g_hero.anim_changing == 0) && (g_hero.anim_frame > 23.5f) && (g_hero.motion.displacement[2] < 0.0f) && (g_hero.air_frames != 0)) {
            qcopy(vec_a, g_hero.motion.pos);
            hero_apply_mode_transform_reversed((s32)((VecQuad*)vec_a), (s32)((VecQuad*)vec_a), -0.5f);
            vec_scale_to_length((s32) vec_e, (s32)((u8 *)&g_hero), 2.0f);
            make_hit_descriptor((s32) ((VecQuad*)vec_b), (s32) g_hero.moby, 0x10000, 2.0f, (s32) vec_e);
            vec_b[3] = HIT_PUSH_MARK;
            (*(u8*)((u8*)vec_c+9)) = 1;
            (*(u16*)((u8*)vec_c+0xA)) = 0x47;
            (*(u8*)((u8*)vec_c+8)) = 0;
            coll_process_hit(0.4f, (s32)((VecQuad*)vec_a), 0x10, (s32) g_hero.moby, (s32) ((VecQuad*)vec_b));
        }
        if (math_is_below_plane_within_depth(25.7f) != 0) {
            actuator_play_pattern(0x19);
            g_hero.item_hold_up_timer = 0x2a;
            if (g_hero_override_flag != 0) {
                g_camera_l16.shake[2].amplitude = 0.1f;
                g_camera_l16.shake[2].frames = 0x19;
                g_hero.charge_hit_timer = 0x1d;
                g_camera_l16.shake[0].frames_max = 0;
            }
        }
        attack_frames = g_hero.state_timer;
        dive_start_frame = 0xc;
        if (attack_frames < 7) {
            temp_s0_2 = g_hero.motion.velocity;
            vertical_speed = cam_get_view_space_height((s32) temp_s0_2);
            ApproachValue((s32) &vertical_speed, rise_speed_goal, PAL_SPEED(0.05f));
            cam_set_view_space_height((s32) temp_s0_2, (s32) temp_s0_2, vertical_speed);
        } else if (attack_frames > dive_start_frame) {
            temp_s1_4 = g_hero.motion.velocity;
            hero_apply_mode_transform((s32) temp_s1_4, (s32) temp_s1_4, 0.052f);
            if (cam_get_view_space_height((s32) temp_s1_4) < 0.0f) {
                g_hero.slam_descending = 1.0f;
            }
            max_fall_speed = -0.74000007f;
            if (g_spherical_world_l16 != 0) {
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
        if ((g_hero.anim_changing != 0) || (g_hero.anim_frame < (f32) g_hero_state_params_l16[g_hero.attack_record].end_frame)) {
            g_hero.items[0].timer = 2;
        }
        steering_locked = (g_hero.state.prev == HERO_STATE_LOOK) && (g_hero.state.prev_timer >= 0x12);
        if (steering_locked == 0) {
            if ((g_hero.heading_locked != 0) || (g_hero.melee_target != 0)) {
                use_turn_mode_1 = 0;
                if (g_hero.gravity_mode != HERO_GRAVITY_WORLD_DOWN) {
                    temp_s0_3 = g_hero.melee_target_dir;
                    turn_delta = hero_get_direction_angle_delta((s32) temp_s0_3, 0);
                    wrapped_turn_delta = hero_get_direction_angle_delta((s32) temp_s0_3, 1);
                } else {
                    turn_delta = fast_subtract_rotations(g_hero.attack_target_yaw, g_hero.motion.rot[2]);
                    wrapped_turn_delta = math_shortest_angle_delta(1, g_hero.attack_target_yaw, g_hero.motion.rot[2]);
                }
                if (wrapped_turn_delta < DEG(250)) {
                    use_turn_mode_1 = 1;
                }
                if (turn_delta > 0.0f) {
                    g_hero.anim_speed = (f32) (1.0f / (wrapped_turn_delta + 1.0f));
                }
                g_hero.motion.move_yaw = (f32) g_hero.attack_target_yaw;
                qcopy(g_hero.motion.move_dir, g_hero.melee_target_dir);
                if (use_turn_mode_1 != 0) {
                    hero_steer_heading(1, PAL_ACCEL(0.057f), PAL_ACCEL(0.2f), PAL_SPEED(DEG_PER_SEC(970)));
                } else {
                    hero_steer_heading(0, PAL_ACCEL(0.057f), PAL_ACCEL(0.2f), PAL_SPEED(DEG_PER_SEC(970)));
                }
            } else {
                    may_select_target = 1;
                    if ((g_hero.state.current == HERO_STATE_AIMED_ATTACK) && (g_hero.state_timer >= 0xa)) {
                        may_select_target = 0;
                    } else if ((g_hero.anim_changing == 0) && (g_hero.anim_frame > 6.0f)) {
                        may_select_target = 0;
                    }
                    if (may_select_target != 0) {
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
        if ((g_hero.anim_changing != 0) || (g_hero.anim_frame < (f32) g_hero_state_params_l16[g_hero.attack_record].hit_end_frame)) {
            g_hero.items[0].timer = 2;
        }
        attack_target = g_hero.melee_target;
        g_hero.target_speed = 0.0f;
        temp_s2_3 = &g_hero_state_params_l16[g_hero.attack_record];
        if (((s32)attack_target != 0) && (g_hero.state_timer < 3)) {
            own_position = &g_hero.motion;
            target_gap = vec_distance_xy((int)attack_target->position, (s32)own_position);
            if (g_spherical_world_l16 != 0) {
                target_gap = fast_vec_dist(g_hero.melee_target->position, (s32)own_position);
            }
            target_gap = target_gap - 0.5f;
            if (target_gap < 0.0f) {
                target_gap = 0.0f;
            }
            attack_kind = (temp_s2_3->swing);
            if (attack_kind == 0) {
                ideal_distance = 0.75f;
                reach_window = 0.8f;
                max_lunge_scale = 4.0f;
            } else if (attack_kind == 1) {
                ideal_distance = 0.6f;
                reach_window = 1.7f;
                max_lunge_scale = 4.0f;
            } else {
                ideal_distance = 1.3f;
                reach_window = 1.7f;
                max_lunge_scale = 1.9f;
            }
            distance_error = target_gap - ideal_distance;
            if (math_fabs(distance_error) < (reach_window + 3.0f)) {
                lunge_scale = distance_error * PER_SEC_SQ(4000);
                if (max_lunge_scale < lunge_scale) {
                    lunge_scale = max_lunge_scale;
                }
                if (lunge_scale > 1.0f) {
                    g_hero.speed_scale = lunge_scale;
                }
            }
        }
        lunge_kind = (temp_s2_3->swing);
        switch (lunge_kind) {
        case 0:
            if (g_hero.anim_frame < 18.0f) {
                g_hero.target_speed = g_hero.speed_scale * PAL_SPEED(PER_SEC(4.4f));
            }
            break;
        case 1:
            anim_time = g_hero.anim_frame;
            if ((g_hero.anim_changing != 0) || (anim_time < 9.0f)) {
                if (anim_time > 8.0f) {
                    g_hero.target_speed = g_hero.speed_scale * 0.060000002f;
                } else if (anim_time > 7.0f) {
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
            facing_delta = hero_get_direction_angle_delta((s32)g_hero.melee_target_dir, 0);
        } else {
            facing_delta = fast_subtract_rotations(g_hero.attack_target_yaw, g_hero.motion.rot[2]);
        }
        abs_facing_delta = math_fabs(facing_delta);
        if (((temp_s2_3->swing) == 1) && (facing_delta > 0.0f)) {
            g_hero.anim_speed = (f32) (1.0f / (abs_facing_delta + 1.0f));
        }
        g_hero.motion.move_yaw = (f32) g_hero.attack_target_yaw;
        qcopy(g_hero.motion.move_dir, g_hero.melee_target_dir);
        hero_steer_heading(0, PAL_ACCEL(0.05f), PAL_ACCEL(0.2f), PAL_SPEED(DEG_PER_SEC(970)));
    } else {
        may_auto_aim = 1;
        if (((temp_s2_3->swing) == 1) && (g_hero.anim_changing == 0) && (g_hero.anim_frame > 7.0f)) {
            may_auto_aim = 0;
        }
        if (may_auto_aim != 0) {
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
        if (g_spherical_world_l16 != 0) {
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
        lunge_start_frame = 0x8;
        follower_switch_frame = 0xF;
        attack_frame = g_hero.state_timer;
        g_hero.target_speed = 0.0f;
        if (attack_frame > lunge_start_frame) {
            if (attack_frame < 0xf) {
                g_hero.target_speed = PAL_SPEED(0.3f);
            }
        }
        if ((g_hero.state_timer == 7) && (g_hero.motion.platform_speed < PAL_SPEED(PER_SEC(20)))) {
            follower_table = &g_hero.trail;
            moby_trail_start((s32) g_hero.moby, (s32)follower_table);
            moby_trail_add_copy((s32)follower_table, 0x30, 2, 0.0f);
            moby_trail_add_copy((s32)follower_table, 0x17, 4, 0.0f);
            moby_trail_add_copy((s32)follower_table, 0xC, 6, 0.0f);
        }
        follower_mode = (g_hero.state_timer > follower_switch_frame) ? 5 : 0;
        moby_trail_update((s32) (&g_hero.trail), follower_mode);
        if (g_hero.state_timer > lunge_start_frame) {
            hero_approach_speed(PAL_ACCEL(PER_SEC_SQ(190)), PAL_ACCEL(0.025f));
        }
        if (g_hero.heading_locked != 0) {
            hero_compute_push_direction(g_hero.attack_target_yaw);
        } else {
            hero_compute_push_direction(99999.0f);
        }
        if (g_hero.state.current == HERO_STATE_WALLOPER_ATTACK) {
            strike_frame = g_hero.state_timer;
            if ((strike_frame > lunge_start_frame) && (strike_frame < 0x12)) {
                weapon_moby = g_hero.items[0].moby;
                if (weapon_moby != 0) {
                    strike_origin = &g_hero.motion;
                    vec_d[0] = 2.0f * FastCos(g_hero.motion.rot[2]);
                    vec_d[1] = 2.0f * FastSin(g_hero.motion.rot[2]);
                    vec_d[2] = 1.3f;
                    make_hit_descriptor((s32)((VecQuad*)vec_a), (s32) g_hero.moby, 0x30000, 3.0f, (s32) ((VecQuad*)vec_d));
                    (*(u8*)((u8*)vec_b+9)) = 3;
                    vec_a[3] = HIT_PUSH_MARK;
                    (*(u8*)((u8*)vec_b+8)) = 0;
                    strike_angle = g_hero.motion.rot[2];
                    (*(u16*)((u8*)vec_b+0xA)) = ((u16)weapon_moby->oclass);
                    vec_e[0] = FastCos(strike_angle) * 0.8f;
                    strike_offset_y = FastSin(strike_angle) * 0.8f;
                    vec_e[2] = 0.55f;
                    vec_e[1] = strike_offset_y;
                    FastVecAdd((s32) vec_e, (s32) vec_e, (s32)strike_origin);
                    part_emit_effects_at_nearby_mobys_pal((s32) weapon_moby, coll_process_hit(0.8f, (s32) vec_e, 0, (s32) weapon_moby, (s32)((VecQuad*)vec_a)));
                    strike_angle = FastAddRotations(g_hero.motion.rot[2], -0.8726647f);
                    vec_e[0] = FastCos(strike_angle) * 0.8f;
                    right_strike_offset_y = FastSin(strike_angle) * 0.8f;
                    vec_e[2] = 0.55f;
                    vec_e[1] = right_strike_offset_y;
                    FastVecAdd((s32) vec_e, (s32) vec_e, (s32)strike_origin);
                    part_emit_effects_at_nearby_mobys_pal((s32) weapon_moby, coll_process_hit(0.8f, (s32) vec_e, 0, (s32) g_hero.moby, (s32)((VecQuad*)vec_a)));
                    strike_angle = FastAddRotations(g_hero.motion.rot[2], 0.8726647f);
                    vec_e[0] = FastCos(strike_angle) * 0.8f;
                    left_strike_offset_y = FastSin(strike_angle) * 0.8f;
                    vec_e[2] = 0.55f;
                    vec_e[1] = left_strike_offset_y;
                    FastVecAdd((s32) vec_e, (s32) vec_e, (s32)strike_origin);
                    part_emit_effects_at_nearby_mobys_pal((s32) weapon_moby, coll_process_hit(0.8f, (s32) vec_e, 0, (s32) weapon_moby, (s32)((VecQuad*)vec_a)));
                }
            }
        }
        if (g_hero.state_timer >= 0x9) {
            hero_try_surface_push_response(3.7f, 0.0f, 0.35f);
        }
        ClipHeroVelocityAgainstWall_pal(1);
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
            recent_stick_angle = ReadPadFloatHistory(1);
            if ((FastDiffRots(recent_stick_angle, ReadPadFloatHistory(7)) > DEG(110)) && (math_fabs(g_hero.motion.yaw_error) > DEG(70)) && (g_hero.stick_magnitude == 1.0f)) {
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
            impulse_vector = g_hero.move_impulse;
            hero_build_move_impulse(0.7f, 0.0f);
            (*(VecQuad*)vec_a) = *(VecQuad *)g_hero.move_impulse;
            temp_f1_9 = g_hero.target_speed + hero_get_speed_along_forward((s32)((VecQuad*)vec_a));
            g_hero.target_speed = temp_f1_9;
            if (temp_f1_9 < 0.014f) {
                g_hero.target_speed = PAL_SPEED(PER_SEC_SQ(42));
            }
            vec_clear_128((s32) impulse_vector);
        }
        accel_scale = 1.0f;
        if (g_hero.locked_on != 0) {
            hero_update_turn_from_anim_pal();
        } else {
            g_hero.lock_yaw = (f32) g_hero.motion.rot[2];
            qcopy(g_hero.lock_dir, g_hero.rot_matrix);
            if ((g_hero.state.step == 1) && (g_hero.run_quick_turn == 0) && (g_hero.item_anim_held == 0)) {
                hero_steer_heading(0, PAL_ACCEL(0.02f), PAL_ACCEL(0.17f), 0.19896756f);
            } else {
                abs_turn_angle = math_fabs(g_hero.motion.yaw_error);
                if (((g_hero.stick_magnitude < 0.9f) || ((g_hero.item_anim_held != 0) && (g_hero.run_quick_turn == 0))) && (abs_turn_angle > DEG(45))) {
                    accel_scale = 0.0f;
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
        acceleration = accel_scale * PAL_ACCEL(0.005f);
        deceleration = 0.008f;
        if (g_hero.run_quick_turn != 0) {
            skid_factor = DEG(150) - g_hero.motion.yaw_error;
            if (skid_factor > 1.0f) {
                skid_factor = 1.0f;
            }
            if (skid_factor < 0.2f) {
                skid_factor = 0.2f;
            }
            deceleration = 0.0068000006f;
            g_hero.target_speed = (f32) (g_hero.target_speed * skid_factor);
        }
        abs_turn_angle_now = math_fabs(g_hero.motion.yaw_error);
        if ((g_hero.stick_magnitude < 0.75f) && (abs_turn_angle_now > DEG(35))) {
            turn_slowdown = 1.0f - (abs_turn_angle_now * 0.4f);
            if (turn_slowdown < 0.0f) {
                turn_slowdown = 0.0f;
            }
            g_hero.target_speed = (f32) (g_hero.target_speed * turn_slowdown);
        }
        hero_approach_speed(acceleration, deceleration);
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
        ClipHeroVelocityAgainstWall_pal(1);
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
        pad_clamp_stick_to_unit_range((s32)((VecQuad*)vec_a), (s32) g_hero.swim_stick, PAL_ACCEL(0.17f));
        steer_roll = (g_hero.stick_magnitude * 0.024434613f) * vec_a[0];
        if (g_spherical_world_l16 == 0) {
            if (g_hero.state_timer < 0x32) {
                steer_roll *= 0.1f;
                g_hero.target_speed = PAL_SPEED(0.5f);
            }
        }
        if (g_hero.stick_magnitude > 0.2f) {
            hero_rotate_matrix(0.0f, 0.0f, steer_roll);
        }
        hero_approach_speed(PAL_ACCEL(PER_SEC_SQ(100)), 0.006f);
        hero_compute_push_direction(99999.0f);
        if (g_spherical_world_l16 != 0) {
            qcopy(vec_b, g_hero.ground_point);
            hero_apply_mode_transform_reversed((s32) ((VecQuad*)vec_b), (s32) ((VecQuad*)vec_b), 0.17f);
            vec_spring_to_target((s32) g_hero.motion.pos, (s32) ((VecQuad*)vec_b), (s32) g_hero.swim_pos_vel, PAL_ACCEL(0.04f), PAL_ACCEL(0.3f), PAL_SPEED(0.125f));
        } else {
            math_spring_float_to_goal((s32) &g_hero.motion.pos[2], (s32) g_hero.swim_pos_vel, g_hero.ground_z + 0.17f, PAL_ACCEL(0.04f), PAL_ACCEL(0.3f), PAL_SPEED(0.125f));
        }
        FastVecScale((s32) ((VecQuad*)vec_b), (s32)g_hero.motion.displacement, 3.0f);
        FastVecAdd((s32) ((VecQuad*)vec_b), (s32) ((VecQuad*)vec_b), (s32)g_hero.motion.body_center);
        hit_count = coll_process_hit(0.57f, (s32) ((VecQuad*)vec_b), 0, (s32) g_hero.moby, 0);
        if (hit_count != 0) {
            FastVecScale((s32) ((VecQuad*)vec_c), (s32)g_hero.motion.displacement, 7.0f);
            for (hit_index = 0; hit_index < hit_count; hit_index++) {
                if (moby_is_in_special_class_range(((s32 *)g_nearby_mobys_l16)[hit_index]) != 0) {
                    moby_queue_hit(((s32 *)g_nearby_mobys_l16)[hit_index], (s32) g_hero.moby, 0x10000, (s32) g_hero.motion.pos, (s32) ((VecQuad*)vec_c), 1.0f);
                }
            }
        }
        cam_set_limits_first(PAL_ACCEL(0.017f), PAL_ACCEL(0.3f));
        cam_set_limits_third(PAL_ACCEL(0.025f), PAL_ACCEL(0.3f));
        cam_set_limits_fourth(PAL_ACCEL(0.03f), PAL_ACCEL(0.27f));
        lean_angle = steer_roll * 27.0f;
        if (lean_angle > 1.7f) {
            lean_angle = 1.7f;
        } else if (lean_angle < -1.7f) {
            lean_angle = -1.7f;
        }
        half_lean = lean_angle * 0.5f;
        g_hero_joint_eases_l16[HERO_JOINT_BASE].rot_target.f[0] = (f32) -lean_angle;
        g_hero_joint_eases_l16[HERO_JOINT_HEAD].rot_target.f[2] = half_lean;
        g_hero_joint_eases_l16[HERO_JOINT_HEAD_BASE].rot_target.f[2] = half_lean;
        break;
    case HERO_STATE_GRIND:
    case HERO_STATE_GRIND_JUMP:
    case HERO_STATE_GRIND_RAIL_TRANSFER:
    case HERO_STATE_GRIND_ATTACK:
    case HERO_STATE_GRIND_HURT:
        rail_state = g_hero.state.current;
        if (((u32) (rail_state - 0x28) >= 2) && (rail_state != HERO_STATE_GRIND_HURT)) {
            snd_update_slot_object(0, (s32) g_hero.moby, 0);
        } else {
            voice_slot = g_hero.sound_slots[0];
            if (voice_slot != -1) {
                voice_record = VOICE_ROW(voice_slot);
                if (((s32)voice_record->voice.moby) == g_hero.moby) {
                    if (voice_record->voice.state != VOICE_FREE) {
                        snd_stop_voice(voice_slot);
                    }
                }
            }
            g_hero.sound_slots[0] = -1;
        }
        burst_state = g_hero.state.current;
        if ((burst_state == HERO_STATE_GRIND) || (burst_state == HERO_STATE_GRIND_ATTACK)) {
            qcopy(vec_a, g_hero.motion.pos);
            spark_angle = FastAddRotations(g_hero.rail_dir_yaw, math_random_signed_float_range(0.0f, DEG(30)));
            spark_speed = math_random_float_range(PAL_SPEED(PER_SEC(4)), PAL_SPEED(PER_SEC(7)));
            vec_b[0] = FastCos(spark_angle) * spark_speed;
            spark_velocity_y = FastSin(spark_angle) * spark_speed;
            vec_b[2] = 0.0f;
            vec_b[1] = spark_velocity_y;
            vec_b[2] = math_random_float_range(0.060000002f, PAL_SPEED(PER_SEC(5)));
            vec_b[3] = -0.012f;
            part_spawn_white_flash_pal((s32)((VecQuad*)vec_a), (s32) ((VecQuad*)vec_b), 0, -1.0f);
        }
        temp_a1_6 = g_hero.items[0].item_id;
        can_lean_on_path = 0;
        item_poses_arm = ((&g_weapon_table_l16[g_item_slot_to_record[(s32)temp_a1_6]])->hold_type != 0);
        if ((s32)temp_a1_6 == 0xD) {
            item_poses_arm = 0;
        }
        if (item_poses_arm != 0) {
            can_lean_on_path = g_hero.item_anim_held != 0;
        }
        rail_position = &g_hero.motion;
        find_nearest_path_point((s32)g_hero.rail_spline, (s32)rail_position, (s32) g_hero.rail_point, (s32) &g_hero.rail_segment, (s32) &g_hero.rail_seg_frac, g_hero.rail_spline_loops, 999.0f, 2.0f, 2.5f);
        if (g_hero.rail_switching != 0) {
            find_nearest_path_point((s32)g_hero.transfer_from_spline, (s32)rail_position, (s32) g_hero.prev_rail_point, (s32) &g_hero.prev_rail_segment, (s32) &g_hero.prev_rail_seg_frac, g_hero.transfer_from_loops, 999.0f, 2.0f, 2.5f);
        }
        off_rail = 0;
        if (g_hero.ground_distance > 1.0699999f) {
            fall_state = g_hero.state.current;
            if ((fall_state != HERO_STATE_GRIND_JUMP) && (fall_state != HERO_STATE_GRIND_HURT) && (g_hero.rail_switching == 0)) {
                off_rail = g_hero.control_mode_timer >= 0x1a;
            }
        }
        if (off_rail != 0) {
            g_hero.rail_drop_frames = (s32) (g_hero.rail_drop_frames + 1);
        } else {
            g_hero.rail_drop_frames = 0;
        }
        fall_frames = g_hero.rail_off_frames;
        if (((fall_frames != 0) && ((g_hero.rail_off_frames = fall_frames + 1) != 0)) || (off_rail != 0)) {
            qcopy(g_hero.motion.velocity, g_hero.motion.resolved_velocity);
            hero_base = &g_hero;
            if ((u32) ((hero_base->state.current) - 0x28) < 2) {
                ApplyHeroGravityAndJumpMotion_pal();
            } else {
                if (vec_length_xy((s32)g_hero.motion.velocity) < PAL_SPEED(PER_SEC(2.5f))) {
                    ApproachValue((s32)&g_hero.ground_speed, PAL_SPEED(PER_SEC(4)), 0.016f);
                    (hero_base->motion.velocity[0]) = FastCos((hero_base->rail_dir_yaw)) * (hero_base->ground_speed);
                    (hero_base->motion.velocity[1]) = FastSin((hero_base->rail_dir_yaw)) * (hero_base->ground_speed);
                }
                (hero_base->motion.velocity[2]) = (f32) ((hero_base->motion.velocity[2]) - 0.0088f);
            }
        } else {
            path_direction = (f32) g_hero.grind_direction;
            travel_distance = g_hero.grind_speed * path_direction;
            if (g_hero.state.current == HERO_STATE_GRIND_HURT) {
                travel_distance = g_hero.grind_recoil_speed * path_direction;
            }
            Spline_AdvanceByDistance((s32)g_hero.rail_spline, (s32)((VecQuad*)vec_a), (s32) &g_hero.rail_segment, (s32) &g_hero.rail_seg_frac, g_hero.rail_spline_loops, travel_distance);
            if (g_hero.rail_switching != 0) {
                Spline_AdvanceByDistance((s32)g_hero.transfer_from_spline, (s32) ((VecQuad*)vec_b), (s32) &g_hero.prev_rail_segment, (s32) &g_hero.prev_rail_seg_frac, g_hero.transfer_from_loops, travel_distance);
            }
            if (g_hero.control_mode_timer >= 0x4c) {
                lookahead_distance = g_hero.motion.full_speed * 25.333334f;
                qcopy(vec_c, g_hero.motion.pos);
                probe_path_index = g_hero.rail_segment;
                probe_path_offset = g_hero.rail_seg_frac;
                probe_result = Spline_AdvanceByDistance((s32)g_hero.rail_spline, (s32) ((VecQuad*)vec_c), (s32) &probe_path_index, (s32) &probe_path_offset, g_hero.rail_spline_loops, lookahead_distance);
                qcopy(vec_d, g_hero.motion.pos);
                probe_path_index = g_hero.rail_segment;
                probe_path_offset = g_hero.rail_seg_frac;
                if ((((probe_result | Spline_AdvanceByDistance((s32)g_hero.rail_spline, (s32) ((VecQuad*)vec_d), (s32) &probe_path_index, (s32) &probe_path_offset, g_hero.rail_spline_loops, lookahead_distance + 0.1f)) == 0) || (g_hero.rail_spline_loops != 0)) && (g_hero.state.current == HERO_STATE_GRIND)) {
                    bank_angle = fast_subtract_rotations(g_hero.rail_dir_yaw, fast_arc_tan(vec_d[0] - vec_c[0], vec_d[1] - vec_c[1])) * 0.47f;
                    if (bank_angle > DEG(45)) {
                        bank_angle = DEG(45);
                    }
                    if (bank_angle < -DEG(45)) {
                        bank_angle = -DEG(45);
                    }
                    cam_set_limits_first(0.03f, 0.2f);
                    if (g_hero.grind_anim_variant != 0) {
                        (*(f32*)&g_hero_signed_value) = -bank_angle;
                    } else {
                        (*(f32*)&g_hero_signed_value) = bank_angle;
                    }
                }
            }
            pose_state = g_hero.state.current;
            if ((pose_state != HERO_STATE_GRIND_JUMP) && (pose_state != HERO_STATE_GRIND_HURT) && (pose_state != HERO_STATE_GRIND_RAIL_TRANSFER)) {
                (*(f32*)&g_hero_speed_value_l16) = fast_arc_tan(vec_length_xy((s32) g_hero.motion.displacement), g_hero.motion.displacement[2]);
            }
            if (item_poses_arm != 0) {
                camera_blend = PAL_ACCEL(0.3f);
                cam_set_limits_fourth(PAL_ACCEL(0.017f), camera_blend);
                cam_set_limits_second(0.03888f, camera_blend);
                cam_set_limits_third(0.03888f, camera_blend);
                aim_target = g_hero.grind_look_moby;
                if (aim_target != 0) {
                    FastVecSub((s32) ((VecQuad*)vec_c), (int)aim_target->position, (s32) g_hero.motion.pos);
                    matrix_mul_vec3((s32) ((VecQuad*)vec_c), (s32) ((VecQuad*)vec_c), (s32) g_hero.inv_rot_matrix);
                    aim_yaw = fast_arc_tan(vec_c[0], vec_c[1]);
                    if (g_hero.moby->seq == HERO_ANIM_GRIND) {
                        aim_yaw = fast_subtract_rotations(aim_yaw, DEG(90));
                        g_hero_joint_eases_l16[HERO_JOINT_HEAD].rot_target.f[2] = (f32) (aim_yaw * 0.3f);
                        g_hero_joint_eases_l16[HERO_JOINT_HEAD_BASE].rot_target.f[2] = (f32) (aim_yaw * 0.2f);
                    } else {
                        aim_yaw = fast_subtract_rotations(aim_yaw, -DEG(90));
                        g_hero_joint_eases_l16[HERO_JOINT_HEAD].rot_target.f[2] = (f32) (aim_yaw * 0.3f);
                        g_hero_joint_eases_l16[HERO_JOINT_HEAD_BASE].rot_target.f[2] = (f32) (aim_yaw * 0.5f);
                    }

                } else {
                    hero_anim_id = g_hero.moby->next_seq;
                    if (hero_anim_id == 0x31) {
                        lean_scale = 0.58823526f;
                        first_arm_angle = FastAddRotations(-DEG(47), g_hero.rail_lean);
                        base_arm_angle = PAL_SPEED(DEG(35));
                        g_hero_joint_eases_l16[HERO_JOINT_HEAD].rot_target.f[2] = first_arm_angle;
                        g_hero_joint_eases_l16[HERO_JOINT_NECK].rot_target.f[2] = FastAddRotations(base_arm_angle, g_hero.rail_lean * lean_scale);
                        g_hero_joint_eases_l16[HERO_JOINT_HEAD_BASE].rot_target.f[2] = FastAddRotations(base_arm_angle, g_hero.rail_lean * lean_scale);
                    } else if (hero_anim_id == 0x48) {
                        lean_scale = 0.5f;
                        first_arm_angle = FastAddRotations(DEG(8), g_hero.rail_lean);
                        base_arm_angle = -DEG(4);
                        g_hero_joint_eases_l16[HERO_JOINT_HEAD].rot_target.f[2] = first_arm_angle;
                        g_hero_joint_eases_l16[HERO_JOINT_NECK].rot_target.f[2] = FastAddRotations(base_arm_angle, g_hero.rail_lean * lean_scale);
                        g_hero_joint_eases_l16[HERO_JOINT_HEAD_BASE].rot_target.f[2] = FastAddRotations(base_arm_angle, g_hero.rail_lean * lean_scale);
                    } else if (hero_anim_id == 0x47) {
                        lean_scale = 0.58823526f;
                        first_arm_angle = FastAddRotations(-DEG(47), g_hero.rail_lean);
                        base_arm_angle = PAL_SPEED(DEG(35));
                        g_hero_joint_eases_l16[HERO_JOINT_HEAD].rot_target.f[2] = first_arm_angle;
                        g_hero_joint_eases_l16[HERO_JOINT_NECK].rot_target.f[2] = FastAddRotations(base_arm_angle, g_hero.rail_lean * lean_scale);
                        g_hero_joint_eases_l16[HERO_JOINT_HEAD_BASE].rot_target.f[2] = FastAddRotations(base_arm_angle, g_hero.rail_lean * lean_scale);
                    }
                }
            }
            next_node = path_advance_index((s32)g_hero.rail_spline, g_hero.rail_segment, g_hero.grind_direction, g_hero.rail_spline_loops);
            FastVecSub((s32) ((VecQuad*)vec_c), (s32) &((VecQuad *)g_hero.rail_spline)[next_node + 1], (s32)((VecQuad*)vec_a));
            if (FastVecLength((s32) ((VecQuad*)vec_c)) < 0.001f) {
                if (g_hero.rail_segment == next_node) {
                    g_hero.rail_off_frames = 1;
                } else {
                    goto block_807;
                }
            } else {
                g_hero.rail_dir_yaw = fast_arc_tan(vec_c[0], vec_c[1]);
                g_hero.rail_pitch = fast_arc_tan(vec_length_xy((s32) ((VecQuad*)vec_c)), M2C_BITWISE(f32, vec_c[2]));
block_807:
                g_hero.motion.move_yaw = FastAddRotations(g_hero.rail_dir_yaw, g_hero.grind_yaw_offset);
                hero_steer_heading(0, PAL_ACCEL(0.015f), PAL_ACCEL(0.15f), PAL_SPEED(PER_SEC(DEG(360))));
                steer_state = g_hero.state.current;
                if ((((u32) (steer_state - 0x28) < 2) && (g_hero.frames_since_landing == 0)) || (steer_state == HERO_STATE_GRIND_HURT)) {
                    if (g_hero.rail_gap_jump != 0) {
                        switch_heading = fast_arc_tan(g_hero.jump_target_pos[0] - g_hero.motion.pos[0], g_hero.jump_target_pos[1] - g_hero.motion.pos[1]);
                        if (FastDiffRots(g_hero.motion.rot[2], switch_heading) < DEG(90)) {
                            g_hero.motion.move_yaw = switch_heading;
                            hero_steer_heading(0, PAL_ACCEL(0.04f), PAL_ACCEL(0.2f), PAL_SPEED(PER_SEC(DEG(360))));
                        }
                    }
                    if ((g_hero.rail_switching != 0) && (g_hero.rail_transfer_frames < 0x29)) {
                        FastVecSub((s32) ((VecQuad*)vec_c), (s32)((VecQuad*)vec_a), (s32) ((VecQuad*)vec_b));
                        blend_frames = g_hero.rail_transfer_frames + 1;
                        g_hero.rail_transfer_frames = blend_frames;
                        FastVecScale((s32) ((VecQuad*)vec_c), (s32) ((VecQuad*)vec_c), (f32) blend_frames * 0.025f);
                        previous_blend = (f32) (g_hero.rail_transfer_frames - 1) * 0.025f;
                        FastVecSub((s32) ((VecQuad*)vec_d), (s32)((VecQuad*)vec_a), (s32) ((VecQuad*)vec_b));
                        FastVecScale((s32) ((VecQuad*)vec_d), (s32) ((VecQuad*)vec_d), previous_blend);
                        g_hero.motion.pos[2] = (f32) (g_hero.motion.pos[2] + (M2C_BITWISE(f32, vec_c[2]) - vec_d[2]));
                        FastVecAdd((s32) ((VecQuad*)vec_d), (s32) ((VecQuad*)vec_b), (s32) ((VecQuad*)vec_c));
                        FastVecSub((s32) ((VecQuad*)vec_c), (s32) ((VecQuad*)vec_d), (s32) g_hero.motion.pos);
                        g_hero.motion.velocity[0] = vec_c[0];
                        g_hero.motion.velocity[1] = vec_c[1];
                        FastVecSub((s32) ((VecQuad*)vec_c), (s32)((VecQuad*)vec_a), (s32) g_hero.rail_point);
                        path_height = g_hero.rail_point[2];
                        new_height = g_hero.motion.pos[2] + M2C_BITWISE(f32, vec_c[2]);
                        g_hero.motion.pos[2] = new_height;
                        if (new_height < path_height) {
                            if (g_hero.rail_transfer_frames < 0x29) {
                                if (new_height < path_height) {
                                    g_hero.motion.pos[2] = path_height;
                                }
                            }
                        }
                    } else {
                        FastVecSub((s32) ((VecQuad*)vec_c), (s32)((VecQuad*)vec_a), (s32)g_hero.rail_point);
                        g_hero.motion.velocity[0] = vec_c[0];
                        g_hero.motion.velocity[1] = vec_c[1];
                        g_hero.motion.pos[2] = (f32) (g_hero.motion.pos[2] + M2C_BITWISE(f32, vec_c[2]));
                        FastVecSub((s32) ((VecQuad*)vec_d), (s32)g_hero.rail_point, (s32)g_hero.motion.pos);
                        vec_d[2] = 0.0f;
                        if (FastVecLength((s32) ((VecQuad*)vec_d)) > PAL_SPEED(PER_SEC(1))) {
                            vec_scale_to_length((s32) ((VecQuad*)vec_d), (s32) ((VecQuad*)vec_d), PAL_SPEED(PER_SEC(1)));
                        }
                        g_hero.motion.pos[0] = (f32) (g_hero.motion.pos[0] + vec_d[0]);
                        g_hero.motion.pos[1] = (f32) (g_hero.motion.pos[1] + vec_d[1]);
                    }
                    if (g_hero.state.current == HERO_STATE_GRIND_HURT) {
                        g_hero.motion.velocity[2] = (f32) (g_hero.motion.velocity[2] - 0.0092f);
                    } else {
                        ApplyHeroGravityAndJumpMotion_pal();
                    }
                } else {
                    g_hero.rail_switching = 0;
                    lean_input = 0.0f;
                    if ((g_hero.stick_magnitude > 0.2f) && (can_lean_on_path != 0)) {
                        hero_resolve_stick_direction(1.0f, 0);
                        lean_input = fast_subtract_rotations(g_hero.motion.move_yaw, g_hero.rail_dir_yaw);
                        if (lean_input > DEG(45)) {
                            lean_input = DEG(45);
                        } else if (lean_input < -DEG(45)) {
                            lean_input = -DEG(45);
                        }
                    }
                    math_approach_with_velocity((s32)&g_hero.rail_lean, lean_input, (s32)&g_hero.grind_lean_vel, 0.0216f, PAL_ACCEL(0.3f), 0.0f, 0);
                    ApproachValue((s32)&g_hero.grind_base_speed, 0.24000001f, 0.006f);
                    lead_path_index = g_hero.rail_segment;
                    lead_path_offset = g_hero.rail_seg_frac;
                    k30 = 0.3f;
                    qcopy(vec_c, g_hero.motion.pos);
                    Spline_AdvanceByDistance((s32)g_hero.rail_spline, (s32) ((VecQuad*)vec_c), (s32) &lead_path_index, (s32) &lead_path_offset, g_hero.rail_spline_loops, k30);
                    slope_angle = fast_arc_tan(vec_distance_xy((s32)g_hero.rail_point, (s32) ((VecQuad*)vec_c)), M2C_BITWISE(f32, vec_c[2]) - g_hero.rail_point[2]);
                    if (slope_angle > 0.0f) {
                        slope_boost = slope_angle * -PAL_SPEED(0.07957746f);
                        if (slope_angle > DEG_PER_SEC(900)) {
                            g_hero.grind_pose = 0;
                        } else if ((slope_angle < DEG(8)) && (g_hero.grind_pose == 0)) {
                            g_hero.grind_pose = -1;
                        }
                    } else {
                        slope_boost = -slope_angle * 0.4583662f;
                        if (slope_angle < -DEG(11)) {
                            g_hero.grind_pose = 1;
                        } else if ((slope_angle > -DEG(7)) && (g_hero.grind_pose == 1)) {
                            g_hero.grind_pose = -1;
                        }
                    }
                    if (g_hero.grind_slope_speed < slope_boost) {
                        ApproachValue((s32) &g_hero.grind_slope_speed, slope_boost, PAL_ACCEL(PER_SEC_SQ(8)));
                    } else {
                        ApproachValue((s32) &g_hero.grind_slope_speed, slope_boost, PAL_ACCEL(PER_SEC_SQ(2)));
                    }
                    if (g_hero.grind_slope_speed > 0.24000001f) {
                        g_hero.grind_slope_speed = 0.24000001f;
                    }
                    if (g_hero.grind_slope_speed < -PAL_SPEED(PER_SEC(2.5f))) {
                        g_hero.grind_slope_speed = -PAL_SPEED(PER_SEC(2.5f));
                    }
                    path_speed = g_hero.grind_base_speed + g_hero.grind_slope_speed;
                    g_hero.grind_speed = path_speed;
                    if (path_speed < 0.0f) {
                        g_hero.grind_speed = 0.0f;
                    }
                    temp_s0_6 = g_hero.rail_point;
                    FastVecSub((s32) g_hero.motion.velocity, (s32)((VecQuad*)vec_a), (s32) temp_s0_6);
                    swing_position = &g_hero.motion;
                    FastVecSub((s32) ((VecQuad*)vec_c), (s32) temp_s0_6, (s32)swing_position);
                    negated_path_gap = -FastVecLength((s32) ((VecQuad*)vec_c));
                    math_spring_float_to_goal((s32) &negated_path_gap, (s32) &g_hero.rail_pull_speed, 0.0f, 0.0432f, PAL_ACCEL(0.3f), PAL_SPEED(PER_SEC(7)));
                    rope_gap = FastVecLength((s32) ((VecQuad*)vec_c));
                    if (rope_gap < g_hero.rail_pull_speed) {
                        g_hero.rail_pull_speed = rope_gap;
                    }
                    max_rope_gap = g_hero.rail_pull_speed;
                    if (max_rope_gap < rope_gap) {
                        vec_scale_to_length((s32) ((VecQuad*)vec_c), (s32) ((VecQuad*)vec_c), max_rope_gap);
                    }
                    FastVecAdd((s32)swing_position, (s32)swing_position, (s32) ((VecQuad*)vec_c));
                    hero_height = g_hero.motion.pos[2];
                    path_floor_height = g_hero.rail_point[2];
                    if (hero_height < path_floor_height) {
                        if (g_hero.ground_distance < 1.0f) {
                            if (hero_height < path_floor_height) {
                                g_hero.motion.pos[2] = path_floor_height;
                            }
                        }
                    }
                }
                if (g_hero.state.current == HERO_STATE_GRIND_ATTACK) {
                    if (g_hero.state_timer < 0x11) {
                        knock_angle = FastAddRotations(g_hero.rail_dir_yaw, math_random_signed_float_range(DEG(20), DEG(35)));
                        vec_f[0] = FastCos(knock_angle);
                        vec_f[1] = FastSin(knock_angle);
                        vec_f[2] = 0.0f;
                        make_hit_descriptor((s32) ((VecQuad*)vec_c), (s32) g_hero.moby, 0x10000, 1.0f, (s32) vec_f);
                        qcopy(vec_g, g_hero.motion.pos);
                        vec_g[2] += 0.6f;
                        coll_process_hit(1.0f, (s32) ((VecQuad*)vec_g), 0x10, (s32) g_hero.moby, (s32) ((VecQuad*)vec_c));
                    }
                }
            }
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
    case HERO_STATE_LEDGE_SHIMMY_POSITIVE_YAW:
    case HERO_STATE_LEDGE_SHIMMY_NEGATIVE_YAW:
        FastVecSub((s32)g_hero.motion.move_dir, (s32)g_hero.ledge_hang_pos, (s32)g_hero.ledge_pull_pos);
        g_hero.motion.move_yaw = fast_arc_tan(g_hero.motion.move_dir[0], g_hero.motion.move_dir[1]);
        hero_steer_heading(0, PAL_ACCEL(0.02f), PAL_ACCEL(0.2f), PAL_SPEED(DEG_PER_SEC(270)));
        FastVecSub((s32) ((VecQuad*)vec_g), (s32)g_hero.ledge_hang_pos, (s32)g_hero.ledge_pull_pos);
        vec_clear_128((s32)g_hero.motion.velocity);
        if (g_hero.state.current == HERO_STATE_LEDGE_SHIMMY_POSITIVE_YAW) {
            FastVecCross((s32) vec_e, (s32)g_hero.gravity_dir, (s32) ((VecQuad*)vec_g));
        } else {
            FastVecCross((s32) vec_e, (s32) ((VecQuad*)vec_g), (s32)g_hero.gravity_dir);
        }
        vec_scale_to_length((s32) vec_e, (s32) vec_e, 0.2f);
        FastVecAdd((s32) vec_f, (s32)g_hero.motion.pos, (s32) vec_e);
        if ((ProbeLedgeGrab_pal((s32)g_hero.motion.pos, (s32)g_hero.motion.rot, 0) != 0) && (ProbeLedgeGrab_pal((s32) vec_f, (s32)g_hero.motion.rot, (s32)((VecQuad*)vec_a)) != 0)) {
            FastVecSub((s32)g_hero.motion.velocity, (s32)((VecQuad*)vec_a), (s32)g_hero.motion.pos);
            table_offset = FloatToInt(g_hero.anim_frame) * 4;
            table_base = g_hero_state_data_l16;
            vec_scale_to_length((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, *(f32*)(table_offset + table_base) * 0.5f);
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
            pitch_goal = 0.0f;
            if (g_hero.ground_distance > 4.0f) {
                pitch_goal = 0.43633235f;
            }
            qcopy(vec_a, g_hero.motion.rot);
            math_approach_with_velocity((s32) &vec_a[1], pitch_goal, (s32) &g_hero.motion.rot_spring_vel[1], PAL_ACCEL(0.02f), PAL_ACCEL(0.3f), PAL_SPEED(DEG_PER_SEC(150)), 0);
            math_approach_with_velocity((s32)((VecQuad*)vec_a), 0.0f, (s32) g_hero.motion.rot_spring_vel, PAL_ACCEL(0.02f), PAL_ACCEL(0.3f), PAL_SPEED(DEG_PER_SEC(150)), 0);
            hero_start_pose_offset(g_hero.motion.rot_spring_vel[0], g_hero.motion.rot_spring_vel[1], 0.0f);
            if (g_hero.ground_distance > 1.0f) {
                g_hero.state.step = 1;
            }
        }
        hero_refresh_speed_from_timer_pal();
        if (g_hero.move_lock_timer == 0) {
            UpdateHeroVelocityForStateWithYawSpring_pal();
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
        button_held = g_pad_state.held & PAD_CROSS;
        if (g_hero.levitator_power == 0.0f) {
            button_held = 0;
        }
        if (button_held != 0) {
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
        vertical_velocity = cam_get_view_space_height((s32)g_hero.motion.velocity);
        if ((g_hero.levitator_power > 25.0f) && (g_hero.levitator_low_frames < 0x4b) && (vertical_velocity < 0.0f) && (hover_clearance = g_hero.ground_distance, (hover_clearance < 1.2f))) {
            hover_damping = (hover_clearance - 0.25f) * 1.0526315f;
            g_hero.levitator_low_frames = (s16) ((u16) g_hero.levitator_low_frames + 1);
            if (hover_damping < 0.0f) {
                hover_damping = 0.0f;
            }
            cam_set_view_space_height((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, vertical_velocity * hover_damping);
            if (g_hero.ground_distance < 0.25f) {
                math_spring_float_to_goal((s32)&g_hero.motion.pos[2], (s32)&g_hero.levitator_power_vel, g_hero.ground_z + 0.25f, PAL_ACCEL(0.027f), PAL_ACCEL(0.3f), PAL_SPEED(PER_SEC(5)));
            }
        } else if (vertical_velocity > 0.0f) {
            g_hero.levitator_low_frames = 0;
        }
        (g_camera_l16.water_offset) = cam_get_view_space_height((s32)g_hero.motion.velocity);
        hero_apply_mode_pose_offsets_pal();
        hero_resolve_stick_direction(g_hero.stick_magnitude * 0.24000001f, 0);
        if (g_hero.stick_magnitude < 0.2f) {
            g_hero.motion.move_yaw = (f32) g_hero.motion.rot[2];
        }
        hero_steer_heading(0, PAL_ACCEL(0.027f), PAL_ACCEL(0.3f), g_hero.stick_magnitude * PAL_SPEED(DEG(5)));
        drift_accel = 0.002f;
        if (g_hero.stick_magnitude < 0.2f) {
            drift_accel = PAL_ACCEL(PER_SEC_SQ(2));
        }
        hero_approach_velocity_pal(drift_accel);
        break;
    case HERO_STATE_PACK_GLIDE:
        if (hero_slot_item_id(3) == ITEM_HELI_PACK) {
            other_voice_slot = g_hero.sound_slots[4];
            if (other_voice_slot != -1) {
                other_voice_record = VOICE_ROW(other_voice_slot);
                if ((((s32)other_voice_record->voice.moby) == g_hero.moby) && (other_voice_record->voice.state != VOICE_FREE)) {
                    snd_stop_voice(other_voice_slot);
                }
            }
            g_hero.sound_slots[4] = -1;
            snd_update_slot_object(3, (s32) g_hero.moby, 2);
        } else {
            loop_voice_slot = g_hero.sound_slots[3];
            if (loop_voice_slot != -1) {
                loop_voice_record = VOICE_ROW(loop_voice_slot);
                if ((((s32)loop_voice_record->voice.moby) == g_hero.moby) && (loop_voice_record->voice.state != VOICE_FREE)) {
                    snd_stop_voice(loop_voice_slot);
                }
            }
            g_hero.sound_slots[3] = -1;
            snd_update_slot_object(4, (s32) g_hero.moby, 0xD);
        }
        glide_speed = PAL_SPEED(0.05f);
        if (g_hero.items[3].item_id == ITEM_THRUSTER_PACK) {
            glide_speed = PAL_SPEED(PER_SEC(5));
        }
        sink_scale = 0.72f;
        sink_scale_override = g_hero.glide_boost;
        if (g_hero.hover_active != 0) {
            glide_speed = 0.15400001f;
            sink_scale = 0.98640007f;
        }
        if (sink_scale_override != 0.0f) {
            sink_scale = sink_scale_override;
        }
        temp_s0_7 = g_hero.motion.velocity;
        glide_vertical_speed = cam_get_view_space_height((s32) temp_s0_7);
        hero_resolve_stick_direction(glide_speed, 0);
        hero_steer_heading(0, PAL_ACCEL(0.025f), PAL_ACCEL(0.3f), PAL_SPEED(PER_SEC(DEG(720))));
        hero_approach_speed(0.006f, PAL_ACCEL(PER_SEC_SQ(7)));
        hero_compute_push_direction(99999.0f);
        hero_apply_mode_pose_offsets_pal();
        cam_project_vector_onto_view_plane((s32) temp_s0_7, (s32) temp_s0_7);
        math_spring_float_to_goal((s32) &glide_vertical_speed, (s32) (&g_hero.glide_sink_vel), -glide_speed * sink_scale, PAL_SPEED(0.03f), PAL_ACCEL(0.3f), PAL_SPEED(PER_SEC(17)));
        hero_apply_mode_transform((s32) temp_s0_7, (s32) temp_s0_7, -glide_vertical_speed);
        glide_height = g_hero.motion.pos[2];
        if (glide_height < g_hero.smoothed_ground_z) {
            ApproachValue((s32) &g_hero.smoothed_ground_z, glide_height, PAL_SPEED(PER_SEC(4)));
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
        launch_frame = g_hero.takeoff_frame;
        jump_frames = g_hero.state_timer;
        if (jump_frames == launch_frame) {
            qcopy(g_hero.fall_look_point, g_hero.motion.pos);
        }
        if ((g_hero.frames_since_landing != 0) || ((jump_frames < launch_frame) && (jump_state = g_hero.state.current, (jump_state != HERO_STATE_HIGH_JUMP)) && (jump_state != HERO_STATE_PACK_LONG_JUMP) && (jump_state != HERO_STATE_JUMP_12) && (jump_state != HERO_STATE_WALL_JUMP) && (jump_state != HERO_STATE_LEDGE_JUMP) && (jump_state != HERO_STATE_JUMP_137) && (jump_state != HERO_STATE_CLANK_LEDGE_JUMP))) {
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
                early_flip_frames = g_hero.state_timer;
                if (early_flip_frames < (g_hero.takeoff_frame + 3)) {
                    cam_offset_point_by_side_direction((s32) g_hero.motion.velocity, (s32) g_hero.motion.velocity, (f32) early_flip_frames * PAL_ACCEL(PER_SEC_SQ(16)));
                }
            }
            if (g_hero.state.current == HERO_STATE_PACK_JUMP) {
                long_flip_frames = g_hero.state_timer;
                if (long_flip_frames < 0x1c) {
                    cam_offset_point_by_side_direction((s32) g_hero.motion.velocity, (s32) g_hero.motion.velocity, (f32) long_flip_frames * PAL_ACCEL(PER_SEC_SQ(53)));
                }
            }
            if ((g_hero.state_timer < 0x8) && (g_hero.stick_magnitude > 0.2f)) {
                qcopy(vec_a, g_hero.motion.pos);
                cam_offset_point_in_view_space((s32)((VecQuad*)vec_a), (s32)((VecQuad*)vec_a), 0.5f);
                cam_offset_point_by_side_direction((s32) ((VecQuad*)vec_b), (s32)((VecQuad*)vec_a), 0.95f);
                if (CollLine((s32)((VecQuad*)vec_a), (s32) ((VecQuad*)vec_b), 4, (s32) g_hero.moby, 0) != 0) {
                    g_hero.jump_blocked_ahead = 1;
                }
            }
        } else {
            UpdateHeroVelocityForStateWithYawSpring_pal();
        }
        ground_height = g_hero.ground_z;
        tracked_ground_height = g_hero.smoothed_ground_z;
        if (tracked_ground_height < ground_height) {
            raised_ground_height = tracked_ground_height + PAL_ACCEL(PER_SEC(5));
            g_hero.smoothed_ground_z = raised_ground_height;
            if (ground_height < raised_ground_height) {
                g_hero.smoothed_ground_z = ground_height;
            }
        }
        current_height = g_hero.motion.pos[2];
        if (current_height < g_hero.smoothed_ground_z) {
            g_hero.smoothed_ground_z = current_height;
        }
        if ((g_hero.takeoff_frame < g_hero.state_timer) && (cam_get_view_space_height((s32) g_hero.motion.velocity) < 0.001f) && ((g_hero.velocity_keys_active == 0) || (g_hero.state_timer > g_hero.velocity_keys_end_frame)) && ((g_hero.state.current != HERO_STATE_DOUBLE_JUMP) || (g_hero.state_timer >= 0xf))) {
            pending_value = g_hero.fall_gravity;
            g_hero.past_jump_apex = 1;
            if (pending_value != 0.0f) {
                g_hero.jump_gravity = pending_value;
            }
        }
        if (g_hero.vehicle_mode == HERO_AS_RATCHET) {
            hero_apply_mode_pose_offsets_pal();
        }
        landing_state = g_hero.state.current;
        if ((landing_state == HERO_STATE_PACK_LONG_JUMP) || (landing_state == HERO_STATE_THRUSTER_JUMP)) {
            moby_trail_update((s32) (&g_hero.trail), (g_hero.state_timer < 0xb) ? 0 : 2);
        }
        if (g_hero.state.current == HERO_STATE_BOUNCE_JUMP) {
            moby_trail_update((s32) (&g_hero.trail), (g_hero.state_timer < 0xc) ? 0 : 2);
        }
        if (g_hero.state.current == HERO_STATE_PACK_LONG_JUMP) {
            if (g_hero.state_timer >= 8) {
                if (g_hero.anim_frame < 28.0f) {
                    hero_build_relative_point((s32)((VecQuad*)vec_a), 1, 0.8f, 0.0f, 0.3f);
                    kick_hit_count = coll_process_hit(0.9f, (s32)((VecQuad*)vec_a), 0, (s32) g_hero.moby, 0);
                    if (kick_hit_count != 0) {
                        FastVecScale((s32) ((VecQuad*)vec_b), (s32) g_hero.motion.displacement, 7.0f);
                        for (kick_hit_index = 0; kick_hit_index < kick_hit_count; kick_hit_index++) {
                            if (moby_is_in_special_class_range(((s32 *)g_nearby_mobys_l16)[kick_hit_index]) != 0) {
                                moby_queue_hit(((s32 *)g_nearby_mobys_l16)[kick_hit_index], (s32) g_hero.moby, 0x10000, (s32) g_hero.motion.pos, (s32) ((VecQuad*)vec_b), 1.0f);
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
        friction = PAL_ACCEL(PER_SEC_SQ(4));
        if ((g_hero.air_frames == 0) && (g_hero.state_timer >= 0x9)) {
            friction = 0.004f;
        }
        slide_speed = slide_speed - friction;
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
        FastVecSub((s32)((VecQuad*)vec_a), (s32)g_hero.target_pose, (s32)g_hero.motion.pos);
        g_hero.motion.move_yaw = fast_arc_tan(vec_a[0], vec_a[1]);
        distance_to_target = vec_length_xy((s32)((VecQuad*)vec_a));
        if (distance_to_target > 0.2f) {
            g_hero.stick_magnitude = 1.0f;
            g_hero.motion.move_yaw = fast_arc_tan(vec_a[0], vec_a[1]);
            g_hero.target_speed = distance_to_target;
            if (distance_to_target < g_hero_walk_speed_ranges_l16[0][2]) {
                g_hero.target_speed = g_hero_walk_speed_ranges_l16[0][1] * PAL_SPEED(PER_SEC(1));
            } else {
                g_hero.target_speed = g_hero_walk_speed_ranges_l16[1][1] * PAL_SPEED(PER_SEC(1));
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
            ClipHeroVelocityAgainstWall_pal(1);
        }
        if (g_hero.air_frames != 0) {
            hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.displacement, PAL_ACCEL(PER_SEC_SQ(25)));
            hero_cancel_velocity_into_wall_pal();
        } else {
            hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.velocity, 0.0216f);
        }
        {
            s32 found, k, m;
            qcopy(vec_b, g_hero.motion.body_center);
            found = coll_process_hit(g_hero.capsule_radius + 0.2f, (s32)((VecQuad*)vec_b), 0, (s32) g_hero.moby, 0);
            for (k = 0; k < found; k++) {
                m = ((s32 *)g_nearby_mobys_l16)[k];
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
        FastVecSub((s32)((VecQuad*)vec_a), (s32)g_hero.target_pose, (s32)g_hero.motion.pos);
        if (FastVecDot((s32)((VecQuad*)vec_a), (s32)g_hero.motion.momentum) < 0.0f) {
            vec_clear_128((s32)g_hero.motion.momentum);
        }
        vec_clear_128((s32)g_hero.motion.velocity);
        hero_shrink_vector_by_amount(0.0108f);
        ClipHeroVelocityAgainstWall_pal(0);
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
    case 0x60:
    case HERO_STATE_CUTSCENE:
        vec_clear_128((s32)g_hero.motion.velocity);
        break;
    }
    if (entry_substate != g_hero.state.step) {
        g_hero.step_frames = 0;
    }
    if (entry_anim_id != hero_moby->next_seq) {
        g_hero.anim_seq_frames = 0;
    }
}
